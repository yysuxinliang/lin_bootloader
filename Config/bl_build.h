#ifndef BL_BUILD_H
#define BL_BUILD_H

#define BL_STAY_IN_BOOT         1
#define BL_DEBUG_LIN_RX_ONLY    0
#define BL_DEBUG_UDS_TRACE      1

/* Master switch: 1 = UART1 debug output, 0 = silent (no print) */
#define BL_DEBUG_PRINT          1

/* LCM32F039 measured HSI/RCH; SysTick uses RCC_GetClockFreq() at runtime */
#define BL_CPU_CLK_HZ           16000000u

#endif /* BL_BUILD_H */
