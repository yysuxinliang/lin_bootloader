#include "tp_core.h"
#include <string.h>

uint8_t tp_nad_is_valid(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad)
{
  if (psProcessor == 0)
    return 0u;

  if (u8Nad == psProcessor->u8Nad)
    return 1u;
  if (u8Nad == LIN_TL_NAD_BROADCAST)
    return 1u;
  if (u8Nad == LIN_TL_NAD_FUNCTIONAL)
    return 1u;
  return 0u;
}

void tp_init(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad, LIN_S_TL_BUFFER_STRU *psBuffer)
{
  psProcessor->psBuffer         = psBuffer;
  psProcessor->u8Nad            = u8Nad;
  psProcessor->u16RxFrameNum    = 0u;
  psProcessor->u8IsPDUPacket    = 0u;
  psProcessor->u8PDUFrameIndex  = 0u;
  psProcessor->u16PDUDataLength = 0u;
  psProcessor->u16PDUDataIndex  = 0u;
  psProcessor->u32ErrorCount    = 0u;
  RB_u8RingBufferInit(psProcessor->psBuffer->psTLTxFifo, psProcessor->psBuffer->pu8TLTxFifoBuffer, psProcessor->psBuffer->u16TLFifoLength);
}

void tp_recv_rx_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, const void *pvData, uint32_t u32Size)
{
  if ((psProcessor == 0) || (pvData == 0))
    return;
  memcpy(psProcessor->psBuffer->pu8TLRxFifoBuffer, pvData, u32Size);
}

uint32_t tp_xmit_tx_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, void *pvData, uint32_t u32Size)
{
  return RB_u32Read(psProcessor->psBuffer->psTLTxFifo, pvData, u32Size, 0u);
}

void tp_response_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8RSid, void *pvData, uint32_t u32Length)
{
  uint8_t u8FrameBuffer[LIN_TL_FRAME_DATA_LENGTH];
  uint8_t u8Pci;

  if (psProcessor == 0)
    return;

  memset(u8FrameBuffer, 0xFF, LIN_TL_FRAME_DATA_LENGTH);
  u8FrameBuffer[0] = psProcessor->u8Nad;

  if (u32Length <= LIN_TL_SF_DATA_LENGTH_MAX)
  {
    u8Pci = (uint8_t)((TP_PCI_SF << 4) | ((u32Length + 1u) & 0x0Fu));
    u8FrameBuffer[1] = u8Pci;
    u8FrameBuffer[2] = u8RSid;
    memcpy(&u8FrameBuffer[3], pvData, u32Length);
    RB_u32Write(psProcessor->psBuffer->psTLTxFifo, u8FrameBuffer, LIN_TL_FRAME_DATA_LENGTH, 1u);
  }
}

uint8_t tp_request_process(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  uint8_t u8FrameBuffer[LIN_TL_FRAME_DATA_LENGTH];
  uint8_t u8Pci;
  uint8_t u8PciType;
  uint8_t u8PciLen;
  uint8_t u8Sid;
  uint32_t u32DataLen;

  if (psProcessor == 0)
    return TP_REQ_ERR_PCI;

  memcpy(u8FrameBuffer, psProcessor->psBuffer->pu8TLRxFifoBuffer, LIN_TL_FRAME_DATA_LENGTH);

  if (u8FrameBuffer[0] == LIN_TL_NAD_SLEEP)
    return TP_REQ_ERR_NAD;

  if (!tp_nad_is_valid(psProcessor, u8FrameBuffer[0]))
    return TP_REQ_ERR_NAD;

  u8Pci     = u8FrameBuffer[1];
  u8PciType = (uint8_t)((u8Pci >> 4) & 0x0Fu);
  u8PciLen  = (uint8_t)(u8Pci & 0x0Fu);

  if (u8PciType != 0u)
  {
    psProcessor->u32ErrorCount++;
    return TP_REQ_ERR_PCI;
  }

  if ((u8PciLen == 0u) || (u8PciLen > (LIN_TL_SF_DATA_LENGTH_MAX + 1u)))
  {
    psProcessor->u32ErrorCount++;
    return TP_REQ_ERR_LENGTH;
  }

  u8Sid      = u8FrameBuffer[2];
  u32DataLen = (uint32_t)(u8PciLen - 1u);
  tp_service_id_process(psProcessor, u8Sid, &u8FrameBuffer[3], u32DataLen);
  return TP_REQ_OK;
}
