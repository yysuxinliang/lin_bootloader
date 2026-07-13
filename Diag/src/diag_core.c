#include "diag_core.h"
#include "diag_profile_app.h"
#include "diag_clear_dtc.h"
#include "diag_comm_control.h"
#include "diag_dtc_setting.h"
#include "diag_session.h"
#include "bl_role.h"
#include "diag_tester.h"
#include "diag_routine.h"
#include "diag_download.h"
#include "diag_reset.h"
#include "diag_security.h"
#include "diag_rdbi.h"
#include "diag_wdbi.h"
#include "diag_gen.h"
#include "diag_var.h"
#include "bl_diag_cfg.h"

static uint8_t diag_core_require_programming(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid)
{
  if (!diag_var_is_programming_session())
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNSIAS);
    return 0u;
  }
  return 1u;
}

static uint8_t diag_core_require_security(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid)
{
  if (!diag_security_is_unlocked())
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SAD);
    return 0u;
  }
  return 1u;
}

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

    case BL_DIAG_SID_CLEAR_DTC:
      diag_clear_dtc(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_COMM_CONTROL:
      diag_communication_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_CONTROL_DTC:
      diag_control_dtc_setting(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_SECURITY_ACCESS:
      if (diag_core_require_programming(psProcessor, u8Sid))
        diag_security_access(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_ROUTINE_CONTROL:
      if (diag_core_require_programming(psProcessor, u8Sid) &&
          diag_core_require_security(psProcessor, u8Sid))
        diag_routine_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_REQUEST_DOWNLOAD:
      if (diag_core_require_programming(psProcessor, u8Sid) &&
          diag_core_require_security(psProcessor, u8Sid))
        diag_request_download(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TRANSFER_DATA:
      if (diag_core_require_programming(psProcessor, u8Sid) &&
          diag_core_require_security(psProcessor, u8Sid))
        diag_transfer_data(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TRANSFER_EXIT:
      if (diag_core_require_programming(psProcessor, u8Sid) &&
          diag_core_require_security(psProcessor, u8Sid))
        diag_transfer_exit(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_ECU_RESET:
      if (diag_core_require_programming(psProcessor, u8Sid))
        diag_ecu_reset(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_READ_DATA_BY_ID:
      diag_read_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_WRITE_DATA_BY_ID:
      if (diag_core_require_programming(psProcessor, u8Sid) &&
          diag_core_require_security(psProcessor, u8Sid))
        diag_write_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    default:
      diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNS);
      break;
  }
}

void tp_service_id_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length)
{
#if BL_IS_APP()
  diag_profile_app_process(psProcessor, u8Sid, pvData, u32Length);
#else
  diag_core_sid_process(psProcessor, u8Sid, pvData, u32Length);
#endif
}
