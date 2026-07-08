/**
 * @file diag_profile_app.c
 * @brief App-side UDS profile: prep sequence before programming session / bootloader
 */

#include "diag_profile_app.h"
#include "diag_session.h"
#include "diag_tester.h"
#include "diag_clear_dtc.h"
#include "diag_comm_control.h"
#include "diag_dtc_setting.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"

void diag_profile_app_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length)
{
  switch (u8Sid)
  {
    case BL_DIAG_SID_SESSION_CONTROL:
      diag_session_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_CLEAR_DTC:
      diag_clear_dtc(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_COMM_CONTROL:
      diag_communication_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_CONTROL_DTC:
      diag_control_dtc_setting(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TESTER_PRESENT:
      diag_tester_present(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    default:
      diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNS);
      break;
  }
}
