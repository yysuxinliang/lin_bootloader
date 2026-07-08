/**
 * @file diag_dtc_setting.c
 * @brief UDS 0x85 ControlDTCSetting (Phase1: positive response only)
 */

#include "diag_dtc_setting.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"
#include "tp_core.h"

void diag_control_dtc_setting(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_CONTROL_DTC, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0] & 0x7Fu;

  if ((u8SubFunc != 0x01u) && (u8SubFunc != 0x02u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_CONTROL_DTC, BL_DIAG_NRC_SFNS);
    return;
  }

  /* Phase2: bl_app_port->dtc_disable() when u8SubFunc == 0x02 */

  if ((pu8Data[0] & 0x80u) != 0u)
    return;

  u8Resp = u8SubFunc;
  tp_response_process(psProcessor, BL_DIAG_RSID_CONTROL_DTC, &u8Resp, 1u);
}
