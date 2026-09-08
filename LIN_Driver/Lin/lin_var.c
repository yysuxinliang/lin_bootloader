#include "lin_var.h"
#include "bl_board.h"
#include "bl_cfg.h"
#if BL_IS_BOOT()
#include "iap_core.h"
#endif
#include "diag_reset.h"
#include "lin_phy.h"
#include "tp_var.h"
#include "tp_core.h"
#include "lin_app_if.h"
#include "lcm32f039.h"
#include <string.h>

static uint8_t s_u8RxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];
static uint8_t s_u8TxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];

/* Diagnostic 3C RX queue: absorb CF bursts so one slow TP process cannot drop frames. */
#ifndef LIN_DIAG_RX_Q_DEPTH
#  define LIN_DIAG_RX_Q_DEPTH  4u
#endif

static uint8_t          s_au8RxQ[LIN_DIAG_RX_Q_DEPTH][LIN_MAX_DATA_LENGTH];
static volatile uint8_t s_u8RxQHead;
static volatile uint8_t s_u8RxQTail;
static volatile uint8_t s_u8RxQCount;

/* TP dispatch (tp_request_process / diag_xxx) runs ONLY from lin_var_poll()
   in the main loop — never from ISR. ISR only pushes raw frames into the
   queue (lin_var_rxq_push). This keeps the TX FIFO single-producer
   (main loop) / single-consumer (ISR reads via tp_xmit_tx_data), avoiding
   a race where an ISR-driven dispatch and a main-loop-driven dispatch
   (e.g. iap_task's 76/71, diag_write_data_by_id_task's 6E) could both
   write tp_response_process() concurrently. s_u8RxBusy is kept only as a
   defensive guard against accidental re-entry of lin_var_process_rx(). */
static volatile uint8_t s_u8RxBusy;

/* Last valid 3D UDS frame: replay when TX FIFO empty.
 * Boot: during IAP busy, or one-shot DFU 50 02 after App jump.
 * App: no replay (one-shot 78 / 51 01 before reset). */
static uint8_t s_au8Tx3dLast[LIN_MAX_DATA_LENGTH];
static volatile uint8_t s_u8Tx3dLastValid;
#if BL_IS_BOOT()
static volatile uint8_t s_u8DfuTxPending;
#endif

static void lin_var_tx3d_invalidate(void)
{
  __disable_irq();
  s_u8Tx3dLastValid = 0u;
  __enable_irq();
}

static void lin_var_tx3d_clear_all(void)
{
  __disable_irq();
  s_u8Tx3dLastValid = 0u;
#if BL_IS_BOOT()
  s_u8DfuTxPending = 0u;
#endif
  __enable_irq();
}

static void lin_var_tx3d_cache_and_clear_dfu_locked(const uint8_t *pu8Data)
{
  if (pu8Data == 0)
    return;

  __disable_irq();
  memcpy(s_au8Tx3dLast, pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8Tx3dLastValid = 1u;
#if BL_IS_BOOT()
  s_u8DfuTxPending = 0u;
#endif
  __enable_irq();
}

#if BL_IS_BOOT()
static void lin_var_tx3d_arm_dfu_replay_locked(const uint8_t *pu8Data)
{
  if (pu8Data == 0)
    return;

  __disable_irq();
  memcpy(s_au8Tx3dLast, pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8Tx3dLastValid = 1u;
  s_u8DfuTxPending  = 1u;
  __enable_irq();
}
#endif

/** 1 = replay copied into pu8Data. Boot: only when s_u8DfuTxPending (DFU 50 02 handoff). */
static uint8_t lin_var_tx3d_try_replay_locked(uint8_t *pu8Data)
{
  uint8_t u8Ok = 0u;

  if (pu8Data == 0)
    return 0u;

  __disable_irq();
  if (s_u8Tx3dLastValid != 0u)
  {
#if BL_IS_BOOT()
    if (s_u8DfuTxPending != 0u)
    {
      memcpy(pu8Data, s_au8Tx3dLast, LIN_MAX_DATA_LENGTH);
      u8Ok = 1u;
    }
#endif
  }
  __enable_irq();
  return u8Ok;
}

#if BL_IS_BOOT()
static uint8_t lin_var_tx3d_dfu_pending(void)
{
  uint8_t u8Pending;

  __disable_irq();
  u8Pending = s_u8DfuTxPending;
  __enable_irq();
  return u8Pending;
}
#endif

static LIN_S_SLAVE_CONFIG_STRU s_sLinConfig = {
  .psUart      = UART0,
  .psDmaRx     = DMA1_Channel0,
  .psDmaTx     = 0,
  .u32Baudrate = BL_LIN_BAUDRATE
};

static LIN_S_SLAVE_INTERFACE_STRU s_sLinInterface = {
  .LIN_vGpioInit  = bl_board_lin_gpio_init,
  .LIN_vUartInit  = bl_board_lin_uart_init,
  .LIN_vClkCmd    = bl_board_lin_clk_cmd,
  .LIN_vIrqCmd    = bl_board_lin_irq_cmd,
  .LIN_vDmaRxInit = bl_board_lin_dma_rx_init,
  .LIN_vDmaTxInit = 0
};

static LIN_S_FRAME_SLOT_STRU s_sLinRxFrame = {
  .uPid  = { .u8Byte = LIN_DIAGNOSTIC_REQUEST_ID },
  .uInfo = {
    .sBit.eType    = LIN_DIAGNOSTIC_REQUEST_FRAME,
    .sBit.eDir     = LIN_FRAME_DIR_RECEIVE,
    .sBit.eCheck   = LIN_CHECKSUM_CLASSIC,
    .sBit.u8Active = 1,
  },
  .u8Length = LIN_MAX_DATA_LENGTH,
  .pu8Data  = s_u8RxFrameBuffer
};

static LIN_S_FRAME_SLOT_STRU s_sLinTxFrame = {
  .uPid  = { .u8Byte = LIN_DIAGNOSTIC_RESPONSE_ID },
  .uInfo = {
    .sBit.eType    = LIN_DIAGNOSTIC_RESPONSE_FRAME,
    .sBit.eDir     = LIN_FRAME_DIR_TRANSMIT,
    .sBit.eCheck   = LIN_CHECKSUM_CLASSIC,
    .sBit.u8Active = 0,
  },
  .u8Length = LIN_MAX_DATA_LENGTH,
  .pu8Data  = s_u8TxFrameBuffer
};

static LIN_S_SLAVE_HANDLE_STRU s_sLinSlave;

/* ================================================================
 * Generic signal frame registration table
 *
 * APP calls lin_app_register_signal_frame() to add signal frames.
 * LIN_Driver dispatches to the registered callbacks in xfer_start
 * and xfer_complete based on PID.
 * ================================================================ */

#ifndef LIN_SIGNAL_FRAMES_MAX
#  define LIN_SIGNAL_FRAMES_MAX  8
#endif

typedef struct
{
  uint8_t            u8PidByte;   /* calculated PID byte */
  uint8_t            eDir;
  lin_signal_rx_fn   rxFn;
  lin_signal_tx_fn   txFn;
  LIN_S_FRAME_SLOT_STRU sSlot;
} LIN_S_SIGNAL_FRAME_STRU;

static LIN_S_SIGNAL_FRAME_STRU s_asSignalFrames[LIN_SIGNAL_FRAMES_MAX];
static uint8_t s_u8SignalFrameCount;

static void lin_var_process_rx(void);

static void lin_var_rxq_clear(void)
{
  __disable_irq();
  s_u8RxQHead  = 0u;
  s_u8RxQTail  = 0u;
  s_u8RxQCount = 0u;
  __enable_irq();
}

/** 1 = enqueued; 0 = full (drop newest) or bad arg. */
static uint8_t lin_var_rxq_push(const uint8_t *pu8Data)
{
  if (pu8Data == 0)
    return 0u;

  __disable_irq();
  if (s_u8RxQCount >= LIN_DIAG_RX_Q_DEPTH)
  {
    __enable_irq();
    return 0u;
  }
  memcpy(s_au8RxQ[s_u8RxQTail], pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8RxQTail = (uint8_t)((s_u8RxQTail + 1u) % LIN_DIAG_RX_Q_DEPTH);
  s_u8RxQCount++;
  __enable_irq();
  return 1u;
}

static uint8_t lin_var_rxq_pop(uint8_t *pu8Out)
{
  if (pu8Out == 0)
    return 0u;

  __disable_irq();
  if (s_u8RxQCount == 0u)
  {
    __enable_irq();
    return 0u;
  }
  memcpy(pu8Out, s_au8RxQ[s_u8RxQHead], LIN_MAX_DATA_LENGTH);
  s_u8RxQHead = (uint8_t)((s_u8RxQHead + 1u) % LIN_DIAG_RX_Q_DEPTH);
  s_u8RxQCount--;
  __enable_irq();
  return 1u;
}

static void lin_var_tx3d_on_xmit_ok(LIN_S_FRAME_SLOT_STRU *psFrame, const uint8_t *pu8Data)
{
  /* psFrame is the LUT slot the driver checks after xfer_start — not s_sLinTxFrame. */
  psFrame->uInfo.sBit.u8Active = 1u;
  lin_var_tx3d_cache_and_clear_dfu_locked(pu8Data);
}

static void lin_var_tx3d_on_fifo_empty(LIN_S_FRAME_SLOT_STRU *psFrame, uint8_t *pu8Data)
{
  if (lin_var_tx3d_try_replay_locked(pu8Data) != 0u)
  {
    psFrame->uInfo.sBit.u8Active = 1u;
    return;
  }

  /* No pending TP PDU: stay silent on this 3D (do not pad 0xFF). */
  psFrame->uInfo.sBit.u8Active = 0u;
}

static void lin_var_xfer_start(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;
  uint8_t u8ExemptAge = 0u;

  (void)pvArgs;
  psTp = tp_var_get_processor();

  if ((psFrame != 0) && (psFrame->uPid.u8Byte == s_sLinTxFrame.uPid.u8Byte))
  {
    /* TP dispatch happens only in lin_var_poll() (main loop). By the time
       the master polls 3D, any completed request should already have its
       response queued from a prior poll() iteration. */
#if BL_IS_BOOT()
    if ((iap_is_busy() != 0u) || (lin_var_tx3d_dfu_pending() != 0u))
      u8ExemptAge = 1u;
#endif
#if BL_IS_APP()
    if (diag_reset_is_pending() != 0u)
      u8ExemptAge = 1u;
#endif

    /* P2_ECU_max: drop pending UDS TX if first 3D is too late. */
    if ((u8ExemptAge == 0u) && (tp_var_tx_age_expired() != 0u))
    {
      tp_var_flush_tx();
      lin_var_tx3d_invalidate();
      psFrame->uInfo.sBit.u8Active = 0u;
      return;
    }

    if (tp_xmit_tx_data(psTp, psFrame->pu8Data, psFrame->u8Length) != 8u)
    {
      lin_var_tx3d_on_fifo_empty(psFrame, psFrame->pu8Data);
    }
    else
    {
      tp_var_clear_tx_age();
      lin_var_tx3d_on_xmit_ok(psFrame, psFrame->pu8Data);
    }
  }
  else
  {
    /* Signal TX frame: lookup registered handler */
    LIN_S_SIGNAL_FRAME_STRU *psSig = 0;
    for (uint8_t i = 0; i < s_u8SignalFrameCount; i++)
    {
      if (s_asSignalFrames[i].u8PidByte == psFrame->uPid.u8Byte &&
          s_asSignalFrames[i].eDir == LIN_APP_FRAME_DIR_TX)
      {
        psSig = &s_asSignalFrames[i];
        break;
      }
    }
    if (psSig != 0 && psSig->txFn != 0)
      psSig->txFn(psFrame->pu8Data, psFrame->u8Length);
  }
}

static void lin_var_xfer_complete(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs)
{
  (void)pvArgs;

  if (psFrame == 0)
    return;

  if (psFrame->uPid.u8Byte == s_sLinRxFrame.uPid.u8Byte)
  {
#if BL_IS_APP()
    /* Ignore new 3C while waiting for hard reset after 11 01. */
    if (diag_reset_is_pending() != 0u)
      return;
#endif
    /* Only enqueue here — TP dispatch happens in lin_var_poll() (main loop),
       never inline in ISR context (see s_u8RxBusy comment above). */
    (void)lin_var_rxq_push(psFrame->pu8Data);
    return;
  }

  /* Signal RX frame: lookup registered handler */
  for (uint8_t i = 0; i < s_u8SignalFrameCount; i++)
  {
    if (s_asSignalFrames[i].u8PidByte == psFrame->uPid.u8Byte &&
        s_asSignalFrames[i].eDir == LIN_APP_FRAME_DIR_RX &&
        s_asSignalFrames[i].rxFn != 0)
    {
      s_asSignalFrames[i].rxFn(psFrame->pu8Data, psFrame->u8Length);
      return;
    }
  }
}

/* Called only from lin_var_poll() (main loop context). Pops one frame from
   the ISR-filled RX queue and runs the full TP/diag dispatch chain
   (tp_request_process -> tp_service_id_process -> diag_xxx). Never called
   from ISR: keeps all diag state + the TX FIFO producer side single-
   threaded, so no critical sections are needed around them. */
static void lin_var_process_rx(void)
{
  uint8_t u8Frame[LIN_MAX_DATA_LENGTH + 1];
  LIN_S_TL_PROCESSOR_STRU *psTp;

  /* Defensive: this should never be re-entered since it only runs from the
     main loop, but keep the guard cheap in case that assumption changes. */
  if (s_u8RxBusy != 0u)
    return;

  s_u8RxBusy = 1u;

  if (lin_var_rxq_pop(u8Frame) == 0u)
  {
    s_u8RxBusy = 0u;
    return;
  }

  psTp = tp_var_get_processor();
  tp_recv_rx_data(psTp, u8Frame, LIN_MAX_DATA_LENGTH);
  (void)tp_request_process(psTp);

  s_u8RxBusy = 0u;
}

void lin_var_poll(void)
{
  uint8_t u8I;

  /* Drain up to queue depth per poll (one TP frame per process_rx).
     This is the ONLY place TP dispatch runs — see lin_var_process_rx(). */
  for (u8I = 0u; u8I < LIN_DIAG_RX_Q_DEPTH; u8I++)
    lin_var_process_rx();
  tp_ncr_task(tp_var_get_processor());
}

uint8_t lin_var_tx_bus_idle(void)
{
  if (tp_var_tx_fifo_empty() == 0u)
    return 0u;
  if (s_sLinSlave.u8TxInFlight != 0u)
    return 0u;
  return 1u;
}

void lin_var_on_s3_timeout(void)
{
  lin_var_rxq_clear();
  lin_var_tx3d_clear_all();

  (void)LIN_u8SlaveStop(&s_sLinSlave);
  (void)LIN_u8SlaveStart(&s_sLinSlave, lin_var_xfer_start, lin_var_xfer_complete);
}

void lin_var_recover(void)
{
  lin_var_on_s3_timeout();
}

void lin_var_init(void)
{
  lin_var_rxq_clear();
  lin_var_tx3d_clear_all();

  tp_var_init();

  s_sLinRxFrame.uPid = LIN_uFramePidCalc(LIN_DIAGNOSTIC_REQUEST_ID);
  s_sLinTxFrame.uPid = LIN_uFramePidCalc(LIN_DIAGNOSTIC_RESPONSE_ID);
  LIN_u8FrameSlotRegister(&s_sLinRxFrame);
  LIN_u8FrameSlotRegister(&s_sLinTxFrame);

  LIN_vSlaveInit(&s_sLinSlave, &s_sLinConfig, &s_sLinInterface);
  bl_board_lin_nvic_init();
}

void lin_var_start(void)
{
  (void)LIN_u8SlaveStart(&s_sLinSlave, lin_var_xfer_start, lin_var_xfer_complete);
}

void lin_var_prime_tx3d_from_tp(void)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;
  uint8_t au8Frame[LIN_MAX_DATA_LENGTH];

  psTp = tp_var_get_processor();
  if (psTp == 0)
    return;

  /* Peek (do not consume): keep FIFO payload for the first 3D. */
  if (tp_var_tx_peek(au8Frame, LIN_MAX_DATA_LENGTH) != LIN_MAX_DATA_LENGTH)
    return;

#if BL_IS_BOOT()
  lin_var_tx3d_arm_dfu_replay_locked(au8Frame);
#endif
}

LIN_S_SLAVE_HANDLE_STRU *lin_var_get_slave_handle(void)
{
  return &s_sLinSlave;
}

/* ================================================================
 * Generic signal frame registration (called by APP layer)
 * ================================================================ */

void lin_app_register_signal_frame(uint8_t u8Pid, uint8_t eDir,
    uint8_t *pu8Buf, uint8_t u8Len,
    lin_signal_rx_fn rxFn, lin_signal_tx_fn txFn)
{
  LIN_S_SIGNAL_FRAME_STRU *psSig;

  if ((s_u8SignalFrameCount >= LIN_SIGNAL_FRAMES_MAX) ||
      (pu8Buf == 0) || (u8Len == 0) || (u8Len > LIN_MAX_DATA_LENGTH))
    return;

  psSig = &s_asSignalFrames[s_u8SignalFrameCount];

  psSig->u8PidByte = LIN_uFramePidCalc(u8Pid).u8Byte;
  psSig->eDir      = eDir;
  psSig->rxFn      = rxFn;
  psSig->txFn      = txFn;

  psSig->sSlot.uPid                  = LIN_uFramePidCalc(u8Pid);
  psSig->sSlot.uInfo.sBit.eType      = LIN_UNCONDITIONAL_FRAME;
  psSig->sSlot.uInfo.sBit.eDir       = (LIN_E_FRAME_DIR_ENUM)eDir;
  psSig->sSlot.uInfo.sBit.eCheck     = LIN_CHECKSUM_ENHANCE;
  psSig->sSlot.uInfo.sBit.u8Active   = 1;
  psSig->sSlot.u8Length              = u8Len;
  psSig->sSlot.pu8Data               = pu8Buf;

  LIN_u8FrameSlotRegister(&psSig->sSlot);

  s_u8SignalFrameCount++;
}

/* lin_app_signal_init() — defined in APP layer (lin_app_impl.c) */
