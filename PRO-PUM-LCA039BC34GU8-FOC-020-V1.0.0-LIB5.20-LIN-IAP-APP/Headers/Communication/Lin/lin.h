/*******************************************************************************
 * \file name               : lin.h
 * \description             : lin 协议类型定义及通用函数接口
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

#ifndef LIN_H
#define LIN_H

#include <stdint.h>

/** 
 * @defgroup LIN_TYPE
 * @brief lin 协议类型定义
 * @{
 */

#define LIN_MAX_DATA_LENGTH              8
#define LIN_SYNC_BYTE                    0x55
#define LIN_FRAME_ID_MASK                0x3F
#define LIN_DIAGNOSTIC_REQUEST_ID        0x3C
#define LIN_DIAGNOSTIC_RESPONSE_ID       0x3D
#define LIN_DIAGNOSTIC_REQUEST_PID       0x3C
#define LIN_DIAGNOSTIC_RESPONSE_PID      0x3D
#define LIN_IS_VALID_SIGNAL_FRAME_ID(id) ((id <= 0x3F) && (id >= 0x00))
#define LIN_IS_VALID_DATA_LENGTH(len)    ((len <= LIN_MAX_DATA_LENGTH) && (len >= 0))

/**
 * @union LIN_U_PID_UNION
 * @brief LIN uPid场
 */
typedef union LIN_U_PID_UNION_
{
  uint8_t u8Byte;
  struct
  {
    uint8_t u8Id0 : 1;
    uint8_t u8Id1 : 1;
    uint8_t u8Id2 : 1;
    uint8_t u8Id3 : 1;
    uint8_t u8Id4 : 1;
    uint8_t u8Id5 : 1;
    uint8_t u8P0  : 1;
    uint8_t u8P1  : 1;
  } sBit;
} LIN_U_PID_UNION;

/**
 * @enum LIN_E_CHECKSUM_TYPE_ENUM
 * @brief LIN 校验类型
 */
typedef enum LIN_E_CHECKSUM_TYPE_ENUM_
{
  LIN_CHECKSUM_CLASSIC = 0, /*!< LIN经典校验     */
  LIN_CHECKSUM_ENHANCE = 1, /*!< LIN增强校验     */
} LIN_E_CHECKSUM_TYPE_ENUM;

/**
 * @enum LIN_E_FRAME_TYPE_ENUM
 * @brief LIN 帧类型
 */
typedef enum LIN_E_FRAME_TYPE_ENUM_
{
  LIN_UNCONDITIONAL_FRAME       = 0, /*!< 无条件帧      */
  LIN_EVENT_TRIGGERED_FRAME     = 1, /*!< 事件触发帧    */
  LIN_SPORADIC_FRAME            = 2, /*!< 偶发帧        */
  LIN_DIAGNOSTIC_REQUEST_FRAME  = 3, /*!< 诊断主机请求帧 */
  LIN_DIAGNOSTIC_RESPONSE_FRAME = 4, /*!< 诊断从机响应帧 */
  LIN_RESERVED_FRAME            = 5, /*!< 保留帧        */
} LIN_E_FRAME_TYPE_ENUM;

/**
 * @enum LIN_E_FRAME_DIR_ENUM
 * @brief LIN 帧传输方向
 */
typedef enum LIN_E_FRAME_DIR_ENUM_
{
  LIN_FRAME_DIR_TRANSMIT = 0,
  LIN_FRAME_DIR_RECEIVE  = 1,
} LIN_E_FRAME_DIR_ENUM;

/**
 * @enum LIN_E_ERROR_ENUM
 * @brief LIN 协议错误类型
 */
typedef enum LIN_E_ERROR_ENUM_
{
  LIN_ERROR_NONE         = 0,
  LIN_ERROR_TIMEOUT      = 1,
  LIN_ERROR_SYNC_INVALID = 2,
  LIN_ERROR_ID_INVALID   = 3,
  LIN_ERROR_DATA_INVALID = 4,
  LIN_ERROR_TX_ERROR     = 5,
} LIN_E_ERROR_ENUM;

/**
 * @union LIN_U_FRAME_INFO_UNION
 * @brief LIN 协议帧配置信息
 */
typedef union LIN_U_FRAME_INFO_UNION_
{
  uint8_t u8Byte;
  struct
  {
    LIN_E_FRAME_TYPE_ENUM    eType      : 3; /*!< 帧类型     */
    LIN_E_FRAME_DIR_ENUM     eDir       : 1; /*!< 帧传输方向 */
    LIN_E_CHECKSUM_TYPE_ENUM eCheck     : 1; /*!< 帧校验方式 */
    uint8_t                  u8Active   : 1; /*!< 帧是否有效 */
    uint8_t                  u8Reversed : 2;
  } sBit;
} LIN_U_FRAME_INFO_UNION;

/**
 * @struct LIN_S_FRAME_SLOT_STRU
 * @brief LIN 协议帧槽
 */
typedef struct LIN_S_FRAME_SLOT_STRU_
{
  LIN_U_PID_UNION        uPid;     /*!< 帧PID            */
  LIN_U_FRAME_INFO_UNION uInfo;    /*!< 帧相关信息        */
  uint8_t                u8Length; /*!< 帧数据长度        */
  uint8_t               *pu8Data;  /*!< 帧缓冲区(>=len+1) */
} LIN_S_FRAME_SLOT_STRU;

/**
 * @struct LIN_S_DEBUG_INFO_STRU
 * @brief LIN 协议调试信息记录
 */
typedef struct LIN_S_DEBUG_INFO_STRU_
{
  uint32_t u32FrameCount;
  uint32_t u32ErrorCount;
} LIN_S_DEBUG_INFO_STRU;

/**
 * @}
 */

LIN_U_PID_UNION LIN_uFramePidCalc(uint8_t u8Id);
uint8_t         LIN_u8DataChecksumCalc(uint8_t u8Pid, const uint8_t *pu8Data, uint8_t u8Length, LIN_E_CHECKSUM_TYPE_ENUM eType);

#endif
