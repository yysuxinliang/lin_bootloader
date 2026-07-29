#include "iap_core.h"
#include "bl_flash.h"
#include "diag_cfg.h"
#include "bl_timer.h"
#include "diag_runtime.h"
#include "diag_download.h"
#include "tp_var.h"

static IAP_E_PENDING_ENUM s_eIapPending;
static uint8_t            s_u8XferBlockSeq;
static uint32_t           s_u32ProgBlockAddr;
static uint32_t           s_u32ProgBlockLen;
static uint32_t           s_u32Erase78WaitMs;

#define IAP_ERASE_78_TX_TIMEOUT_MS  2000u

static void iap_clear_pending(void);

void iap_init(void)
{
  s_eIapPending    = IAP_PENDING_NONE;
  s_u8XferBlockSeq = 0u;
}

uint8_t iap_is_busy(void)
{
  if (s_eIapPending != IAP_PENDING_NONE)
    return 1u;
  if (bl_flash_get_state() == BL_FLASH_BUSY_ERASE)
    return 1u;
  if (bl_flash_get_state() == BL_FLASH_BUSY_PROGRAM)
    return 1u;
  return 0u;
}

void iap_reset_if_idle(void)
{
  BL_E_FLASH_STATE_ENUM eState;

  eState = bl_flash_get_state();
  if ((eState == BL_FLASH_BUSY_ERASE) || (eState == BL_FLASH_BUSY_PROGRAM))
    return;

  s_u8XferBlockSeq = 0u;
  iap_clear_pending();
}

static void iap_clear_pending(void)
{
  s_eIapPending = IAP_PENDING_NONE;
  bl_flash_reset_idle();
}

uint8_t iap_erase_app_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  if (iap_is_busy())
    return 1u;

  diag_send_pending(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL);
  s_u32Erase78WaitMs = bl_timer_get_ms();
  s_eIapPending      = IAP_ERASE_WAIT_78;
  return 0u;
}

uint8_t iap_program_block_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                              uint32_t u32Addr,
                              const uint8_t *pu8Data,
                              uint32_t u32Len,
                              uint8_t u8BlockSeq)
{
  uint8_t u8Err;

  if (iap_is_busy())
    return 1u;

  diag_send_pending(psProcessor, BL_DIAG_SID_TRANSFER_DATA);
  u8Err = bl_flash_program_start(u32Addr, pu8Data, u32Len);
  if (u8Err != 0u)
    return u8Err;

  s_u8XferBlockSeq   = u8BlockSeq;
  s_u32ProgBlockAddr = u32Addr;
  s_u32ProgBlockLen  = u32Len;
  s_eIapPending      = IAP_PENDING_PROGRAM;
  return 0u;
}

void iap_task(void)
{
  LIN_S_TL_PROCESSOR_STRU *psProcessor;
  BL_E_FLASH_STATE_ENUM eState;
  uint8_t u8Resp[4];
  uint8_t u8Block;
  uint8_t u8Err;

  if (s_eIapPending == IAP_ERASE_WAIT_78)
  {
    if (tp_var_tx_fifo_empty() == 0u)
    {
      if ((bl_timer_get_ms() - s_u32Erase78WaitMs) < IAP_ERASE_78_TX_TIMEOUT_MS)
        return;
    }

    u8Err = bl_flash_erase_app_start();
    if (u8Err != 0u)
    {
      psProcessor = tp_var_get_processor();
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_GPF);
      iap_clear_pending();
      return;
    }

    s_eIapPending = IAP_PENDING_ERASE;
    return;
  }

  if (s_eIapPending == IAP_PENDING_NONE)
    return;

  eState = bl_flash_get_state();
  if ((eState != BL_FLASH_DONE) && (eState != BL_FLASH_ERROR))
    return;

  psProcessor = tp_var_get_processor();

  if (s_eIapPending == IAP_PENDING_ERASE)
  {
    if (eState == BL_FLASH_DONE)
    {
      u8Resp[0] = 0x01u;
      u8Resp[1] = 0xFFu;
      u8Resp[2] = 0x00u;
      u8Resp[3] = BL_DIAG_ROUTINE_ACK;
      tp_response_process(psProcessor, 0x71u, u8Resp, 4u);
    }
    else
    {
      u8Resp[0] = 0x01u;
      u8Resp[1] = 0xFFu;
      u8Resp[2] = 0x00u;
      u8Resp[3] = BL_DIAG_ROUTINE_NACK;
      tp_response_process(psProcessor, 0x71u, u8Resp, 4u);
    }
    iap_clear_pending();
  }
  else if (s_eIapPending == IAP_PENDING_PROGRAM)
  {
    if (eState == BL_FLASH_DONE)
    {
      diag_download_crc_feed(s_u32ProgBlockAddr, s_u32ProgBlockLen);
      u8Block = s_u8XferBlockSeq;
      tp_response_process(psProcessor, 0x76u, &u8Block, 1u);
    }
    else
    {
      diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_GPF);
    }
    iap_clear_pending();
  }
}
