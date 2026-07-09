#ifndef BL_BUILD_H
#define BL_BUILD_H

#include "bl_role.h"

#define BL_STAY_IN_BOOT         0

/* 1 = enable UART debug port (bl_dbg_uart_init in main) */
#define BL_DEBUG_PRINT          1

/* 1 = 3C/3D + S3 trace via BL_DBG_3D_* in bl_dbg_3d.h (needs BL_DEBUG_PRINT=1) */
#define BL_DEBUG_3D_FIFO        1

/* LCM32F039 measured HSI/RCH; SysTick uses RCC_GetClockFreq() at runtime */
#define BL_CPU_CLK_HZ           16000000u

#endif /* BL_BUILD_H */
