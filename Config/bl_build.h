#ifndef BL_BUILD_H
#define BL_BUILD_H

#include "bl_role.h"

#define BL_STAY_IN_BOOT         0
#define BL_DEBUG_LIN_RX_ONLY    0
#define BL_DEBUG_UDS_TRACE      0

/* Master switch: 1 = UART1 debug output enabled */
#define BL_DEBUG_PRINT          0

/* 1 = milestone erase/LIN logs only (ISR-safe, no hex dump) */
#define BL_DEBUG_IAP_LITE       0

/* 1 = verbose per-page / per-3D logs (slow, do not use with upgrade) */
#define BL_DEBUG_IAP_ERASE      0

/* 1 = short SEC/DL/session/boot strings (requires BL_DEBUG_PRINT=1) */
#define BL_DEBUG_VERBOSE        0

/* 1 = 0x22/0x2E F184 hex dump on UART (requires BL_DEBUG_PRINT=1) */
#define BL_DEBUG_DID            0

/* LCM32F039 measured HSI/RCH; SysTick uses RCC_GetClockFreq() at runtime */
#define BL_CPU_CLK_HZ           16000000u

#endif /* BL_BUILD_H */
