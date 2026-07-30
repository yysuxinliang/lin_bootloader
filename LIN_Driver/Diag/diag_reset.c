/**
 * @file diag_reset.c
 * @brief UDS 0x11 ECUReset + App DFU delayed reset (11 01 / 10 02 handoff)
 */

#include "diag_reset.h"
#include "diag_runtime.h"
#include "diag_cfg.h"
#include "bl_cfg.h"
#include "ecu_memory.h"
#include "bl_boot.h"
#include "bl_timer.h"
#include "tp_var.h"
#include "lin_fifo.h"
#include "lin_app_if.h"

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
  uint8_t u8SubFunc;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0];

  if ((u8SubFunc & 0x7Fu) != BL_DIAG_SUBFUNC_HARD_RESET)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_SFNS);
    return;
  }

#if BL_IS_APP()
  if ((diag_var_is_default_session() == 0u) && (diag_var_is_extended_session() == 0u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_SNSIAS);
    return;
  }
#endif

  diag_timer_refresh_s3();

#if BL_IS_APP()
  /*
   * Enter Boot via DFU magic: reply 7F 11 78 here;
   * Boot queues final 51 01 in bl_boot_on_stay().
   */
  if ((u8SubFunc & 0x80u) == 0u)
    diag_send_pending(psProcessor, BL_DIAG_SID_ECU_RESET);

  lin_app_on_11_01_hard_reset();
#else
  if ((u8SubFunc & 0x80u) == 0u)
  {
    uint8_t u8Resp = BL_DIAG_SUBFUNC_HARD_RESET;
    tp_response_process(psProcessor, 0x51u, &u8Resp, 1u);
  }

  lin_app_on_11_01_hard_reset();

#if !BL_STAY_IN_BOOT
  s_u8ResetPending  = 1u;
  s_u32ResetStartMs = bl_timer_get_ms();
#endif
#endif
}

static void diag_dfu_arm_reset(void)
{
#if BL_IS_APP()
  *(volatile uint32_t *)BL_DFU_MODE_REG_ADDR = BL_DFU_MODE_MAGIC;
#endif

#if !BL_STAY_IN_BOOT
  s_u8ResetPending  = 1u;
  s_u32ResetStartMs = bl_timer_get_ms();
#endif
}

void diag_reset_schedule(void)
{
  diag_dfu_arm_reset();
}

void diag_dfu_schedule_programming(void)
{
  /* Same magic as 11 01; Boot on_stay always finishes as Programming + 50 02. */
  diag_dfu_arm_reset();
}

uint8_t diag_reset_is_pending(void)
{
#if BL_STAY_IN_BOOT
  return 0u;
#else
  return s_u8ResetPending;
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
    bl_boot_reset_system();
    return;
  }

  if (diag_reset_tx_fifo_empty() == 0u)
    return;

  bl_boot_reset_system();
}
