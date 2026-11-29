#include "jpg_viewer.h"
#include "main.h"
#include "fatfs.h"
#include "libjpeg.h"
#include "jdata_conf.h"
#include "stm32_adafruit_lcd.h"

#ifndef JPG_VIEWER_CLEAR_COLOR
#define JPG_VIEWER_CLEAR_COLOR LCD_COLOR_BLACK
#endif

#ifndef JPG_VIEWER_CENTER_IMAGE
#define JPG_VIEWER_CENTER_IMAGE 1
#endif

#ifndef JPG_VIEWER_BATCH_LINES
#define JPG_VIEWER_BATCH_LINES 16U
#endif

#ifndef JPG_VIEWER_MAX_WIDTH
#define JPG_VIEWER_MAX_WIDTH 320U
#endif

#define JPG_VIEWER_PATH_SIZE      64U
#define JPG_VIEWER_RGB_BUF_PIXELS (JPG_VIEWER_MAX_WIDTH * JPG_VIEWER_BATCH_LINES)

typedef struct
{
    struct jpeg_error_mgr pub;
    jmp_buf setjmp_buffer;
} jpg_error_mgr_t;

static struct jpeg_decompress_struct s_jpeg;
static jpg_error_mgr_t s_jerr;
static uint32_t s_lcd_width = 0U;
static uint32_t s_lcd_height = 0U;
static uint32_t s_last_width = 0U;
static uint8_t s_viewer_initialized = 0U;

static char s_image_path[JPG_VIEWER_PATH_SIZE];
static JSAMPROW s_row_pointers[JPG_VIEWER_BATCH_LINES];

static uint8_t  s_jpeg_buf[JPG_VIEWER_MAX_WIDTH * 3U * JPG_VIEWER_BATCH_LINES] __attribute__((aligned(4)));
static uint16_t s_rgb565_buf[JPG_VIEWER_RGB_BUF_PIXELS * 2U] __attribute__((aligned(4)));

static void JPG_ViewerErrorExit(j_common_ptr cinfo)
{
    jpg_error_mgr_t *myerr = (jpg_error_mgr_t *)cinfo->err;
    longjmp(myerr->setjmp_buffer, 1);
}

static int32_t JPG_ViewerBuildPath(const char *filename)
{
    if (s_viewer_initialized == 0U)
    {
        return JPG_VIEWER_ERROR_INIT;
    }

    if ((filename == NULL) || (*filename == '\0'))
    {
        return JPG_VIEWER_ERROR_FILENAME;
    }

    if ((strchr(filename, ':') != NULL) || (*filename == '/') || (*filename == '\\'))
    {
        if (snprintf(s_image_path, sizeof(s_image_path), "%s", filename) >= (int)sizeof(s_image_path))
        {
            return JPG_VIEWER_ERROR_PATH;
        }
    }
    else
    {
        if (snprintf(s_image_path, sizeof(s_image_path), "%s/%s", SDPath, filename) >= (int)sizeof(s_image_path))
        {
            return JPG_VIEWER_ERROR_PATH;
        }
    }

    return JPG_VIEWER_OK;
}

static uint8_t JPG_ViewerDecodeCurrentFrame(uint8_t clear_if_smaller)
{
    uint32_t image_width;
    uint32_t image_height;
    uint32_t draw_x = 0U;
    uint32_t draw_y = 0U;
    uint8_t buf_idx = 0U;

    if (jpeg_read_header(&s_jpeg, TRUE) != JPEG_HEADER_OK)
    {
        return 0U;
    }

    s_jpeg.out_color_space     = JCS_RGB;
    s_jpeg.dct_method          = JDCT_IFAST;
    s_jpeg.do_fancy_upsampling = FALSE;
    s_jpeg.do_block_smoothing  = FALSE;

    if (jpeg_start_decompress(&s_jpeg) == FALSE)
    {
        return 0U;
    }

    image_width  = (uint32_t)s_jpeg.output_width;
    image_height = (uint32_t)s_jpeg.output_height;

    if ((image_width == 0U) || (image_height == 0U) ||
        (image_width > s_lcd_width) || (image_height > s_lcd_height) ||
        (image_width > JPG_VIEWER_MAX_WIDTH) || (s_jpeg.output_components != 3U))
    {
        return 0U;
    }

    if (image_width != s_last_width)
    {
        const uint32_t row_stride = image_width * 3U;
        for (uint32_t k = 0U; k < JPG_VIEWER_BATCH_LINES; k++)
        {
            *(s_row_pointers + k) = s_jpeg_buf + (k * row_stride);
        }
        s_last_width = image_width;
    }

#if JPG_VIEWER_CENTER_IMAGE
    draw_x = (s_lcd_width - image_width) / 2U;
    draw_y = (s_lcd_height - image_height) / 2U;
#endif

    if ((clear_if_smaller != 0U) && ((image_width < s_lcd_width) || (image_height < s_lcd_height)))
    {
        BSP_LCD_Clear(JPG_VIEWER_CLEAR_COLOR);
    }

    while (s_jpeg.output_scanline < s_jpeg.output_height)
    {
        const uint32_t start_line = (uint32_t)s_jpeg.output_scanline;
        uint32_t lines_to_read = image_height - start_line;
        JDIMENSION lines_read;

        if (lines_to_read > JPG_VIEWER_BATCH_LINES)
        {
            lines_to_read = JPG_VIEWER_BATCH_LINES;
        }

        lines_read = jpeg_read_scanlines(&s_jpeg, s_row_pointers, (JDIMENSION)lines_to_read);
        if (lines_read == 0U)
        {
            return 0U;
        }

        uint16_t *current_rgb_buf = s_rgb565_buf + ((uint32_t)buf_idx * JPG_VIEWER_RGB_BUF_PIXELS);
        const uint8_t *src = s_jpeg_buf;
        uint16_t *dst = current_rgb_buf;
        const uint_fast32_t total_pixels = (uint_fast32_t)lines_read * image_width;

        for (uint_fast32_t i = 0U; i < total_pixels; i++)
        {
            const uint16_t r = ((uint16_t)(*src) & 0xF8U) << 8;
            const uint16_t g = ((uint16_t)(*(src + 1)) & 0xFCU) << 3;
            const uint16_t b = ((uint16_t)(*(src + 2)) >> 3);

            *dst++ = (uint16_t)(r | g | b);
            src += 3;
        }

        BSP_LCD_DrawRGB16Image((uint16_t)draw_x,
                               (uint16_t)(draw_y + start_line),
                               (uint16_t)image_width,
                               (uint16_t)lines_read,
                               current_rgb_buf);

        buf_idx ^= 1U;
    }

    if (jpeg_finish_decompress(&s_jpeg) != TRUE)
    {
        return 0U;
    }

    return 1U;
}

int32_t JPG_ViewerInit(void)
{
    if (s_viewer_initialized != 0U)
    {
        return JPG_VIEWER_OK;
    }

    BSP_LCD_Init();

    if (f_mount(&SDFatFS, (TCHAR const *)SDPath, 1U) != FR_OK)
    {
        return JPG_VIEWER_ERROR_MOUNT;
    }

    s_lcd_width  = (uint32_t)BSP_LCD_GetXSize();
    s_lcd_height = (uint32_t)BSP_LCD_GetYSize();

    memset(&s_jpeg, 0, sizeof(s_jpeg));
    s_jpeg.err = jpeg_std_error(&s_jerr.pub);
    s_jerr.pub.error_exit = JPG_ViewerErrorExit;
    jpeg_create_decompress(&s_jpeg);

    s_viewer_initialized = 1U;
    return JPG_VIEWER_OK;
}

int32_t JPG_ViewerDisplay(const char *filename)
{
    FIL file;
    uint32_t start_tick;
    uint8_t success = 0U;
    int32_t status = JPG_ViewerBuildPath(filename);

    if (status != JPG_VIEWER_OK)
    {
        return status;
    }

    start_tick = HAL_GetTick();

    if (f_open(&file, s_image_path, FA_READ) != FR_OK)
    {
        return JPG_VIEWER_ERROR_DISPLAY;
    }

    if (setjmp(s_jerr.setjmp_buffer) != 0)
    {
        jpeg_abort_decompress(&s_jpeg);
        (void)f_close(&file);
        return JPG_VIEWER_ERROR_DISPLAY;
    }

    jpeg_stdio_src(&s_jpeg, (JFILE *)&file);
    success = JPG_ViewerDecodeCurrentFrame(1U);

    if (success == 0U)
    {
        jpeg_abort_decompress(&s_jpeg);
    }

    (void)f_close(&file);

    if (success == 0U)
    {
        return JPG_VIEWER_ERROR_DISPLAY;
    }

    return (int32_t)(HAL_GetTick() - start_tick);
}

int32_t JPG_ViewerPlayMjpeg(const char *filename, uint32_t target_fps)
{
    FIL file;
    uint32_t frame_count = 0U;
    const uint32_t frame_period_ms = (target_fps > 0U) ? (1000U / target_fps) : 0U;
    int32_t status = JPG_ViewerBuildPath(filename);

    if (status != JPG_VIEWER_OK)
    {
        return status;
    }

    if (f_open(&file, s_image_path, FA_READ) != FR_OK)
    {
        return JPG_VIEWER_ERROR_DISPLAY;
    }

    if (setjmp(s_jerr.setjmp_buffer) != 0)
    {
        jpeg_abort_decompress(&s_jpeg);
        (void)f_close(&file);
        return (frame_count > 0U) ? (int32_t)frame_count : JPG_VIEWER_ERROR_DISPLAY;
    }

    jpeg_stdio_src(&s_jpeg, (JFILE *)&file);

    while (1)
    {
        const uint32_t frame_start = HAL_GetTick();

        if (JPG_ViewerDecodeCurrentFrame((frame_count == 0U) ? 1U : 0U) == 0U)
        {
            jpeg_abort_decompress(&s_jpeg);
            break;
        }

        frame_count++;

        if (frame_period_ms > 0U)
        {
            const uint32_t elapsed = HAL_GetTick() - frame_start;
            if (elapsed < frame_period_ms)
            {
                HAL_Delay(frame_period_ms - elapsed);
            }
        }
    }

    (void)f_close(&file);

    if (frame_count == 0U)
    {
        return JPG_VIEWER_ERROR_DISPLAY;
    }

    return (int32_t)frame_count;
}
