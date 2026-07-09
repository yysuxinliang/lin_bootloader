#include "diag_session.h"
#include "diag_gen.h"
#include "diag_var.h"
#include "diag_timer.h"
#include "diag_security.h"
#include "diag_download.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_dbg_3d.h"
#include "tp_var.h"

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
#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
      BL_DBG_3D_STR("10:02 in s=");
      BL_DBG_3D_U32((uint32_t)diag_var_get_session());
      BL_DBG_3D_STR(" dl=");
      BL_DBG_3D_U32((uint32_t)diag_download_is_active());
      BL_DBG_3D_STR(" xc=");
      BL_DBG_3D_U32((uint32_t)diag_download_is_xfer_complete());
      BL_DBG_3D_STR(" tp=");
      BL_DBG_3D_U32((uint32_t)tp_var_debug_pdu_active());
      BL_DBG_3D_NL();
#endif
      diag_var_set_session(DIAG_SESSION_PROGRAMMING);
      diag_security_lock();
      diag_timer_refresh_s3();
      if ((u8SubFunc & 0x80u) == 0u)
      {
        diag_send_session_positive(psProcessor, BL_DIAG_SUBFUNC_PROG_SESSION);
#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
        BL_DBG_3D_STR("10:02 q50 txq=");
        BL_DBG_3D_U32((uint32_t)(tp_var_tx_fifo_empty() ? 0u : 1u));
        BL_DBG_3D_STR(" t=");
        BL_DBG_3D_U32(BL_DBG_3D_MS());
        BL_DBG_3D_NL();
#endif
      }
      break;

    case BL_DIAG_SUBFUNC_EXT_SESSION:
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
