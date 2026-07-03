#include "iap_core.h"
#include "bl_flash.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_dbg_lite.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "diag_gen.h"
#include "diag_download.h"
#include "lin_var.h"
#include "tp_var.h"

static IAP_E_PENDING_ENUM s_eIapPending;
static uint8_t            s_u8XferBlockSeq;
static uint32_t           s_u32ProgBlockAddr;
static uint32_t           s_u32ProgBlockLen;
static uint32_t           s_u32Erase78WaitMs;

#define IAP_ERASE_78_TX_TIMEOUT_MS  2000u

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

static void iap_clear_pending(void)
{
  s_eIapPending = IAP_PENDING_NONE;
  bl_flash_reset_idle();
}

uint8_t iap_erase_app_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  if (iap_is_busy())
    return 1u;

#if BL_DEBUG_IAP_LITE
  lin_var_lite_reset_erase_stats();
#endif

  diag_send_pending(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL);

#if BL_DEBUG_IAP_LITE
  s_u32Erase78WaitMs = BL_DBG_LITE_MS();
  BL_DBG_LITE_STR("ER:78q t=");
  BL_DBG_LITE_U32(s_u32Erase78WaitMs);
  BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
  s_u32Erase78WaitMs = bl_timer_get_ms();
  bl_dbg_print_str("IAP: 78 queued t=");
  bl_dbg_print_u32(s_u32Erase78WaitMs);
  bl_dbg_print_str("\r\n");
#else
  s_u32Erase78WaitMs = bl_timer_get_ms();
#endif

  s_eIapPending = IAP_ERASE_WAIT_78;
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
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:78to t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#endif
    }
#if BL_DEBUG_IAP_LITE
    else
    {
      BL_DBG_LITE_STR("ER:78tx t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR(" dt=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS() - s_u32Erase78WaitMs);
      BL_DBG_LITE_STR("\r\n");
    }
#endif

    u8Err = bl_flash_erase_app_start();
    if (u8Err != 0u)
    {
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:fail err=");
      BL_DBG_LITE_U32((uint32_t)u8Err);
      BL_DBG_LITE_STR(" t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("IAP: erase start fail err=");
      bl_dbg_print_u32((uint32_t)u8Err);
      bl_dbg_print_str(" t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str("\r\n");
#endif
      psProcessor = tp_var_get_processor();
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_GPF);
      iap_clear_pending();
      return;
    }

    s_eIapPending = IAP_PENDING_ERASE;

#if BL_DEBUG_IAP_LITE
    BL_DBG_LITE_STR("ER:begin t=");
    BL_DBG_LITE_U32(BL_DBG_LITE_MS());
    BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
    bl_dbg_print_str("IAP: async erase t=");
    bl_dbg_print_u32(bl_timer_get_ms());
    bl_dbg_print_str("\r\n");
#endif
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
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:71q t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("IAP: erase done 71 queued t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str("\r\n");
#endif
      u8Resp[0] = 0x01u;
      u8Resp[1] = 0xFFu;
      u8Resp[2] = 0x00u;
      u8Resp[3] = BL_DIAG_ROUTINE_ACK;
      tp_response_process(psProcessor, 0x71u, u8Resp, 4u);

#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:sum dt=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS() - s_u32Erase78WaitMs);
      BL_DBG_LITE_STR(" emp=");
      BL_DBG_LITE_U32(lin_var_lite_tx3d_empty_count());
      BL_DBG_LITE_STR("\r\n");
      BL_DBG_LITE_STR("ER:end ok=1 t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#endif
    }
    else
    {
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:end ok=0 err=");
      BL_DBG_LITE_U32((uint32_t)bl_flash_get_last_error());
      BL_DBG_LITE_STR(" t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("IAP: erase fail 71 NACK t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str(" flash_err=");
      bl_dbg_print_u32((uint32_t)bl_flash_get_last_error());
      bl_dbg_print_str("\r\n");
#endif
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
#if BL_DEBUG_UDS_TRACE
      bl_dbg_print_str("DL: blk=");
      bl_dbg_print_u32((uint32_t)s_u8XferBlockSeq);
      bl_dbg_print_str(" addr=0x");
      bl_dbg_print_hex32(s_u32ProgBlockAddr);
      bl_dbg_print_str("\r\n");
#endif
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
