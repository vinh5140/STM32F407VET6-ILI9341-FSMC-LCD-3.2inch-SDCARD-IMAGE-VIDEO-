#ifndef JPG_VIEWER_H
#define JPG_VIEWER_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>

#ifdef __cplusplus
extern "C" {
#endif

/* JPEG viewer API status codes */
#define JPG_VIEWER_OK                 0
#define JPG_VIEWER_ERROR_INIT       (-1)
#define JPG_VIEWER_ERROR_MOUNT      (-2)
#define JPG_VIEWER_ERROR_FILENAME   (-3)
#define JPG_VIEWER_ERROR_PATH       (-4)
#define JPG_VIEWER_ERROR_DISPLAY    (-5)

/**
 * @brief Initialize LCD and mount the SD card.
 *        Call after MCU peripherals (GPIO/FSMC/SDIO/DMA/FatFs/LIBJPEG) are initialized.
 * @return JPG_VIEWER_OK on success, otherwise a negative error code.
 */
int32_t JPG_ViewerInit(void);

/**
 * @brief Decode and display a JPEG image from SD card.
 * @param filename Image name, e.g. "01.jpg"; full FatFs path is also accepted.
 * @return >= 0 display/decode duration in milliseconds; negative error code on failure.
 */
int32_t JPG_ViewerDisplay(const char *filename);

/**
 * @brief Play a raw MJPEG video stream file from SD card.
 * @param filename Video name, e.g. "video.mjpeg"; full FatFs path is also accepted.
 * @param target_fps Target frame rate (e.g. 18). Pass 0 for maximum uncapped speed.
 * @return >= 0 total frames played; negative error code on failure.
 */
int32_t JPG_ViewerPlayMjpeg(const char *filename, uint32_t target_fps);

#ifdef __cplusplus
}
#endif

#endif /* JPG_VIEWER_H */
