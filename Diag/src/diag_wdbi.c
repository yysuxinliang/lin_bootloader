/**
 * @file diag_wdbi.c
 * @brief UDS 0x2E WriteDataByIdentifier (Phase1: F184 only)
 *
 * Standard host format: 2E F1 84 [19-byte fingerprint]
 *   TP payload (SID stripped): 21 bytes = DID(2) + data(19)
 *   Multi-frame FF total length including SID: 0x16 (22)
 *
 * Also accepts optional leading 0x00/0x80 control byte before DID (legacy).
 */

#include "diag_wdbi.h"
#include "diag_gen.h"
#include "diag_did_data.h"
#include "diag_timer.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_system.h"

static uint8_t diag_wdbi_payload_offset(const uint8_t *pu8Data, uint32_t u32Length, uint8_t *pu8Suppress)
{
  if ((pu8Data == 0) || (u32Length < (2u + DIAG_DID_F184_LEN)))
    return 0xFFu;

  *pu8Suppress = 0u;

  /* Standard UDS: DID starts at byte 0 (e.g. F1 84 ...) */
  if ((pu8Data[0] & 0xF0u) == 0xF0u)
    return 0u;

  /* Legacy: 00 = respond, 80 = suppress positive 6E */
  if ((pu8Data[0] == BL_DIAG_DID_CTRL_RESPOND) || (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS))
  {
    if (u32Length < (1u + 2u + DIAG_DID_F184_LEN))
      return 0xFFu;
    if (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS)
      *pu8Suppress = 1u;
    return 1u;
  }

  return 0xFFu;
}

void diag_write_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint16_t u16Did;
  uint8_t  u8Off;
  uint8_t  u8Suppress;
  uint8_t  au8Resp[2];
  uint8_t  u8Err;
  uint32_t u32ExpectLen;

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

  u8Off = diag_wdbi_payload_offset(pu8Data, u32Length, &u8Suppress);
  if (u8Off == 0xFFu)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u32ExpectLen = (uint32_t)(u8Off + 2u + DIAG_DID_F184_LEN);
  if (u32Length != u32ExpectLen)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  diag_timer_refresh_s3();

  u16Did = (uint16_t)(((uint16_t)pu8Data[u8Off] << 8) | pu8Data[u8Off + 1u]);
  if (u16Did != DIAG_DID_ID_F184)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_ROOR);
    return;
  }

  u8Err = diag_did_write(u16Did, &pu8Data[u8Off + 2u], DIAG_DID_F184_LEN);
  if (u8Err != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID,
                 (u8Err == 2u) ? BL_DIAG_NRC_ROOR : BL_DIAG_NRC_CNC);
    return;
  }

#if BL_DEBUG_PRINT && BL_DEBUG_DID
  bl_dbg_print_str("DID: 2E F184 ok len=");
  bl_dbg_print_u32(DIAG_DID_F184_LEN);
  bl_dbg_print_str("\r\n");
#endif

  if (u8Suppress != 0u)
    return;

  au8Resp[0] = pu8Data[u8Off];
  au8Resp[1] = pu8Data[u8Off + 1u];
  tp_response_process(psProcessor, 0x6Eu, au8Resp, 2u);
}
