#include "diag_core.h"
#include "diag_session.h"
#include "diag_tester.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_system.h"

void diag_core_sid_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length)
{
  switch (u8Sid)
  {
    case BL_DIAG_SID_SESSION_CONTROL:
      diag_session_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TESTER_PRESENT:
      diag_tester_present(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    default:
      diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNS);
#if BL_DEBUG_UDS_TRACE
      bl_dbg_print_str("UDS TX: 7F ");
      bl_dbg_print_hex(&u8Sid, 1u);
      bl_dbg_print_str(" 11\r\n");
#endif
      break;
  }
}

void tp_service_id_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length)
{
  diag_core_sid_process(psProcessor, u8Sid, pvData, u32Length);
}
