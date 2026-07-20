#include "diag_session.h"
#include "diag_gen.h"
#include "diag_var.h"
#include "diag_timer.h"
#include "diag_security.h"
#include "diag_download.h"
#include "bl_diag_cfg.h"
#include "bl_role.h"
#include "iap_core.h"
#include "tp_var.h"
#include "tp_core.h"
#include "lin_var.h"
#include "diag_did.h"

#if BL_IS_BOOT()
static void diag_session_boot_prep_clear(void)
{
  iap_reset_if_idle();
  diag_download_reset();
  tp_var_flush_tx();
  tp_transport_reset(tp_var_get_processor());
  lin_var_recover();
}
#endif

void diag_session_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0];

  switch (u8SubFunc & 0x7Fu)
  {
    case BL_DIAG_SUBFUNC_DEFAULT_SESSION:
      diag_var_set_session(DIAG_SESSION_DEFAULT);
      diag_security_lock();
      if ((u8SubFunc & 0x80u) == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_DEFAULT_SESSION);
      break;

    case BL_DIAG_SUBFUNC_PROG_SESSION:
#if BL_IS_BOOT()
      diag_session_boot_prep_clear();
#endif
      diag_var_set_session(DIAG_SESSION_PROGRAMMING);
      diag_security_lock();
      diag_timer_refresh_s3();
#if BL_IS_BOOT()
      diag_did_inc_prog_attempt();
#endif
      if ((u8SubFunc & 0x80u) == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_PROG_SESSION);
      break;

    case BL_DIAG_SUBFUNC_EXT_SESSION:
#if BL_IS_BOOT()
      diag_session_boot_prep_clear();
#endif
      diag_var_set_session(DIAG_SESSION_EXTENDED);
      diag_security_lock();
      diag_timer_refresh_s3();
      if ((u8SubFunc & 0x80u) == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_EXT_SESSION);
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNS);
      break;
  }
}
