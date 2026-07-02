#include "lin_var.h"
#include "bl_board.h"
#include "bl_build.h"
#include "bl_protocol.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "lin_phy.h"
#include "tp_var.h"
#include "tp_core.h"
#include <string.h>

extern volatile uint32_t g_u32LinRxCrcFail;

static uint8_t s_u8RxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];
static uint8_t s_u8TxFrameBuffer[LIN_MAX_DATA_LENGTH + 1];

static volatile uint8_t s_u8RxPending;
static uint8_t s_u8RxPendingFrame[LIN_MAX_DATA_LENGTH + 1];

static volatile uint32_t s_u32IsrRxCount;
static volatile uint32_t s_u32IsrTxCount;
static volatile uint32_t s_u32IsrTxEmptyCount;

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

static void lin_var_dbg_log_tx3d(const uint8_t *pu8Data, uint8_t u8Empty)
{
#if BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
  if (u8Empty != 0u)
  {
    bl_dbg_print_str("TX3D: empty t=");
    bl_dbg_print_u32(bl_timer_get_ms());
    bl_dbg_print_str("\r\n");
  }
  else if (pu8Data != 0)
  {
    bl_dbg_print_str("TX3D: t=");
    bl_dbg_print_u32(bl_timer_get_ms());
    bl_dbg_print_str(" ");
    bl_dbg_print_hex(pu8Data, LIN_MAX_DATA_LENGTH);
    bl_dbg_print_str("\r\n");
  }
#else
  (void)pu8Data;
  (void)u8Empty;
#endif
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
      {
        memset(psFrame->pu8Data, 0xFF, LIN_MAX_DATA_LENGTH);
        s_u32IsrTxEmptyCount++;
        lin_var_dbg_log_tx3d(0, 1u);
      }
      else
      {
        s_u32IsrTxCount++;
        lin_var_dbg_log_tx3d(psFrame->pu8Data, 0u);
      }
    }
    else
    {
      s_u32IsrTxCount++;
      lin_var_dbg_log_tx3d(psFrame->pu8Data, 0u);
    }
  }
}

static void lin_var_xfer_complete(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs)
{
  (void)pvArgs;

  if ((psFrame == 0) || (psFrame->uPid.u8Byte != s_sLinRxFrame.uPid.u8Byte))
    return;

  s_u32IsrRxCount++;
  memcpy(s_u8RxPendingFrame, psFrame->pu8Data, LIN_MAX_DATA_LENGTH);
  s_u8RxPending = 1u;

  lin_var_process_rx();
}

static void lin_var_process_rx(void)
{
  uint8_t u8Frame[LIN_MAX_DATA_LENGTH + 1];
  LIN_S_TL_PROCESSOR_STRU *psTp;
  uint8_t u8Result;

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
  u8Result = tp_request_process(psTp);

#if BL_DEBUG_UDS_TRACE
  bl_dbg_print_str("RX3C: ");
  bl_dbg_print_hex(u8Frame, LIN_MAX_DATA_LENGTH);
  bl_dbg_print_str("\r\n");

  if (u8Result == TP_REQ_ERR_NAD)
  {
    bl_dbg_print_str("TP ERR: NAD ");
    bl_dbg_print_hex(u8Frame, LIN_MAX_DATA_LENGTH);
    bl_dbg_print_str("\r\n");
  }
  else if (u8Result == TP_REQ_ERR_PCI)
  {
    bl_dbg_print_str("TP ERR: PCI ");
    bl_dbg_print_hex(u8Frame, LIN_MAX_DATA_LENGTH);
    bl_dbg_print_str("\r\n");
  }
  else if (u8Result == TP_REQ_ERR_LENGTH)
  {
    bl_dbg_print_str("TP ERR: LEN ");
    bl_dbg_print_hex(u8Frame, LIN_MAX_DATA_LENGTH);
    bl_dbg_print_str("\r\n");
  }
  else if (u8Result == TP_REQ_OK)
  {
    bl_dbg_print_str("UDS rsp queued\r\n");
  }
  else if (u8Result == TP_REQ_PENDING)
  {
    bl_dbg_print_str("TP MF pending\r\n");
  }
#else
  (void)u8Result;
#endif
}

void lin_var_poll(void)
{
#if BL_DEBUG_UDS_TRACE
  static uint32_t s_u32LastTxEmpty;
#endif
  static uint32_t s_u32LastCrcFail;

  if (g_u32LinRxCrcFail != s_u32LastCrcFail)
  {
    s_u32LastCrcFail = g_u32LinRxCrcFail;
    bl_dbg_print_str("LIN CRC fail\r\n");
  }

  lin_var_process_rx();

#if BL_DEBUG_UDS_TRACE
  if (s_u32IsrTxEmptyCount != s_u32LastTxEmpty)
  {
    s_u32LastTxEmpty = s_u32IsrTxEmptyCount;
    bl_dbg_print_str("WARN TX3D empty (rsp not ready?)\r\n");
  }
#endif
}

void lin_var_init(void)
{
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
