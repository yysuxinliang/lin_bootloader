/**
 * @file diag_did_uds.c
 * @brief UDS 0x22 / 0x2E DID access
 */

#include "diag_did_uds.h"
#include "diag_runtime.h"
#include "diag_did.h"
#include "diag_security.h"
#include "diag_cfg.h"
#include "bl_cfg.h"
#include "tp_core.h"

#define DIAG_RDBI_MAX_RESP  (2u + DIAG_DID_F184_LEN)

/* ---- 0x22 helpers ---- */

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

  tp_response_process(psProcessor, 0x62u, au8Resp, (uint32_t)(2u + u8DidLen));
}

/* ---- 0x2E helpers ---- */

static uint8_t diag_wdbi_get_did_len(uint16_t u16Did)
{
  switch (u16Did)
  {
    case DIAG_DID_ID_F184:
      return DIAG_DID_F184_LEN;
    case DIAG_DID_ID_F190:
      return DIAG_DID_F190_LEN;
    case DIAG_DID_ID_F1B2:
      return DIAG_DID_F1B2_LEN;
    default:
      return 0u;
  }
}

static uint8_t diag_wdbi_payload_offset(const uint8_t *pu8Data,
                                        uint32_t u32Length,
                                        uint8_t u8DataLen,
                                        uint8_t *pu8Suppress)
{
  if ((pu8Data == 0) || (u32Length < (2u + u8DataLen)))
    return 0xFFu;

  *pu8Suppress = 0u;

  if ((pu8Data[0] & 0xF0u) == 0xF0u)
    return 0u;

  if ((pu8Data[0] == BL_DIAG_DID_CTRL_RESPOND) || (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS))
  {
    if (u32Length < (1u + 2u + u8DataLen))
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
  uint8_t  u8DidLen;
  uint8_t  au8Resp[2];
  uint8_t  u8Err;
  uint32_t u32ExpectLen;

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

#if BL_IS_APP()
  if (!diag_var_is_extended_session())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SNSIAS);
    return;
  }
  if (tp_req_is_functional(psProcessor) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SFNSIAS);
    return;
  }
  if (diag_security_is_level_unlocked(BL_DIAG_SEC_LEVEL_1) == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SAD);
    return;
  }
#endif

  if (u32Length < 2u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((pu8Data[0] & 0xF0u) == 0xF0u)
    u16Did = (uint16_t)(((uint16_t)pu8Data[0] << 8) | pu8Data[1]);
  else if ((pu8Data[0] == BL_DIAG_DID_CTRL_RESPOND) || (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS))
    u16Did = (uint16_t)(((uint16_t)pu8Data[1] << 8) | pu8Data[2]);
  else
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8DidLen = diag_wdbi_get_did_len(u16Did);
  if (u8DidLen == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_ROOR);
    return;
  }

  u8Off = diag_wdbi_payload_offset(pu8Data, u32Length, u8DidLen, &u8Suppress);
  if (u8Off == 0xFFu)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u32ExpectLen = (uint32_t)(u8Off + 2u + u8DidLen);
  if (u32Length != u32ExpectLen)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  diag_timer_refresh_s3();

  u8Err = diag_did_write(u16Did, &pu8Data[u8Off + 2u], u8DidLen);
  if (u8Err != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID,
                 (u8Err == 2u) ? BL_DIAG_NRC_ROOR :
                 (u8Err == 4u) ? BL_DIAG_NRC_GPF : BL_DIAG_NRC_CNC);
    return;
  }

  if (u8Suppress != 0u)
    return;

  au8Resp[0] = pu8Data[u8Off];
  au8Resp[1] = pu8Data[u8Off + 1u];
  tp_response_process(psProcessor, 0x6Eu, au8Resp, 2u);
}
