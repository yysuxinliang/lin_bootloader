/**
 * @file diag_rdbi.c
 * @brief UDS 0x22 ReadDataByIdentifier (single DID per request)
 *
 * Standard host format: 22 F1 84
 *   TP payload (SID stripped): 2 bytes = DID only
 *
 * Also accepts optional leading 0x00 before DID (legacy).
 */

#include "diag_rdbi.h"
#include "diag_gen.h"
#include "diag_did_data.h"
#include "diag_timer.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_system.h"

#define DIAG_RDBI_MAX_RESP  (2u + DIAG_DID_F1C1_LEN)

static uint8_t diag_rdbi_payload_offset(const uint8_t *pu8Data, uint32_t u32Length)
{
  if ((pu8Data == 0) || (u32Length < 2u))
    return 0xFFu;

  if ((pu8Data[0] & 0xF0u) == 0xF0u)
    return 0u;

  if ((pu8Data[0] == BL_DIAG_DID_CTRL_RESPOND) || (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS))
  {
    if (u32Length < 3u)
      return 0xFFu;
    return 1u;
  }

  return 0xFFu;
}

void diag_read_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t  au8Resp[DIAG_RDBI_MAX_RESP];
  uint16_t u16Did;
  uint8_t  u8DidLen;
  uint8_t  u8Off;
  uint8_t  u8Err;

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

  u8Off = diag_rdbi_payload_offset(pu8Data, u32Length);
  if (u8Off == 0xFFu)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (u32Length != (uint32_t)(u8Off + 2u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  diag_timer_refresh_s3();

  u16Did = (uint16_t)(((uint16_t)pu8Data[u8Off] << 8) | pu8Data[u8Off + 1u]);
  u8Err  = diag_did_read(u16Did, &au8Resp[2], &u8DidLen);
  if (u8Err != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_ROOR);
    return;
  }

  au8Resp[0] = pu8Data[u8Off];
  au8Resp[1] = pu8Data[u8Off + 1u];

#if BL_DEBUG_PRINT && BL_DEBUG_DID
  if (u16Did == DIAG_DID_ID_F184)
  {
    bl_dbg_print_str("DID: 22 F184 rd ");
    bl_dbg_print_hex(&au8Resp[2], u8DidLen);
    bl_dbg_print_str("\r\n");
  }
#endif

  tp_response_process(psProcessor, 0x62u, au8Resp, (uint32_t)(2u + u8DidLen));
}
