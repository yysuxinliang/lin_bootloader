#ifndef BL_BUILD_H
#define BL_BUILD_H

#include "bl_role.h"

#define BL_STAY_IN_BOOT         0

/* LCM32F039 measured HSI/RCH; SysTick uses RCC_GetClockFreq() at runtime */
#define BL_CPU_CLK_HZ           16000000u

#endif /* BL_BUILD_H */
