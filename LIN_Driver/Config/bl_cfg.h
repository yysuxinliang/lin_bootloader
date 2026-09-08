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
/* After App Valid: wait this long for 31 01 DD 01 before jump App */
#define BL_STAY_IN_BOOT_WINDOW_MS  20u
/* Boot: 48 MHz via HSI_SetSysClockTo48(); fixed BL_CPU_CLK_HZ for SysTick/UART */
#if BL_IS_BOOT()
#define BL_CPU_CLK_HZ           48000000u
#else
#define BL_CPU_CLK_HZ           48000000u  /* App fallback if RCC read fails */
#endif

/* ---- LIN protocol ---- */
#define BL_LIN_BAUDRATE         19200u
#define BL_NAD                  0x59u

#endif /* BL_CFG_H */
