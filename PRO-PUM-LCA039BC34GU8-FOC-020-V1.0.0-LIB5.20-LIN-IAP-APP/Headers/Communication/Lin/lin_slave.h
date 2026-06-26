/*******************************************************************************
 * \file name               : lin_slave.h
 * \description             : lin 从机处理 lcm32f039
 * \others                  : 
 * \modification            : 
 * \original version date   : 2023-09-13
 * \original version author : 
 * \original version        : 1.1
 * \latest version date     : 2023-09-25
 * \latest version author   : 
 * \latest version          : 1.1
 * 
 * Copyright (c) 2016 Hangzhou Lingxin Microelectronics Co., Ltd.
 * All rights reserved.
 ******************************************************************************/
 
#include "UserIncludes.h"

#ifndef LIN_SLAVE_H
#define LIN_SLAVE_H

#include "lin.h"
#include "lcm32f039.h"

/** 
 * @defgroup LIN_SLAVE_039
 * @brief lin 从机 lcm32f039
 * @{
 */
// 
#ifndef LIN_SLAVE_FRAME_SLOTS_NUMBER
#  define LIN_SLAVE_FRAME_SLOTS_NUMBER 2 /*!< LIN从机帧槽数目 */
#endif

/**
 * @struct LIN_S_SLAVE_CONFIG_STRU
 * @brief LIN 从机配置
 */
typedef struct LIN_S_SLAVE_CONFIG_STRU_
{
  UART_TypeDef        *psUart;
  DMA_Channel_TypeDef *psDmaRx;
  DMA_Channel_TypeDef *psDmaTx;
  uint32_t             u32Baudrate;
} LIN_S_SLAVE_CONFIG_STRU;

/**
 * @struct LIN_S_SLAVE_INTERFACE_STRU
 * @brief LIN 从机配置接口函数
 */
typedef struct LIN_S_SLAVE_INTERFACE_STRU_
{
  void (*LIN_vGpioInit)(void);
  void (*LIN_vUartInit)(uint32_t);
  void (*LIN_vClkCmd)(uint8_t);
  void (*LIN_vIrqCmd)(uint8_t);
  void (*LIN_vDmaRxInit)(void);
  void (*LIN_vDmaTxInit)(void);
} LIN_S_SLAVE_INTERFACE_STRU;

/**
 * @enum LIN_E_SLAVE_STATE_ENUM
 * @brief LIN 从机状态机
 */
typedef enum LIN_E_SLAVE_STATE_ENUM_
{
  LIN_SLAVE_STOP     = 0,
  LIN_SLAVE_IDLE     = 1,
  LIN_SLAVE_SYNC     = 2,
  LIN_SLAVE_PID      = 3,
  LIN_SLAVE_RESPONSE = 4,
} LIN_E_SLAVE_STATE_ENUM;

typedef void (*LIN_V_SLAVE_CALLBACK)(LIN_S_FRAME_SLOT_STRU *psFrame, void *pvArgs);

/**
 * @struct LIN_S_SLAVE_HANDLE_STRU
 * @brief LIN 从机处理
 */
typedef struct LIN_S_SLAVE_HANDLE_STRU_
{
  LIN_S_SLAVE_CONFIG_STRU    *psConfig;              /*!< 配置外设      */
  LIN_S_SLAVE_INTERFACE_STRU *psInterface;           /*!< 配置接口      */
  LIN_S_FRAME_SLOT_STRU      *psCurrentFrame;        /*!< 当前帧        */
  LIN_V_SLAVE_CALLBACK        vXferStart;            /*!< 传输开始回调   */
  LIN_V_SLAVE_CALLBACK        vXferComplete;         /*!< 传输完成回调   */
  LIN_E_SLAVE_STATE_ENUM      eState;                /*!< 从机状态机     */
  LIN_E_ERROR_ENUM            eError;                /*!< 错误信息       */
  uint8_t                     u8Count;               /*!< 中断接收计数器  */
#ifndef LIN_TX_NO_READ_BACK
  uint8_t u8ReadBackBuffer[LIN_MAX_DATA_LENGTH + 1]; /*!< 发送反读缓冲区  */
#endif
#ifdef LIN_DEBUG
  LIN_S_DEBUG_INFO_STRU sDebugInfo;                  /*!< 调试信息       */
#endif
} LIN_S_SLAVE_HANDLE_STRU;

/**
 * @}
 */

uint8_t LIN_u8FrameSlotRegister(LIN_S_FRAME_SLOT_STRU *psSlot);
void    LIN_vSlaveInit(LIN_S_SLAVE_HANDLE_STRU *psHandle, LIN_S_SLAVE_CONFIG_STRU *psConfig, LIN_S_SLAVE_INTERFACE_STRU *psInterface);
void    LIN_vSlaveDeinit(LIN_S_SLAVE_HANDLE_STRU *psHandle);
uint8_t LIN_u8SlaveStart(LIN_S_SLAVE_HANDLE_STRU *psHandle, LIN_V_SLAVE_CALLBACK vXferStart, LIN_V_SLAVE_CALLBACK vXferComplete);
uint8_t LIN_u8SlaveStop(LIN_S_SLAVE_HANDLE_STRU *psHandle);
void    LIN_vSlaveSetBaudrate(LIN_S_SLAVE_HANDLE_STRU *psHandle, uint32_t u32Baudrate);
void    LIN_vSlaveFrameProcessor(LIN_S_SLAVE_HANDLE_STRU *psHandle);
void    LIN_vSlaveDmaRxIrq(LIN_S_SLAVE_HANDLE_STRU *psHandle);
void    LIN_vSlaveDmaTxIrq(LIN_S_SLAVE_HANDLE_STRU *psHandle);

#endif
