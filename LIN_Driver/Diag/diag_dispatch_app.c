/**
 * @file diag_dispatch_app.c
 * @brief App-side UDS SID dispatch (OEM questionnaire gates).
 *
 * Boot builds use diag_dispatch_boot_process() instead.
 * Gate matrix: diag_sid_gates.h
 *
 * App never stays in Programming for UDS: 10 02 sets Programming then DFU→Boot.
 * Any request while already in Programming is rejected (SNSIAS).
 *
 * Note: 0x2E Extended+Phys+Level1 is enforced in diag_write_data_by_id()
 * (diag_did_uds.c), not in this switch.
 *
 * Formerly: diag_profile_app.c
 */

#include "diag_dispatch_app.h"
#include "diag_sid_gates.h"
#include "diag_session.h"
#include "diag_services_app.h"
#include "diag_did_uds.h"
#include "diag_routine.h"
#include "diag_reset.h"
#include "diag_runtime.h"
#include "diag_security.h"
#include "tp_var.h"
#include "diag_cfg.h"

void diag_dispatch_app_process(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                               uint8_t u8Sid,
                               void *pvData,
                               uint32_t u32Length)
{
  tp_var_flush_tx();
  diag_timer_refresh_s3();

  /* Programming is only a handoff flag before reset; no App UDS in that session. */
  if (diag_var_is_programming_session() != 0u)
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNSIAS);
    return;
  }

  switch (u8Sid)
  {
    case BL_DIAG_SID_SESSION_CONTROL:
      diag_session_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_CLEAR_DTC:
      diag_clear_dtc(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_READ_DTC_INFO:
      diag_read_dtc_info(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_COMM_CONTROL:
      diag_communication_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_CONTROL_DTC:
      diag_control_dtc_setting(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_ECU_RESET:
      diag_ecu_reset(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_READ_DATA_BY_ID:
      diag_read_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_WRITE_DATA_BY_ID:
      diag_write_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_IO_CONTROL:
      diag_io_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_SECURITY_ACCESS:
      if (!diag_var_is_extended_session())
      {
        diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNSIAS);
        break;
      }
      diag_security_access(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TESTER_PRESENT:
      diag_tester_present(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_ROUTINE_CONTROL:
      /* App: 0203 prog-cond only; other RIDs → ROOR inside diag_routine. */
      diag_routine_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    default:
      diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNS);
      break;
  }
}
