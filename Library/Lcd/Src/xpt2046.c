#include "xpt2046.h"

void     TS_IO_Init(void);
uint16_t TS_IO_GetX(void);
uint16_t TS_IO_GetY(void);
uint8_t  TS_IO_DetectToch(void);

static void     xpt2046_Init(uint16_t DeviceAddr);
static uint16_t xpt2046_ReadID(uint16_t DeviceAddr);
static void     xpt2046_Reset(uint16_t DeviceAddr);
static void     xpt2046_TS_Start(uint16_t DeviceAddr);
static uint8_t  xpt2046_TS_DetectTouch(uint16_t DeviceAddr);
static void     xpt2046_TS_GetXY(uint16_t DeviceAddr, uint16_t *X, uint16_t *Y);
static void     xpt2046_TS_EnableIT(uint16_t DeviceAddr);
static void     xpt2046_TS_ClearIT(uint16_t DeviceAddr);
static uint8_t  xpt2046_TS_GetITStatus(uint16_t DeviceAddr);
static void     xpt2046_TS_DisableIT(uint16_t DeviceAddr);

TS_DrvTypeDef xpt2046_ts_drv =
{
  xpt2046_Init,
  xpt2046_ReadID,
  xpt2046_Reset,
  xpt2046_TS_Start,
  xpt2046_TS_DetectTouch,
  xpt2046_TS_GetXY,
  xpt2046_TS_EnableIT,
  xpt2046_TS_ClearIT,
  xpt2046_TS_GetITStatus,
  xpt2046_TS_DisableIT
};

TS_DrvTypeDef *ts_drv = &xpt2046_ts_drv;

#if   XPT2046_ORIENTATION == 0
int32_t ts_cindex[7] = TS_CINDEX_0;
#elif XPT2046_ORIENTATION == 1
int32_t ts_cindex[7] = TS_CINDEX_1;
#elif XPT2046_ORIENTATION == 2
int32_t ts_cindex[7] = TS_CINDEX_2;
#elif XPT2046_ORIENTATION == 3
int32_t ts_cindex[7] = TS_CINDEX_3;
#endif

static void xpt2046_Init(uint16_t DeviceAddr)
{
  (void)DeviceAddr;
  TS_IO_Init();
}

static uint16_t xpt2046_ReadID(uint16_t DeviceAddr)
{
  (void)DeviceAddr;
  return 0x2046;
}

static void xpt2046_Reset(uint16_t DeviceAddr)
{
  (void)DeviceAddr;
}

static void xpt2046_TS_Start(uint16_t DeviceAddr)
{
  (void)DeviceAddr;
}

static uint8_t xpt2046_TS_DetectTouch(uint16_t DeviceAddr)
{
  (void)DeviceAddr;
  return TS_IO_DetectToch();
}

static void xpt2046_TS_GetXY(uint16_t DeviceAddr, uint16_t *X, uint16_t *Y)
{
  (void)DeviceAddr;
  *X = TS_IO_GetX();
  *Y = TS_IO_GetY();
}

static void xpt2046_TS_EnableIT(uint16_t DeviceAddr)  { (void)DeviceAddr; }
static void xpt2046_TS_ClearIT(uint16_t DeviceAddr)   { (void)DeviceAddr; }
static uint8_t xpt2046_TS_GetITStatus(uint16_t DeviceAddr) { (void)DeviceAddr; return 0; }
static void xpt2046_TS_DisableIT(uint16_t DeviceAddr) { (void)DeviceAddr; }
