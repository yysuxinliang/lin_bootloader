/**
 * @file diag_clear_dtc.c
 * @brief UDS 0x14 ClearDiagnosticInformation (Phase1: positive response only)
 */

#include "diag_clear_dtc.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"
#include "tp_core.h"

void diag_clear_dtc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  (void)pu8Data;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 3u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_CLEAR_DTC, BL_DIAG_NRC_IMLOIF);
    return;
  }

  /* Phase2: bl_app_port->clear_dtc(); */
  tp_response_process(psProcessor, BL_DIAG_RSID_CLEAR_DTC, 0, 0u);
}
