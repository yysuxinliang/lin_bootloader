#include "tp_var.h"
#include "bl_protocol.h"
#include "bl_build.h"

static uint8_t s_u8TpRxBuffer[LIN_TL_FRAME_DATA_LENGTH];
static uint8_t s_u8TpTxFifoPool[512];
static uint8_t s_u8TpPduBuffer[550];

static RB_S_RING_BUFFER_STRU s_sTpTxFifo;

static LIN_S_TL_BUFFER_STRU s_sTpBuffer = {
  .u16TLFifoLength    = sizeof(s_u8TpTxFifoPool),
  .psTLRxFifo         = 0,
  .psTLTxFifo         = &s_sTpTxFifo,
  .pu8TLRxFifoBuffer  = s_u8TpRxBuffer,
  .pu8TLTxFifoBuffer  = s_u8TpTxFifoPool,
  .u16PDUBufferLength = sizeof(s_u8TpPduBuffer),
  .pu8PDUDataBuffer   = s_u8TpPduBuffer
};

static LIN_S_TL_PROCESSOR_STRU s_sTpProcessor;

void tp_var_init(void)
{
  tp_init(&s_sTpProcessor, BL_NAD, &s_sTpBuffer);
}

LIN_S_TL_PROCESSOR_STRU *tp_var_get_processor(void)
{
  return &s_sTpProcessor;
}

uint8_t tp_var_tx_fifo_empty(void)
{
  return (s_sTpTxFifo.u32Read == s_sTpTxFifo.u32Write) ? 1u : 0u;
}

#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
uint8_t tp_var_debug_pdu_active(void)
{
  return s_sTpProcessor.u8IsPDUPacket;
}

uint8_t tp_var_debug_pdu_seq(void)
{
  return s_sTpProcessor.u8PDUFrameIndex;
}
#endif
