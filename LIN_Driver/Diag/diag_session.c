/**
 * @file diag_session.c
 * @brief UDS 0x10 — Boot session matrix + App 10 02 DFU handoff (Wuling)
 */

#include "diag_session.h"
#include "diag_runtime.h"
#include "diag_security.h"
#include "diag_download.h"
#include "diag_did.h"
#include "diag_cfg.h"
#include "bl_cfg.h"
#include "bl_boot.h"
#include "iap_core.h"
#include "tp_var.h"
#include "tp_core.h"
#include "lin_var.h"
#include "lin_app_if.h"
#if BL_IS_APP()
#include "diag_reset.h"
#endif

#if BL_IS_BOOT()
static void diag_session_boot_prep_clear(void)
{
  iap_reset_if_idle();
  diag_download_reset();
  (void)LIN_u8SlaveStop(lin_var_get_slave_handle());
  tp_var_flush_tx();
  lin_var_recover();
}

static uint8_t diag_session_boot_transition_ok(uint8_t u8Target, uint8_t u8Functional)
{
  uint8_t u8Cur = diag_var_get_session();

  switch (u8Target)
  {
    case BL_DIAG_SUBFUNC_DEFAULT_SESSION:
      return 1u;
    case BL_DIAG_SUBFUNC_PROG_SESSION:
      if (u8Functional != 0u)
        return 0u;
      if ((u8Cur == DIAG_SESSION_EXTENDED) || (u8Cur == DIAG_SESSION_PROGRAMMING))
        return 1u;
      return 0u;
    case BL_DIAG_SUBFUNC_EXT_SESSION:
      if (u8Cur == DIAG_SESSION_PROGRAMMING)
        return 0u;
      return 1u;
    default:
      return 0u;
  }
}
#endif

void diag_session_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Target;
  uint8_t u8Suppress;

  /* 0x10: exactly 1 byte after SID (sub-function only) */
  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length != 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc  = pu8Data[0];
  u8Target   = (uint8_t)(u8SubFunc & 0x7Fu);
  u8Suppress = (uint8_t)((u8SubFunc & 0x80u) != 0u ? 1u : 0u);

  if ((u8Target != BL_DIAG_SUBFUNC_DEFAULT_SESSION) &&
      (u8Target != BL_DIAG_SUBFUNC_PROG_SESSION) &&
      (u8Target != BL_DIAG_SUBFUNC_EXT_SESSION))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNS);
    return;
  }

#if BL_IS_BOOT()
  if (diag_session_boot_transition_ok(u8Target, tp_req_is_functional(psProcessor)) == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNSIAS);
    return;
  }

  switch (u8Target)
  {
    case BL_DIAG_SUBFUNC_DEFAULT_SESSION:
      diag_var_set_session(DIAG_SESSION_DEFAULT);
      diag_security_lock();
      lin_app_on_10_01_default_session();
      if (u8Suppress == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_DEFAULT_SESSION);
      /* 50 01 (if any) then jump App when valid; else stay in Boot. */
      bl_boot_schedule_jump_after_tx();
      break;

    case BL_DIAG_SUBFUNC_PROG_SESSION:
      diag_session_boot_prep_clear();
      diag_var_set_session(DIAG_SESSION_PROGRAMMING);
      diag_security_lock();
      diag_timer_refresh_s3();
      lin_app_on_10_02_programming_session();
      if (u8Suppress == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_PROG_SESSION);
      break;

    case BL_DIAG_SUBFUNC_EXT_SESSION:
      diag_session_boot_prep_clear();
      diag_var_set_session(DIAG_SESSION_EXTENDED);
      diag_security_lock();
      diag_timer_refresh_s3();
      lin_app_on_10_03_extended_session();
      if (u8Suppress == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_EXT_SESSION);
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNS);
      break;
  }
#else
  /* App: 10 02 → DFU magic + reset into Boot Programming (Wuling); 11 01 also enters Boot */
  switch (u8Target)
  {
    case BL_DIAG_SUBFUNC_DEFAULT_SESSION:
      diag_security_lock();
      diag_var_set_session(DIAG_SESSION_DEFAULT);
      lin_app_on_10_01_default_session();
      if (u8Suppress == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_DEFAULT_SESSION);
      break;

    case BL_DIAG_SUBFUNC_PROG_SESSION:
      if (diag_var_is_extended_session() == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNSIAS);
        break;
      }
      if (tp_req_is_functional(psProcessor) != 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNSIAS);
        break;
      }
      diag_security_lock();
      diag_var_set_session(DIAG_SESSION_PROGRAMMING);
      diag_timer_refresh_s3();
      /* Stop actuators; one 7F 10 78 then DFU reset; Boot replies 50 02 (no App 78 replay). */
      lin_app_on_10_02_programming_session();
      if (u8Suppress == 0u)
        diag_send_pending(psProcessor, BL_DIAG_SID_SESSION_CONTROL);
      diag_dfu_schedule_programming();
      break;

    case BL_DIAG_SUBFUNC_EXT_SESSION:
      diag_security_lock();
      diag_var_set_session(DIAG_SESSION_EXTENDED);
      diag_timer_refresh_s3();
      lin_app_on_10_03_extended_session();
      if (u8Suppress == 0u)
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_EXT_SESSION);
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_SESSION_CONTROL, BL_DIAG_NRC_SFNS);
      break;
  }
#endif
}
