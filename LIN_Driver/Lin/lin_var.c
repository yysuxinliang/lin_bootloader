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
#include <string.h>

static uint8_t s_u8RxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];
static uint8_t s_u8TxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];

static volatile uint8_t s_u8RxPending;
static uint8_t s_u8RxPendingFrame[LIN_MAX_DATA_LENGTH + 1];

/* Non‑reentrant guard: ISR must not enter TP while foreground is inside.
   Set before tp_request_process(), cleared after. ISR checks this and
   defers processing to the next foreground poll when set. */
static volatile uint8_t s_u8RxBusy;

/* Last valid 3D UDS frame: replay when TX FIFO empty.
 * Boot: during IAP busy, or one-shot DFU 50 02 after App jump.
 * App: while ECUReset pending (keep 7F xx 78). */
static uint8_t s_au8Tx3dLast[LIN_MAX_DATA_LENGTH];
static uint8_t s_u8Tx3dLastValid;
#if BL_IS_BOOT()
static uint8_t s_u8DfuTxPending;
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
    .sBit.u8Active = 1,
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

static void lin_var_tx3d_cache(const uint8_t *pu8Data)
{
  if (pu8Data == 0)
    return;

  memcpy(s_au8Tx3dLast, pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8Tx3dLastValid = 1u;
}

static uint8_t lin_var_tx3d_try_replay(uint8_t *pu8Data)
{
  uint8_t u8NeedReplay = 0u;

  if ((pu8Data == 0) || (s_u8Tx3dLastValid == 0u))
    return 0u;

#if BL_IS_BOOT()
  if ((iap_is_busy() != 0u) || (s_u8DfuTxPending != 0u))
    u8NeedReplay = 1u;
#endif
#if BL_IS_APP()
  /* After 7F xx 78, keep repeating pending until hard reset — avoid all-FF. */
  if (diag_reset_is_pending() != 0u)
    u8NeedReplay = 1u;
#endif

  if (u8NeedReplay == 0u)
    return 0u;

  memcpy(pu8Data, s_au8Tx3dLast, LIN_MAX_DATA_LENGTH);
  return 1u;
}

static void lin_var_tx3d_on_xmit_ok(const uint8_t *pu8Data)
{
  lin_var_tx3d_cache(pu8Data);
#if BL_IS_BOOT()
  /* First real 3D after DFU handoff consumed — stop forced replay. */
  s_u8DfuTxPending = 0u;
#endif
}

static void lin_var_tx3d_on_fifo_empty(uint8_t *pu8Data)
{
  if (lin_var_tx3d_try_replay(pu8Data) != 0u)
    return;

  memset(pu8Data, 0xFF, LIN_MAX_DATA_LENGTH);
}

static void lin_var_xfer_start(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;

  (void)pvArgs;
  psTp = tp_var_get_processor();

  if ((psFrame != 0) && (psFrame->uPid.u8Byte == s_sLinTxFrame.uPid.u8Byte))
  {
    lin_var_process_rx();

    if (tp_xmit_tx_data(psTp, psFrame->pu8Data, psFrame->u8Length) != 8u)
    {
      lin_var_process_rx();
      if (tp_xmit_tx_data(psTp, psFrame->pu8Data, psFrame->u8Length) != 8u)
        lin_var_tx3d_on_fifo_empty(psFrame->pu8Data);
      else
        lin_var_tx3d_on_xmit_ok(psFrame->pu8Data);
    }
    else
      lin_var_tx3d_on_xmit_ok(psFrame->pu8Data);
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
    memcpy(s_u8RxPendingFrame, psFrame->pu8Data, LIN_MAX_DATA_LENGTH);
    s_u8RxPending = 1u;

    lin_var_process_rx();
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

static void lin_var_process_rx(void)
{
  uint8_t u8Frame[LIN_MAX_DATA_LENGTH + 1];
  LIN_S_TL_PROCESSOR_STRU *psTp;

  if (s_u8RxPending == 0u)
    return;

  /* Non‑reentrant guard: if ISR preempted a foreground TP processing,
     leave the data pending — foreground poll will pick it up. */
  if (s_u8RxBusy != 0u)
    return;

  s_u8RxBusy = 1u;

  __disable_irq();
  if (s_u8RxPending == 0u)
  {
    __enable_irq();
    s_u8RxBusy = 0u;
    return;
  }
  memcpy(u8Frame, s_u8RxPendingFrame, LIN_MAX_DATA_LENGTH);
  s_u8RxPending = 0u;
  __enable_irq();

  psTp = tp_var_get_processor();
  tp_recv_rx_data(psTp, u8Frame, LIN_MAX_DATA_LENGTH);
  (void)tp_request_process(psTp);

  s_u8RxBusy = 0u;
}

void lin_var_poll(void)
{
  lin_var_process_rx();
}

void lin_var_on_s3_timeout(void)
{
  s_u8RxPending = 0u;
  s_u8Tx3dLastValid = 0u;
#if BL_IS_BOOT()
  s_u8DfuTxPending = 0u;
#endif

  (void)LIN_u8SlaveStop(&s_sLinSlave);
  (void)LIN_u8SlaveStart(&s_sLinSlave, lin_var_xfer_start, lin_var_xfer_complete);
}

void lin_var_recover(void)
{
  lin_var_on_s3_timeout();
}

void lin_var_init(void)
{
  s_u8Tx3dLastValid = 0u;
#if BL_IS_BOOT()
  s_u8DfuTxPending = 0u;
#endif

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
  if (RB_u32Read(psTp->psBuffer->psTLTxFifo, au8Frame, LIN_MAX_DATA_LENGTH, 1u) != LIN_MAX_DATA_LENGTH)
    return;

  lin_var_tx3d_cache(au8Frame);
#if BL_IS_BOOT()
  s_u8DfuTxPending = 1u;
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
