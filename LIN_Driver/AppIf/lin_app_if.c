/**
 * @file lin_app_if.c
 * @brief Weak default stubs — Boot links without App; App overrides in lin_app_impl.c
 */

#include "lin_app_if.h"

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
#  define LIN_APP_WEAK  __weak
#elif defined(__GNUC__)
#  define LIN_APP_WEAK  __attribute__((weak))
#else
#  define LIN_APP_WEAK
#endif

LIN_APP_WEAK void lin_app_on_10_01_default_session(void) { }
LIN_APP_WEAK void lin_app_on_10_02_programming_session(void) { }
LIN_APP_WEAK void lin_app_on_10_03_extended_session(void) { }
LIN_APP_WEAK void lin_app_on_11_01_hard_reset(void) { }
LIN_APP_WEAK void lin_app_on_14_clear_diagnostic_info(void) { }

LIN_APP_WEAK uint16_t lin_app_on_19_01_number_of_dtc_by_status_mask(uint8_t u8StatusMask,
                                                                   uint8_t *pu8Out,
                                                                   uint16_t u16Max)
{
  (void)u8StatusMask; (void)pu8Out; (void)u16Max;
  return 0u;
}

LIN_APP_WEAK uint16_t lin_app_on_19_02_dtc_by_status_mask(uint8_t u8StatusMask,
                                                         uint8_t *pu8Out,
                                                         uint16_t u16Max)
{
  (void)u8StatusMask; (void)pu8Out; (void)u16Max;
  return 0u;
}

LIN_APP_WEAK uint16_t lin_app_on_19_04_snapshot_record_by_dtc(uint8_t u8DtcHi,
                                                             uint8_t u8DtcMid,
                                                             uint8_t u8DtcLo,
                                                             uint8_t u8RecNum,
                                                             uint8_t *pu8Out,
                                                             uint16_t u16Max)
{
  (void)u8DtcHi; (void)u8DtcMid; (void)u8DtcLo; (void)u8RecNum;
  (void)pu8Out; (void)u16Max;
  return 0u;
}

LIN_APP_WEAK uint16_t lin_app_on_19_06_extended_data_by_dtc(uint8_t u8DtcHi,
                                                           uint8_t u8DtcMid,
                                                           uint8_t u8DtcLo,
                                                           uint8_t u8RecNum,
                                                           uint8_t *pu8Out,
                                                           uint16_t u16Max)
{
  (void)u8DtcHi; (void)u8DtcMid; (void)u8DtcLo; (void)u8RecNum;
  (void)pu8Out; (void)u16Max;
  return 0u;
}

LIN_APP_WEAK uint16_t lin_app_on_19_0A_supported_dtc(uint8_t *pu8Out, uint16_t u16Max)
{
  (void)pu8Out; (void)u16Max;
  return 0u;
}

LIN_APP_WEAK void lin_app_on_28_00_enable_rx_tx(void) { }
LIN_APP_WEAK void lin_app_on_28_03_disable_rx_tx(void) { }

/* Boot / no-actuator: programming conditions always pass. */
LIN_APP_WEAK uint8_t lin_app_on_31_0203_prog_cond_check(void)
{
  return 0u; /* ACK */
}

LIN_APP_WEAK void lin_app_on_85_control_dtc_setting(uint8_t u8Enable) { (void)u8Enable; }

LIN_APP_WEAK void lin_app_on_2f_0200_short_term_adjust(uint8_t u8DutyPct)
{
  (void)u8DutyPct;
}

LIN_APP_WEAK uint8_t lin_app_on_22_f201_read(uint8_t *pu8Buf, uint8_t *pu8Len)
{
  (void)pu8Buf;
  (void)pu8Len;
  return 1u;
}

LIN_APP_WEAK uint8_t lin_app_on_2e_f201_write(const uint8_t *pu8Buf, uint8_t u8Len)
{
  (void)pu8Buf;
  (void)u8Len;
  return 2u;
}

LIN_APP_WEAK uint8_t lin_app_on_2e_f201_is_writable(void)
{
  return 0u;
}

LIN_APP_WEAK void lin_app_signal_init(void) { }
