/*******************************************************************************
 * \file name               : lin_tl.h
 * \description             : lin 传输层定义
 * \others                  : 
 * \modification            : 
 * \original version date   : 2023-09-13
 * \original version author : 
 * \original version        : 1.1
 * \latest version date     : 
 * \latest version author   : 
 * \latest version          : 
 * 
 * Copyright (c) 2016 Hangzhou Lingxin Microelectronics Co., Ltd.
 * All rights reserved.
 ******************************************************************************/

#include "UserIncludes.h"

#ifndef LIN_TL_H
#define LIN_TL_H

#include "lin.h"
#include "ring_buffer.h"

/** 
 * @defgroup LIN_TRANSPORT_LAYER
 * @brief lin 传输层定义
 * @{
 */

#define LIN_TL_NAD_SLEEP      0x00  /*!< 休眠节点地址 */
#define LIN_TL_NAD_FUNCTIONAL 0x7E  /*!< 功能节点地址 */
#define LIN_TL_NAD_BROADCAST  0x7F  /*!< 广播节点地址 */

#define LIN_TL_SF_DATA_LENGTH_MAX 5 /*!< 单帧最大携带数据长度   */
#define LIN_TL_FF_DATA_LENGTH_MAX 4 /*!< 首帧最大携带数据长度   */
#define LIN_TL_CF_DATA_LENGTH_MAX 6 /*!< 后续帧最大携带数据长度 */
#define LIN_TL_FRAME_DATA_LENGTH  8 /*!< 传输层帧数据长度       */

#define LIN_TL_GET_RSID(sid) (sid | 0x40)

/**
 * @enum LIN_E_TL_SID_ENUM
 * @brief LIN 传输层服务ID类型
 */
typedef enum LIN_E_TL_SID_ENUM_
{
  // UDS ISO 14229-1
  LIN_SID_DIAGNOSTIC_SESSION_CONTROL = 0x10,
  LIN_SID_ECU_RESET                  = 0x11,
  LIN_SID_CLEAR_DIAGNOSTIC_INFO      = 0x14,
  LIN_SID_READ_DTC_INFO              = 0x19,
  LIN_SID_READ_DATA_BY_ID            = 0x22,
  LIN_SID_READ_MEMORY_BY_ADDRESS     = 0x23,
  LIN_SID_READ_SCALING_DATA_BY_ID    = 0x24,
  LIN_SID_SECURITY_ACCESS            = 0x27,
  LIN_SID_COMMUNICATION_CONTROL      = 0x28,
  LIN_SID_READ_DATA_BY_PID           = 0x2A,
  LIN_SID_DYNAMICALLY_DEFINE_DATA_ID = 0x2C,
  LIN_SID_WRITE_DATA_BY_ID           = 0x2E,
  LIN_SID_INPUT_OUTPUT_CONTROL_BY_ID = 0x2F,
  LIN_SID_ROUTINE_CONTROL            = 0x31,
  LIN_SID_REQUEST_DOWNLOAD           = 0x34,
  LIN_SID_REQUEST_UPLOAD             = 0x35,
  LIN_SID_TRANSFER_DATA              = 0x36,
  LIN_SID_REQUEST_TRANSFER_EXIT      = 0x37,
  LIN_SID_REQUEST_FILE_TRANSFER      = 0x38,
  LIN_SID_WRITE_MEMORY_BY_ADDRESS    = 0x3D,
  LIN_SID_TEST_PRESENT               = 0x3E,
  LIN_SID_ACCESS_TIMING_PARAMETER    = 0x83,
  LIN_SID_SECURE_DATA_TRANSMISSION   = 0x84,
  LIN_SID_CONTROL_DTC_SETTING        = 0x85,
  LIN_SID_RESPONSE_ON_EVENT          = 0x86,
  LIN_SID_LINK_CONTROL               = 0x87,

  // LIN NODE CONFIGURATION SERVICES
  LIN_SID_ASSIGN_NAD             = 0xB0,
  LIN_SID_ASSIGN_FRAME_ID        = 0xB1,
  LIN_SID_READ_BY_ID             = 0xB2,
  LIN_SID_CONDITIONAL_CHANGE_NAD = 0xB3,
  LIN_SID_DATA_DUMP              = 0xB4,
  LIN_SID_SAVE_CONFIGURATION     = 0xB6,
  LIN_SID_ASSIGN_FRAME_ID_RANGE  = 0xB7,
} LIN_E_TL_SID_ENUM;

/**
 * @enum LIN_E_TL_PCI_TYPE_ENUM
 * @brief LIN 传输层控制信息类型
 */
typedef enum LIN_E_TL_PCI_TYPE_ENUM_
{
  LIN_TL_PCI_SF = 0,
  LIN_TL_PCI_FF = 1,
  LIN_TL_PCI_CF = 2
} LIN_E_TL_PCI_TYPE_ENUM;

/**
 * @union LIN_U_TL_PCI_UNION
 * @brief LIN 传输层控制信息结构
 */
typedef union LIN_U_TL_PCI_UNION_
{
  uint8_t u8Byte;
  struct
  {
    uint8_t                u8Additional : 4;
    LIN_E_TL_PCI_TYPE_ENUM ePciType     : 4;
  } sBit;
} LIN_U_TL_PCI_UNION;

/**
 * @struct LIN_S_TL_SF_REQUEST
 * @brief LIN 传输层单帧请求结构
 */
typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Sid;
  uint8_t            u8Data[5];
} LIN_S_TL_SF_REQUEST;

/**
 * @struct LIN_S_TL_FF_REQUEST
 * @brief LIN 传输层首帧请求结构
 */
typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Length;
  uint8_t            u8Sid;
  uint8_t            u8Data[4];
} LIN_S_TL_FF_REQUEST;

/**
 * @struct LIN_S_TL_CF_REQUEST
 * @brief LIN 传输层后续帧请求结构
 */
typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Data[6];
} LIN_S_TL_CF_REQUEST;

/**
 * @struct LIN_S_TL_SF_RESPONSE
 * @brief LIN 传输层单帧响应结构
 */
typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8RSid;
  uint8_t            u8Data[5];
} LIN_S_TL_SF_RESPONSE;

/**
 * @struct LIN_S_TL_FF_RESPONSE
 * @brief LIN 传输层首帧响应结构
 */
typedef struct
{
  uint8_t            u8Nad;
  LIN_U_TL_PCI_UNION uPci;
  uint8_t            u8Length;
  uint8_t            u8RSid;
  uint8_t            u8Data[4];
} LIN_S_TL_FF_RESPONSE;

/**
 * @struct LIN_S_TL_CF_RESPONSE
 * @brief LIN 传输层后续帧响应结构
 */
typedef LIN_S_TL_CF_REQUEST LIN_S_TL_CF_RESPONSE;

/**
 * @enum LIN_S_TL_BUFFER_STRU
 * @brief LIN 传输层处理缓冲区指针
 */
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

/**
 * @enum LIN_S_TL_PROCESSOR_STRU
 * @brief LIN 传输层处理器
 */
typedef struct LIN_S_TL_PROCESSOR_STRU_
{
  LIN_S_TL_BUFFER_STRU *psBuffer;
  uint8_t               u8Nad;
  uint16_t              u16RxFrameNum;
  uint8_t               u8IsPDUPacket;
  uint8_t               u8PDUFrameIndex;
  uint16_t              u16PDUDataLength;
  uint16_t              u16PDUDataIndex;
  uint32_t              u32ErrorCount;
} LIN_S_TL_PROCESSOR_STRU;

/**
 * @}
 */

void     LIN_vTLInit(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad, LIN_S_TL_BUFFER_STRU *psBuffer);
void     LIN_vTLDeinit(LIN_S_TL_PROCESSOR_STRU *psProcessor);
void     LIN_vTLBufferReset(LIN_S_TL_PROCESSOR_STRU *psProcessor);
void     LIN_vTLSetNad(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Nad);
void     LIN_vTLRecvRxData(LIN_S_TL_PROCESSOR_STRU *psProcessor, const void *pvData, uint32_t u32size, uint16_t u16FrameNum);
uint32_t LIN_u32TLXmitTxData(LIN_S_TL_PROCESSOR_STRU *psProcessor, void *pvData, uint32_t u32size);
void     LIN_vTLServiceIDProcess(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length);
void     LIN_vTLSleepProcess(void);
void     LIN_vTLResponseProcess(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8RSid, void *pvData, uint32_t u32Length);
void     LIN_vTLRequestProcess(LIN_S_TL_PROCESSOR_STRU *psProcessor);

#endif
