/**
 * @file bl_cfg.h
 * @brief Build / role / LIN protocol switches
 *
 * Keil:
 *   Boot — leave BL_BUILD_ROLE undefined (defaults BOOT) or =BL_ROLE_BOOT
 *   App  — BL_BUILD_ROLE=BL_ROLE_APP (+ BL_TIMER_NO_SYSTICK_HANDLER if needed)
 */

#ifndef BL_CFG_H
#define BL_CFG_H

/* ---- Role (Boot / App) ---- */
#define BL_ROLE_BOOT  1u
#define BL_ROLE_APP   2u

#ifndef BL_BUILD_ROLE
#define BL_BUILD_ROLE  BL_ROLE_BOOT
#endif

#define BL_IS_BOOT()  (BL_BUILD_ROLE == BL_ROLE_BOOT)
#define BL_IS_APP()   (BL_BUILD_ROLE == BL_ROLE_APP)

/* ---- Build ---- */
#define BL_STAY_IN_BOOT         0
/* 1 = UART1(PA2/PA3@256000) print DFU magic on Boot entry; set 0 when done */
#define BL_DEBUG_DFU_MAGIC      0
/* LCM32F039 measured HSI/RCH; SysTick uses RCC_GetClockFreq() at runtime */
#define BL_CPU_CLK_HZ           16000000u

/* ---- LIN protocol ---- */
#define BL_LIN_BAUDRATE         19200u
#define BL_NAD                  0x02u

#endif /* BL_CFG_H */
