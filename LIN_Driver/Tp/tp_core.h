#ifndef TP_CORE_H
#define TP_CORE_H

#include <stdint.h>
#include "lin_fifo.h"

#define LIN_TL_NAD_SLEEP      0x00u
#define LIN_TL_NAD_FUNCTIONAL 0x7Eu
#define LIN_TL_NAD_BROADCAST  0x7Fu

#define LIN_TL_SF_DATA_LENGTH_MAX 5u
#define LIN_TL_FF_DATA_LENGTH_MAX 4u
#define LIN_TL_CF_DATA_LENGTH_MAX 6u
#define LIN_TL_FRAME_DATA_LENGTH  8u

#define LIN_TL_GET_RSID(sid) ((uint8_t)((sid) | 0x40u))

#define TP_REQ_OK           0u
#define TP_REQ_ERR_NAD      1u
#define TP_REQ_ERR_PCI      2u
#define TP_REQ_ERR_LENGTH   3u
#define TP_REQ_PENDING      4u

/* LIN N_Cr: max wait for next CF after FF/CF. Timeout → drop PDU, no response. */
#define TP_N_CR_TIMEOUT_MS  250u

typedef enum LIN_E_TL_PCI_TYPE_ENUM_
{
  LIN_TL_PCI_SF = 0,
  LIN_TL_PCI_FF = 1,
  LIN_TL_PCI_CF = 2
} LIN_E_TL_PCI_TYPE_ENUM;

typedef union LIN_U_TL_PCI_UNION_
{
  uint8_t u8Byte;
  struct
  {
    uint8_t                u8Additional : 4;
    LIN_E_TL_PCI_TYPE_ENUM ePciType     : 4;
  } sBit;
} LIN_U_TL_PCI_UNION;

typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Sid;
  uint8_t            u8Data[5];
} LIN_S_TL_SF_REQUEST;

typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Length;
  uint8_t            u8Sid;
  uint8_t            u8Data[4];
} LIN_S_TL_FF_REQUEST;

typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Data[6];
} LIN_S_TL_CF_REQUEST;

typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8RSid;
  uint8_t            u8Data[5];
} LIN_S_TL_SF_RESPONSE;

typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Length;
  uint8_t            u8RSid;
  uint8_t            u8Data[4];
} LIN_S_TL_FF_RESPONSE;

typedef LIN_S_TL_CF_REQUEST LIN_S_TL_CF_RESPONSE;

typedef struct LIN_S_TL_BUFFER_STRU_
{
  uint16_t               u16TLFifoLength;
  RB_S_RING_BUFFER_STRU *psTLRxFifo;
  RB_S_RING_BUFFER_STRU *psTLTxFifo;
  uint8_t               *pu8TLRxFifoBuffer;
  uint8_t               *pu8TLTxFifoBuffer;
  uint16_t               u16PDUBufferLength;
  uint8_t               *pu8PDUDataBuffer;
} LIN_S_TL_BUFFER_STRU;

typedef struct LIN_S_TL_PROCESSOR_STRU_
{
  LIN_S_TL_BUFFER_STRU *psBuffer;
  uint8_t               u8Nad;
  uint8_t               u8ReqNad; /* NAD of the request currently being processed */
  uint16_t              u16RxFrameNum;
  uint8_t               u8IsPDUPacket;
  uint8_t               u8PDUFrameIndex;
  uint16_t              u16PDUDataLength;
  uint16_t              u16PDUDataIndex;
  uint32_t              u32NcrStartMs;
  uint32_t              u32ErrorCount;
} LIN_S_TL_PROCESSOR_STRU;

void     tp_init(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad, LIN_S_TL_BUFFER_STRU *psBuffer);
void     tp_transport_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor);
void     tp_recv_rx_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, const void *pvData, uint32_t u32Size);
uint32_t tp_xmit_tx_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, void *pvData, uint32_t u32Size);
uint8_t  tp_request_process(LIN_S_TL_PROCESSOR_STRU *psProcessor);
void     tp_ncr_task(LIN_S_TL_PROCESSOR_STRU *psProcessor);
void     tp_response_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8RSid, void *pvData, uint32_t u32Length);
void     tp_service_id_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length);
uint8_t  tp_nad_is_valid(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad);

/** 1 if current request used functional NAD (0x7E). */
uint8_t  tp_req_is_functional(const LIN_S_TL_PROCESSOR_STRU *psProcessor);

#endif /* TP_CORE_H */
