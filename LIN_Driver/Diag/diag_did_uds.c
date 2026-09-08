/**
 * @file diag_did_uds.c
 * @brief UDS 0x22 / 0x2E DID access
 *
 * Boot 0x2E: 7F 2E 78 first, then sync NVM erase/program, then 6E (like 0x31/0x36).
 */

#include "diag_did_uds.h"
#include "diag_runtime.h"
#include "diag_did.h"
#include "diag_security.h"
#include "diag_cfg.h"
#include "bl_cfg.h"
#include "bl_timer.h"
#include "tp_core.h"
#include "tp_var.h"
#include "iap_core.h"
#include "lin_var.h"
#include "lcm32f039.h"
#include <string.h>

/* Multi-DID RDBI: max 8, no duplicates; odd length / too many → IMLOIF; unknown DID → ROOR. */
#define DIAG_RDBI_MAX_DID   8u
#define DIAG_RDBI_MAX_RESP  (DIAG_RDBI_MAX_DID * (2u + DIAG_DID_F201_LEN))

#define DIAG_WDBI_NONE           0u
#define DIAG_WDBI_WAIT_78        1u
#define DIAG_WDBI_78_TIMEOUT_MS  2000u
#define DIAG_WDBI_DATA_MAX       DIAG_DID_F201_LEN

static volatile uint8_t  s_u8WdbiState;
static uint32_t s_u32Wdbi78Ms;
static uint16_t s_u16WdbiDid;
static uint8_t  s_u8WdbiLen;
static uint8_t  s_u8WdbiSuppress;
static uint8_t  s_au8WdbiDidId[2];
static uint8_t  s_au8WdbiData[DIAG_WDBI_DATA_MAX];

/* ---- 0x22 ---- */

void diag_read_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t  au8Resp[DIAG_RDBI_MAX_RESP];
  uint16_t au16Did[DIAG_RDBI_MAX_DID];
  uint8_t  u8Off;
  uint8_t  u8Cnt;
  uint8_t  u8DidLen;
  uint8_t  i;
  uint8_t  j;
  uint16_t u16Did;
  uint16_t u16RespLen;
  uint32_t u32DidBytes;

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

  /* Optional leading 00/80; else payload starts at DID (0xFxxx). */
  if ((pu8Data[0] & 0xF0u) == 0xF0u)
    u8Off = 0u;
  else if ((pu8Data[0] == BL_DIAG_DID_CTRL_RESPOND) || (pu8Data[0] == BL_DIAG_DID_CTRL_SUPPRESS))
    u8Off = 1u;
  else
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (u32Length < ((uint32_t)u8Off + 2u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u32DidBytes = u32Length - (uint32_t)u8Off;
  if (((u32DidBytes & 1u) != 0u) || (u32DidBytes > (uint32_t)(DIAG_RDBI_MAX_DID * 2u)))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8Cnt = (uint8_t)(u32DidBytes / 2u);
  diag_timer_refresh_s3();

  for (i = 0u; i < u8Cnt; i++)
  {
    u16Did = (uint16_t)(((uint16_t)pu8Data[u8Off + (uint8_t)(i * 2u)] << 8) |
                        pu8Data[u8Off + (uint8_t)(i * 2u) + 1u]);
    for (j = 0u; j < i; j++)
    {
      if (au16Did[j] == u16Did)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
        return;
      }
    }
    au16Did[i] = u16Did;
    if (diag_did_read(u16Did, au8Resp, &u8DidLen) != 0u)
    {
      diag_send_nrc(psProcessor, BL_DIAG_SID_READ_DATA_BY_ID, BL_DIAG_NRC_ROOR);
      return;
    }
  }

  u16RespLen = 0u;
  for (i = 0u; i < u8Cnt; i++)
  {
    au8Resp[u16RespLen++] = (uint8_t)((au16Did[i] >> 8) & 0xFFu);
    au8Resp[u16RespLen++] = (uint8_t)(au16Did[i] & 0xFFu);
    (void)diag_did_read(au16Did[i], &au8Resp[u16RespLen], &u8DidLen);
    u16RespLen = (uint16_t)(u16RespLen + u8DidLen);
  }

  tp_response_process(psProcessor, 0x62u, au8Resp, (uint32_t)u16RespLen);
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
#if BL_IS_APP()
    case DIAG_DID_ID_F201:
      return DIAG_DID_F201_LEN;
#endif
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

uint8_t diag_wdbi_is_busy(void)
{
  return (s_u8WdbiState != DIAG_WDBI_NONE) ? 1u : 0u;
}

void diag_write_data_by_id_task(void)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;
  uint8_t u8Err;
  uint8_t au8Resp[2];

  if (s_u8WdbiState != DIAG_WDBI_WAIT_78)
    return;

  /* Keep IRQ free until pending has been shifted out on 3D (or timeout). */
  if (lin_var_tx_bus_idle() == 0u)
  {
    if ((bl_timer_get_ms() - s_u32Wdbi78Ms) < DIAG_WDBI_78_TIMEOUT_MS)
      return;
  }

  s_u8WdbiState = DIAG_WDBI_NONE;

  u8Err = diag_did_write(s_u16WdbiDid, s_au8WdbiData, s_u8WdbiLen);
  psTp  = tp_var_get_processor();
  if (psTp == 0)
    return;

  if (u8Err != 0u)
  {
    diag_send_nrc(psTp, BL_DIAG_SID_WRITE_DATA_BY_ID,
                  (u8Err == 2u) ? BL_DIAG_NRC_ROOR :
                  (u8Err == 4u) ? BL_DIAG_NRC_GPF : BL_DIAG_NRC_CNC);
    return;
  }

  if (s_u8WdbiSuppress != 0u)
    return;

  au8Resp[0] = s_au8WdbiDidId[0];
  au8Resp[1] = s_au8WdbiDidId[1];
  tp_response_process(psTp, 0x6Eu, au8Resp, 2u);
}

void diag_write_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint16_t u16Did;
  uint8_t  u8Off;
  uint8_t  u8Suppress;
  uint8_t  u8DidLen;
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

#if BL_IS_BOOT()
  /* F184: Ext or Prog + Level3; other writable DIDs: Prog + Level3 only. */
  if (diag_security_is_level_unlocked(BL_DIAG_SEC_LEVEL_3) == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SAD);
    return;
  }
  if (u16Did == DIAG_DID_ID_F184)
  {
    if ((diag_var_is_extended_session() == 0u) &&
        (diag_var_is_programming_session() == 0u))
    {
      diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SNSIAS);
      return;
    }
  }
  else if (diag_var_is_programming_session() == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_SNSIAS);
    return;
  }
#endif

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

  if (u8DidLen > DIAG_WDBI_DATA_MAX)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (s_u8WdbiState != DIAG_WDBI_NONE)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_CNC);
    return;
  }

  if (iap_is_busy() != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID, BL_DIAG_NRC_CNC);
    return;
  }

  diag_timer_refresh_s3();

  /* Buffer request; NVM erase/program runs after 7F 2E 78 has left TX FIFO. */
  s_u16WdbiDid      = u16Did;
  s_u8WdbiLen       = u8DidLen;
  s_u8WdbiSuppress  = u8Suppress;
  s_au8WdbiDidId[0] = pu8Data[u8Off];
  s_au8WdbiDidId[1] = pu8Data[u8Off + 1u];
  memcpy(s_au8WdbiData, &pu8Data[u8Off + 2u], u8DidLen);

  diag_send_pending(psProcessor, BL_DIAG_SID_WRITE_DATA_BY_ID);
  s_u32Wdbi78Ms = bl_timer_get_ms();
  __disable_irq();
  s_u8WdbiState = DIAG_WDBI_WAIT_78;
  __enable_irq();
}
