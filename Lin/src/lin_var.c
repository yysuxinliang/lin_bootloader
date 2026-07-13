#include "lin_var.h"
#include "bl_board.h"
#include "bl_protocol.h"
#include "bl_role.h"
#include "tp_var.h"
#include "tp_core.h"
#include "lcm32f039_dma.h"
#include "lcm32f039_uart.h"
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
#include "iap_core.h"
#endif
#include <string.h>

static uint8_t s_u8RxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];
static uint8_t s_u8TxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];

static volatile uint8_t s_u8RxPending;
static uint8_t s_u8RxPendingFrame[LIN_MAX_DATA_LENGTH + 1];

/* Last valid 3D UDS frame: replay when TX FIFO empty during IAP (Boot only). */
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
static uint8_t s_au8Tx3dLast[LIN_MAX_DATA_LENGTH];
static uint8_t s_u8Tx3dLastValid;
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

static void lin_var_process_rx(void);
static void lin_var_xfer_start(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs);
static void lin_var_xfer_complete(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs);

static void lin_var_abort_dma_rx(void)
{
  UART_TypeDef          *psUart;
  DMA_Channel_TypeDef   *psDma;

  psUart = s_sLinConfig.psUart;
  psDma  = s_sLinConfig.psDmaRx;
  if (psDma == 0)
    return;

  if (psUart != 0)
    psUart->DMACR &= ~UART_DMAReq_Rx;

  DMA_Cmd(psDma, DISABLE);
  DMA_ClearITPendingBit(DMA1_IT_TC0);
}

static void lin_var_lin_recover(void)
{
  lin_var_abort_dma_rx();

  if (s_sLinSlave.eState != LIN_SLAVE_STOP)
    (void)LIN_u8SlaveStop(&s_sLinSlave);

  s_sLinSlave.eState         = LIN_SLAVE_STOP;
  s_sLinSlave.psCurrentFrame = 0;
  s_sLinSlave.u8Count        = 0u;
  s_sLinSlave.eError         = LIN_ERROR_NONE;

  if (s_sLinInterface.LIN_vDmaRxInit != 0)
    s_sLinInterface.LIN_vDmaRxInit();

  (void)LIN_u8SlaveStart(&s_sLinSlave, lin_var_xfer_start, lin_var_xfer_complete);
}

static void lin_var_tx3d_cache(const uint8_t *pu8Data)
{
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
  if (pu8Data == 0)
    return;

  memcpy(s_au8Tx3dLast, pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8Tx3dLastValid = 1u;
#else
  (void)pu8Data;
#endif
}

static uint8_t lin_var_tx3d_try_replay(uint8_t *pu8Data)
{
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
  if ((pu8Data == 0) || (s_u8Tx3dLastValid == 0u) || (iap_is_busy() == 0u))
    return 0u;

  memcpy(pu8Data, s_au8Tx3dLast, LIN_MAX_DATA_LENGTH);
  return 1u;
#else
  (void)pu8Data;
  return 0u;
#endif
}

static void lin_var_tx3d_on_xmit_ok(const uint8_t *pu8Data)
{
  lin_var_tx3d_cache(pu8Data);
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
}

static void lin_var_xfer_complete(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs)
{
  (void)pvArgs;

  if ((psFrame == 0) || (psFrame->uPid.u8Byte != s_sLinRxFrame.uPid.u8Byte))
    return;

  memcpy(s_u8RxPendingFrame, psFrame->pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8RxPending = 1u;

  lin_var_process_rx();
}

static void lin_var_process_rx(void)
{
  uint8_t u8Frame[LIN_MAX_DATA_LENGTH + 1];
  LIN_S_TL_PROCESSOR_STRU *psTp;

  if (s_u8RxPending == 0u)
    return;

  __disable_irq();
  if (s_u8RxPending == 0u)
  {
    __enable_irq();
    return;
  }
  memcpy(u8Frame, s_u8RxPendingFrame, LIN_MAX_DATA_LENGTH);
  s_u8RxPending = 0u;
  __enable_irq();

  psTp = tp_var_get_processor();
  tp_recv_rx_data(psTp, u8Frame, LIN_MAX_DATA_LENGTH);
  (void)tp_request_process(psTp);
}

void lin_var_poll(void)
{
  lin_var_process_rx();
}

void lin_var_on_s3_timeout(void)
{
  s_u8RxPending = 0u;
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
  s_u8Tx3dLastValid = 0u;
#endif

  lin_var_lin_recover();
}

void lin_var_recover(void)
{
  lin_var_lin_recover();
}

void lin_var_init(void)
{
  s_u8RxPending = 0u;
#if (BL_BUILD_ROLE == BL_ROLE_BOOT)
  s_u8Tx3dLastValid = 0u;
#endif

  tp_var_init();

  s_sLinRxFrame.uPid = LIN_uFramePidCalc(LIN_DIAGNOSTIC_REQUEST_ID);
  s_sLinTxFrame.uPid = LIN_uFramePidCalc(LIN_DIAGNOSTIC_RESPONSE_ID);
  LIN_u8FrameSlotRegister(&s_sLinRxFrame);
  LIN_u8FrameSlotRegister(&s_sLinTxFrame);

  LIN_vSlaveInit(&s_sLinSlave, &s_sLinConfig, &s_sLinInterface);
  bl_board_lin_nvic_init();
  LIN_u8SlaveStart(&s_sLinSlave, lin_var_xfer_start, lin_var_xfer_complete);
}

LIN_S_SLAVE_HANDLE_STRU *lin_var_get_slave_handle(void)
{
  return &s_sLinSlave;
}
