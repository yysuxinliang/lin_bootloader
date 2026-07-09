#include "tp_core.h"
#include "bl_build.h"
#include "bl_dbg_3d.h"
#include <string.h>

static void tp_pdu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  psProcessor->u8IsPDUPacket   = 0u;
  psProcessor->u8PDUFrameIndex = 0u;
  psProcessor->u16PDUDataLength = 0u;
  psProcessor->u16PDUDataIndex  = 0u;
}

static void tp_queue_tx_frame(LIN_S_TL_PROCESSOR_STRU *psProcessor, const uint8_t *pu8Frame)
{
  RB_u32Write(psProcessor->psBuffer->psTLTxFifo, pu8Frame, LIN_TL_FRAME_DATA_LENGTH, 1u);
}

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
  psProcessor->u32ErrorCount      = 0u;
  tp_pdu_reset(psProcessor);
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

  if (psProcessor == 0)
    return;

  memset(u8FrameBuffer, 0xFF, LIN_TL_FRAME_DATA_LENGTH);
  u8FrameBuffer[0] = psProcessor->u8Nad;

  if (u32Length <= LIN_TL_SF_DATA_LENGTH_MAX)
  {
    LIN_S_TL_SF_RESPONSE *psSF = (LIN_S_TL_SF_RESPONSE *)&u8FrameBuffer[0];

    psSF->uPci.sBit.ePciType     = LIN_TL_PCI_SF;
    psSF->uPci.sBit.u8Additional = (uint8_t)((u32Length + 1u) & 0x0Fu);
    psSF->u8RSid                 = u8RSid;
    memcpy(psSF->u8Data, pvData, u32Length);
    tp_queue_tx_frame(psProcessor, u8FrameBuffer);
  }
  else
  {
    uint32_t u32DataIndex = 0u;
    uint8_t  u8CfIndex    = 1u;
    LIN_S_TL_FF_RESPONSE *psFF = (LIN_S_TL_FF_RESPONSE *)&u8FrameBuffer[0];
    LIN_S_TL_CF_RESPONSE *psCF = (LIN_S_TL_CF_RESPONSE *)&u8FrameBuffer[0];

    psFF->uPci.sBit.ePciType     = LIN_TL_PCI_FF;
    psFF->uPci.sBit.u8Additional = (uint8_t)(((u32Length + 1u) >> 8) & 0x0Fu);
    psFF->u8Length               = (uint8_t)((u32Length + 1u) & 0xFFu);
    psFF->u8RSid                 = u8RSid;
    memcpy(psFF->u8Data, pvData, LIN_TL_FF_DATA_LENGTH_MAX);
    tp_queue_tx_frame(psProcessor, u8FrameBuffer);
    u32DataIndex += LIN_TL_FF_DATA_LENGTH_MAX;

    while (u32DataIndex < u32Length)
    {
      uint32_t u32Remain  = u32Length - u32DataIndex;
      uint32_t u32CopyLen = (u32Remain < LIN_TL_CF_DATA_LENGTH_MAX) ? u32Remain : LIN_TL_CF_DATA_LENGTH_MAX;

      memset(u8FrameBuffer, 0xFF, LIN_TL_FRAME_DATA_LENGTH);
      u8FrameBuffer[0] = psProcessor->u8Nad;
      psCF->uPci.sBit.ePciType     = LIN_TL_PCI_CF;
      psCF->uPci.sBit.u8Additional = (uint8_t)(u8CfIndex & 0x0Fu);
      memcpy(psCF->u8Data, (const uint8_t *)pvData + u32DataIndex, u32CopyLen);
      tp_queue_tx_frame(psProcessor, u8FrameBuffer);
      u8CfIndex++;
      u32DataIndex += LIN_TL_CF_DATA_LENGTH_MAX;
    }
  }
}

static uint8_t tp_request_sf(LIN_S_TL_PROCESSOR_STRU *psProcessor, const uint8_t *pu8Frame)
{
  const LIN_S_TL_SF_REQUEST *psSF = (const LIN_S_TL_SF_REQUEST *)pu8Frame;
  uint32_t u32DataLen;

  if (psProcessor->u8IsPDUPacket != 0u)
  {
    psProcessor->u32ErrorCount++;
#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
    BL_DBG_3D_STR("TP:SFclr sid=");
    BL_DBG_3D_U32((uint32_t)psSF->u8Sid);
    BL_DBG_3D_STR(" seq=");
    BL_DBG_3D_U32((uint32_t)psProcessor->u8PDUFrameIndex);
    BL_DBG_3D_NL();
#endif
    tp_pdu_reset(psProcessor);
  }

  if ((psSF->uPci.sBit.u8Additional == 0u) ||
      (psSF->uPci.sBit.u8Additional > (LIN_TL_SF_DATA_LENGTH_MAX + 1u)))
  {
    psProcessor->u32ErrorCount++;
    return TP_REQ_ERR_LENGTH;
  }

  u32DataLen = (uint32_t)(psSF->uPci.sBit.u8Additional - 1u);
  tp_service_id_process(psProcessor, psSF->u8Sid, (void *)psSF->u8Data, u32DataLen);
  return TP_REQ_OK;
}

static uint8_t tp_request_ff(LIN_S_TL_PROCESSOR_STRU *psProcessor, const uint8_t *pu8Frame)
{
  const LIN_S_TL_FF_REQUEST *psFF = (const LIN_S_TL_FF_REQUEST *)pu8Frame;
  uint16_t u16TotalLen;

  tp_pdu_reset(psProcessor);

  u16TotalLen = (uint16_t)(((uint16_t)psFF->uPci.sBit.u8Additional << 8) | psFF->u8Length);
  if (u16TotalLen <= (LIN_TL_SF_DATA_LENGTH_MAX + 1u))
  {
    psProcessor->u32ErrorCount++;
    return TP_REQ_ERR_LENGTH;
  }

  psProcessor->u16PDUDataLength = (uint16_t)(u16TotalLen - 1u);
  if (psProcessor->u16PDUDataLength < LIN_TL_CF_DATA_LENGTH_MAX)
  {
    psProcessor->u32ErrorCount++;
    tp_pdu_reset(psProcessor);
    return TP_REQ_ERR_LENGTH;
  }

  if ((uint32_t)(LIN_TL_FF_DATA_LENGTH_MAX + 1u) > psProcessor->psBuffer->u16PDUBufferLength)
  {
    psProcessor->u32ErrorCount++;
    tp_pdu_reset(psProcessor);
    return TP_REQ_ERR_LENGTH;
  }

  memcpy(psProcessor->psBuffer->pu8PDUDataBuffer, (const void *)&psFF->u8Sid, LIN_TL_FF_DATA_LENGTH_MAX + 1u);
  psProcessor->u16PDUDataIndex = (uint16_t)(LIN_TL_FF_DATA_LENGTH_MAX + 1u);
  psProcessor->u8PDUFrameIndex = 1u;
  psProcessor->u8IsPDUPacket   = 1u;
  return TP_REQ_PENDING;
}

static uint8_t tp_request_cf(LIN_S_TL_PROCESSOR_STRU *psProcessor, const uint8_t *pu8Frame)
{
  const LIN_S_TL_CF_REQUEST *psCF = (const LIN_S_TL_CF_REQUEST *)pu8Frame;
  uint8_t u8ExpectSeq;

  if (psProcessor->u8IsPDUPacket == 0u)
  {
    psProcessor->u32ErrorCount++;
#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
    BL_DBG_3D_STR("TP:CFdrop seq=");
    BL_DBG_3D_U32((uint32_t)psCF->uPci.sBit.u8Additional);
    BL_DBG_3D_HEX8(pu8Frame);
    BL_DBG_3D_NL();
#endif
    return TP_REQ_ERR_PCI;
  }

  u8ExpectSeq = (uint8_t)(psProcessor->u8PDUFrameIndex & 0x0Fu);
  if (psCF->uPci.sBit.u8Additional != u8ExpectSeq)
  {
    psProcessor->u32ErrorCount++;
    tp_pdu_reset(psProcessor);
    return TP_REQ_ERR_PCI;
  }
  psProcessor->u8PDUFrameIndex++;

  if ((uint32_t)psProcessor->u16PDUDataIndex + LIN_TL_CF_DATA_LENGTH_MAX >
      psProcessor->psBuffer->u16PDUBufferLength)
  {
    psProcessor->u32ErrorCount++;
    tp_pdu_reset(psProcessor);
    return TP_REQ_ERR_LENGTH;
  }

  memcpy(&psProcessor->psBuffer->pu8PDUDataBuffer[psProcessor->u16PDUDataIndex],
         (const void *)psCF->u8Data,
         LIN_TL_CF_DATA_LENGTH_MAX);
  psProcessor->u16PDUDataIndex = (uint16_t)(psProcessor->u16PDUDataIndex + LIN_TL_CF_DATA_LENGTH_MAX);

  if (psProcessor->u16PDUDataIndex <= psProcessor->u16PDUDataLength)
    return TP_REQ_PENDING;

  tp_service_id_process(psProcessor,
                        psProcessor->psBuffer->pu8PDUDataBuffer[0],
                        (void *)&psProcessor->psBuffer->pu8PDUDataBuffer[1],
                        psProcessor->u16PDUDataLength);
  tp_pdu_reset(psProcessor);
  return TP_REQ_OK;
}

uint8_t tp_request_process(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  uint8_t u8FrameBuffer[LIN_TL_FRAME_DATA_LENGTH];
  LIN_U_TL_PCI_UNION *puPci;

  if (psProcessor == 0)
    return TP_REQ_ERR_PCI;

  memcpy(u8FrameBuffer, psProcessor->psBuffer->pu8TLRxFifoBuffer, LIN_TL_FRAME_DATA_LENGTH);

  if (u8FrameBuffer[0] == LIN_TL_NAD_SLEEP)
    return TP_REQ_ERR_NAD;

  if (!tp_nad_is_valid(psProcessor, u8FrameBuffer[0]))
    return TP_REQ_ERR_NAD;

  puPci = (LIN_U_TL_PCI_UNION *)&u8FrameBuffer[1];

  switch (puPci->sBit.ePciType)
  {
    case LIN_TL_PCI_SF:
      return tp_request_sf(psProcessor, u8FrameBuffer);

    case LIN_TL_PCI_FF:
      return tp_request_ff(psProcessor, u8FrameBuffer);

    case LIN_TL_PCI_CF:
      return tp_request_cf(psProcessor, u8FrameBuffer);

    default:
      psProcessor->u32ErrorCount++;
      tp_pdu_reset(psProcessor);
      return TP_REQ_ERR_PCI;
  }
}
