#ifndef __XPT2046_H
#define __XPT2046_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ts.h"

#define XPT2046_ORIENTATION    1

#define TS_CINDEX_0            {1444723, 5348, -114234, 421806850, -131233, -975, 521525308}
#define TS_CINDEX_1            {1444723, -131233, -975, 521525308, -5348, 114234, -76518053}
#define TS_CINDEX_2            {1444723, -5348, 114234, -76518053, 131233, 975, -60658671}
#define TS_CINDEX_3            {1444723, 131233, 975, -60658671, 5348, -114234, 421806850}

extern TS_DrvTypeDef xpt2046_ts_drv;

#ifdef __cplusplus
}
#endif

#endif /* __XPT2046_H */
