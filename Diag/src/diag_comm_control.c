/**
 * @file diag_comm_control.c
 * @brief UDS 0x28 CommunicationControl (Phase1: positive response only)
 */

#include "diag_comm_control.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"
#include "tp_core.h"

void diag_communication_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 2u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_COMM_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0] & 0x7Fu;

  if ((u8SubFunc != 0x00u) && (u8SubFunc != 0x01u) && (u8SubFunc != 0x03u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_COMM_CONTROL, BL_DIAG_NRC_SFNS);
    return;
  }

  /* Phase2: bl_app_port->comm_disable(u8SubFunc, pu8Data[1]); */

  if ((pu8Data[0] & 0x80u) != 0u)
    return;

  u8Resp = u8SubFunc;
  tp_response_process(psProcessor, BL_DIAG_RSID_COMM_CONTROL, &u8Resp, 1u);
}
