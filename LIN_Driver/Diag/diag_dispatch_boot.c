/**
 * @file diag_dispatch_boot.c
 * @brief Boot UDS SID dispatch + Boot-side session/security gates.
 *
 * App builds do NOT enter diag_dispatch_boot_process()
 * (see tp_service_id_process -> diag_dispatch_app_process).
 * Gate matrix: diag_sid_gates.h
 *
 * Formerly: diag_core.c
 */

#include "diag_dispatch_boot.h"
#include "diag_sid_gates.h"
#include "diag_dispatch_app.h"
#include "diag_services_app.h"
#include "diag_did_uds.h"
#include "diag_session.h"
#include "bl_cfg.h"
#include "diag_routine.h"
#include "diag_download.h"
#include "diag_reset.h"
#include "diag_security.h"
#include "diag_runtime.h"
#include "diag_cfg.h"
#include "tp_core.h"

static uint8_t diag_dispatch_boot_require_programming(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                                      uint8_t u8Sid)
{
  if (!diag_var_is_programming_session())
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNSIAS);
    return 0u;
  }
  return 1u;
}

static uint8_t diag_dispatch_boot_require_security_level(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                                         uint8_t u8Sid,
                                                         uint8_t u8Level)
{
  if (diag_security_is_level_unlocked(u8Level) == 0u)
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SAD);
    return 0u;
  }
  return 1u;
}

static uint8_t diag_dispatch_boot_require_physical(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                                   uint8_t u8Sid)
{
  if (tp_req_is_functional(psProcessor) != 0u)
  {
    diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SFNSIAS);
    return 0u;
  }
  return 1u;
}

void diag_dispatch_boot_process(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                uint8_t u8Sid,
                                void *pvData,
                                uint32_t u32Length)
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
      /* Ext or Programming; Default → 7F. */
      if (diag_var_is_extended_session() || diag_var_is_programming_session())
        diag_security_access(psProcessor, (uint8_t *)pvData, u32Length);
      else
        diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNSIAS);
      break;

    case BL_DIAG_SID_ROUTINE_CONTROL:
      /* Per-RID session/security inside diag_routine (0203 Ext; flash RIDs Ext|Prog+L3). */
      diag_routine_control(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_REQUEST_DOWNLOAD:
      /* OEM: Programming + Phys + Level3. */
      if (diag_dispatch_boot_require_programming(psProcessor, u8Sid) &&
          diag_dispatch_boot_require_physical(psProcessor, u8Sid) &&
          diag_dispatch_boot_require_security_level(psProcessor, u8Sid, BL_DIAG_SEC_LEVEL_3))
        diag_request_download(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TRANSFER_DATA:
      /* OEM: Programming + Phys; security N after 34. */
      if (diag_dispatch_boot_require_programming(psProcessor, u8Sid) &&
          diag_dispatch_boot_require_physical(psProcessor, u8Sid))
        diag_transfer_data(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_TRANSFER_EXIT:
      if (diag_dispatch_boot_require_programming(psProcessor, u8Sid) &&
          diag_dispatch_boot_require_physical(psProcessor, u8Sid))
        diag_transfer_exit(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_ECU_RESET:
      /* OEM: 11 01 hardReset supported in Default / Programming / Extended (Phys+Func). */
      diag_ecu_reset(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_READ_DATA_BY_ID:
      /* OEM: all sessions, no security. */
      diag_read_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    case BL_DIAG_SID_WRITE_DATA_BY_ID:
      /* Physical only here; session/L3 per-DID in diag_write_data_by_id
       * (F184: Ext|Prog + L3; other writable: Prog + L3). */
      if (diag_dispatch_boot_require_physical(psProcessor, u8Sid))
        diag_write_data_by_id(psProcessor, (uint8_t *)pvData, u32Length);
      break;

    default:
      diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_SNS);
      break;
  }
}

void tp_service_id_process(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                           uint8_t u8Sid,
                           void *pvData,
                           uint32_t u32Length)
{
#if BL_IS_APP()
  diag_dispatch_app_process(psProcessor, u8Sid, pvData, u32Length);
#else
  diag_dispatch_boot_process(psProcessor, u8Sid, pvData, u32Length);
#endif
}
