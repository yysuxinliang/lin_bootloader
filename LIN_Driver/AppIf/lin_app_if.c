/**
 * @file lin_app_if.c
 * @brief Weak default stubs — Boot links without App; App overrides in lin_app_impl.c
 */

#include "lin_app_if.h"

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
#define LIN_APP_WEAK  __weak
#elif defined(__GNUC__)
#define LIN_APP_WEAK  __attribute__((weak))
#else
#define LIN_APP_WEAK
#endif

LIN_APP_WEAK void lin_app_on_session_default(void) { }
LIN_APP_WEAK void lin_app_on_session_programming(void) { }
LIN_APP_WEAK void lin_app_on_session_extended(void) { }
LIN_APP_WEAK void lin_app_on_ecu_reset(void) { }
LIN_APP_WEAK void lin_app_on_clear_dtc(void) { }
LIN_APP_WEAK void lin_app_on_rdti_01(uint8_t u8StatusMask) { (void)u8StatusMask; }
LIN_APP_WEAK void lin_app_on_rdti_02(uint8_t u8StatusMask) { (void)u8StatusMask; }
LIN_APP_WEAK void lin_app_on_rdti_04(uint8_t u8DtcHi, uint8_t u8DtcMid, uint8_t u8DtcLo, uint8_t u8RecNum)
{
  (void)u8DtcHi; (void)u8DtcMid; (void)u8DtcLo; (void)u8RecNum;
}
LIN_APP_WEAK void lin_app_on_rdti_06(uint8_t u8DtcHi, uint8_t u8DtcMid, uint8_t u8DtcLo, uint8_t u8RecNum)
{
  (void)u8DtcHi; (void)u8DtcMid; (void)u8DtcLo; (void)u8RecNum;
}
LIN_APP_WEAK void lin_app_on_rdti_0A(void) { }
LIN_APP_WEAK void lin_app_on_dtc_setting(uint8_t u8Enable) { (void)u8Enable; }
LIN_APP_WEAK void lin_app_on_comm_enable(void) { }
LIN_APP_WEAK void lin_app_on_comm_disable(void) { }

LIN_APP_WEAK void lin_app_signal_init(void) { }
