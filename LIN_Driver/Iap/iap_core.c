#include "iap_core.h"
#include "bl_flash.h"
#include "diag_cfg.h"
#include "bl_timer.h"
#include "diag_runtime.h"
#include "diag_download.h"
#include "diag_did_uds.h"
#include "tp_var.h"
#include "lin_var.h"
#include "lcm32f039.h"

static volatile IAP_E_PENDING_ENUM s_eIapPending;
static uint8_t            s_u8XferBlockSeq;
static uint32_t           s_u32ProgBlockAddr;
static uint32_t           s_u32ProgBlockLen;
static const uint8_t     *s_pu8ProgData;
static uint32_t           s_u32Wait78Ms;

#define IAP_78_TX_TIMEOUT_MS  2000u

static void iap_clear_pending(void);

void iap_init(void)
{
  s_eIapPending    = IAP_PENDING_NONE;
  s_u8XferBlockSeq = 0u;
  s_pu8ProgData    = 0;
}

uint8_t iap_is_busy(void)
{
  if (s_eIapPending != IAP_PENDING_NONE)
    return 1u;
  if (diag_wdbi_is_busy() != 0u)
    return 1u;
  return 0u;
}

void iap_reset_if_idle(void)
{
  if (s_eIapPending != IAP_PENDING_NONE)
    return;

  s_u8XferBlockSeq = 0u;
  s_pu8ProgData    = 0;
  iap_clear_pending();
}

static void iap_clear_pending(void)
{
  s_eIapPending = IAP_PENDING_NONE;
  s_pu8ProgData = 0;
}

/** 1 = 78 taken by 3D (FIFO empty) or wait timed out. */
static uint8_t iap_78_tx_done(void)
{
  if (lin_var_tx_bus_idle() != 0u)
    return 1u;
  if ((bl_timer_get_ms() - s_u32Wait78Ms) >= IAP_78_TX_TIMEOUT_MS)
    return 1u;
  return 0u;
}

uint8_t iap_erase_app_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  if (iap_is_busy())
    return 1u;

  diag_download_clear_image();
  diag_send_pending(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL);
  s_u32Wait78Ms = bl_timer_get_ms();
  __disable_irq();
  s_eIapPending = IAP_ERASE_WAIT_78;
  __enable_irq();
  return 0u;
}

uint8_t iap_program_block_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                              uint32_t u32Addr,
                              const uint8_t *pu8Data,
                              uint32_t u32Len,
                              uint8_t u8BlockSeq)
{
  if (iap_is_busy())
    return 1u;
  if ((pu8Data == 0) || (u32Len == 0u))
    return 1u;

  diag_send_pending(psProcessor, BL_DIAG_SID_TRANSFER_DATA);
  s_u8XferBlockSeq   = u8BlockSeq;
  s_u32ProgBlockAddr = u32Addr;
  s_u32ProgBlockLen  = u32Len;
  s_pu8ProgData      = pu8Data;
  s_u32Wait78Ms      = bl_timer_get_ms();
  __disable_irq();
  s_eIapPending      = IAP_PROGRAM_WAIT_78;
  __enable_irq();
  return 0u;
}

void iap_task(void)
{
  LIN_S_TL_PROCESSOR_STRU *psProcessor;
  uint8_t u8Resp[4];
  uint8_t u8Block;
  uint8_t u8Err;

  if (s_eIapPending == IAP_ERASE_WAIT_78)
  {
    if (iap_78_tx_done() == 0u)
      return;

    /* One 78 out; sync erase; then final 71. Host waits P2*. */
    u8Err = bl_flash_set_app_valid(0u);
    if (u8Err == 0u)
      u8Err = bl_flash_erase_app_sync();

    psProcessor = tp_var_get_processor();
    u8Resp[0] = 0x01u;
    u8Resp[1] = 0xFFu;
    u8Resp[2] = 0x00u;
    u8Resp[3] = (u8Err == 0u) ? BL_DIAG_ROUTINE_ACK : BL_DIAG_ROUTINE_NACK;
    tp_response_process(psProcessor, 0x71u, u8Resp, 4u);
    iap_clear_pending();
    return;
  }

  if (s_eIapPending == IAP_PROGRAM_WAIT_78)
  {
    if (iap_78_tx_done() == 0u)
      return;

    /* One 78 out; sync program block; then final 76. */
    u8Err = bl_flash_program(s_u32ProgBlockAddr, s_pu8ProgData, s_u32ProgBlockLen);

    psProcessor = tp_var_get_processor();
    if (u8Err == 0u)
    {
      diag_download_crc_feed(s_u32ProgBlockAddr, s_u32ProgBlockLen);
      u8Block = s_u8XferBlockSeq;
      diag_download_note_block_ok(u8Block);
      tp_response_process(psProcessor, 0x76u, &u8Block, 1u);
    }
    else
    {
      diag_download_mark_xfer_failed();
      diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_GPF);
    }
    iap_clear_pending();
  }
}
