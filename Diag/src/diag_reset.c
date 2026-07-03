#include "diag_reset.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_dbg_lite.h"
#include "bl_boot.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "tp_var.h"
#include "lin_fifo.h"

/* Allow host at least one 3D poll; cap wait so reset is not blocked forever. */
#define DIAG_RESET_MIN_WAIT_MS   30u
#define DIAG_RESET_MAX_WAIT_MS   200u

#if !BL_STAY_IN_BOOT
static uint8_t  s_u8ResetPending;
static uint32_t s_u32ResetStartMs;
#endif

static uint8_t diag_reset_tx_fifo_empty(void)
{
  RB_S_RING_BUFFER_STRU *psFifo;
  LIN_S_TL_PROCESSOR_STRU *psTp;

  psTp = tp_var_get_processor();
  if ((psTp == 0) || (psTp->psBuffer == 0))
    return 1u;

  psFifo = psTp->psBuffer->psTLTxFifo;
  if (psFifo == 0)
    return 1u;

  return (psFifo->u32Read == psFifo->u32Write) ? 1u : 0u;
}

void diag_ecu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((pu8Data[0] & 0x7Fu) != BL_DIAG_SUBFUNC_HARD_RESET)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_SFNS);
    return;
  }

  if ((pu8Data[0] & 0x80u) != 0u)
    return;

  diag_timer_refresh_s3();

  u8Resp = BL_DIAG_SUBFUNC_HARD_RESET;
  tp_response_process(psProcessor, 0x51u, &u8Resp, 1u);

#if BL_DEBUG_IAP_LITE
  BL_DBG_LITE_STR("RST:51q t=");
  BL_DBG_LITE_U32(BL_DBG_LITE_MS());
  BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("UDS: reset rsp queued\r\n");
#endif

#if !BL_STAY_IN_BOOT
  s_u8ResetPending  = 1u;
  s_u32ResetStartMs = bl_timer_get_ms();
#endif
}

void diag_reset_task(void)
{
  uint32_t u32Elapsed;

#if BL_STAY_IN_BOOT
  return;
#endif

  if (s_u8ResetPending == 0u)
    return;

  u32Elapsed = bl_timer_get_ms() - s_u32ResetStartMs;

  if (u32Elapsed < DIAG_RESET_MIN_WAIT_MS)
    return;

  if (u32Elapsed >= DIAG_RESET_MAX_WAIT_MS)
  {
#if BL_DEBUG_IAP_LITE
    BL_DBG_LITE_STR("RST:go timeout t=");
    BL_DBG_LITE_U32(BL_DBG_LITE_MS());
    BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
    bl_dbg_print_str("UDS: reset timeout\r\n");
#endif
    bl_boot_reset_system();
    return;
  }

  if (diag_reset_tx_fifo_empty() == 0u)
    return;

#if BL_DEBUG_IAP_LITE
  BL_DBG_LITE_STR("RST:go t=");
  BL_DBG_LITE_U32(BL_DBG_LITE_MS());
  BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("UDS: reset now\r\n");
#endif

  bl_boot_reset_system();
}
