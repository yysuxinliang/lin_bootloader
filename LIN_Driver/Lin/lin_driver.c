#include "lin_driver.h"
#include "lcm32f039_uart.h"
#include "lcm32f039_dma.h"

static inline void LIN_vSlaveDmaRxTeardown(LIN_S_SLAVE_HANDLE_STRU *psHandle);

/// 帧槽查找表
static LIN_S_FRAME_SLOT_STRU LIN_sFrameSlotsLut[LIN_SLAVE_FRAME_SLOTS_NUMBER];

/**
 * @brief 帧槽注册
 * @param[in] psSlot 帧槽
 * @return uint8_t 注册是否成功
 * @retval 1 成功
 * @retval 0 失败
 */
uint8_t LIN_u8FrameSlotRegister(LIN_S_FRAME_SLOT_STRU *psSlot)
{
  static uint8_t u8Num     = 0;
  uint8_t        u8Success = 1;
  if (u8Num >= LIN_SLAVE_FRAME_SLOTS_NUMBER)
  {
    u8Success = 0;
  }
  if (!LIN_IS_VALID_SIGNAL_FRAME_ID((psSlot->uPid.u8Byte & LIN_FRAME_ID_MASK)))
  {
    u8Success = 0;
  }
  if (!LIN_IS_VALID_DATA_LENGTH(psSlot->u8Length))
  {
    u8Success = 0;
  }
  if (u8Success)
  {
    LIN_sFrameSlotsLut[u8Num].uPid     = psSlot->uPid;
    LIN_sFrameSlotsLut[u8Num].uInfo    = psSlot->uInfo;
    LIN_sFrameSlotsLut[u8Num].u8Length = psSlot->u8Length;
    LIN_sFrameSlotsLut[u8Num].pu8Data  = psSlot->pu8Data;
    u8Num++;
  }
  return u8Success;
}

/**
 * @brief 根据PID查找帧
 * @param[in] u8Pid 帧PID
 * @return LIN_S_FRAME_SLOT_STRU 查找结果
 */
static LIN_S_FRAME_SLOT_STRU *LIN_psFrameSlotSearch(uint8_t u8Pid)
{
  LIN_S_FRAME_SLOT_STRU *psFrameSlot = 0;
  for (uint8_t i = 0; i < LIN_SLAVE_FRAME_SLOTS_NUMBER; i++)
  {
    if (LIN_sFrameSlotsLut[i].uPid.u8Byte == u8Pid)
    {
      psFrameSlot = &LIN_sFrameSlotsLut[i];
      break;
    }
  }
  return psFrameSlot;
}

/**
 * @brief lin 从机处理初始化
 * @param[in] psHandle    lin从机处理实例
 * @param[in] psConfig    lin从机配置实例
 * @param[in] psInterface lin从机配置接口实例
 */
void LIN_vSlaveInit(LIN_S_SLAVE_HANDLE_STRU *psHandle, LIN_S_SLAVE_CONFIG_STRU *psConfig, LIN_S_SLAVE_INTERFACE_STRU *psInterface)
{
  psHandle->psConfig       = psConfig;
  psHandle->psInterface    = psInterface;
  psHandle->psCurrentFrame = 0;
  psHandle->vXferStart     = 0;
  psHandle->vXferComplete  = 0;
  psHandle->eState         = LIN_SLAVE_STOP;
  psHandle->eError         = LIN_ERROR_NONE;
  psHandle->u8Count        = 0;
  psHandle->u8DmaRxPending = 0u;
  psHandle->u8TxInFlight   = 0u;

  if (psHandle->psInterface->LIN_vGpioInit)
    psHandle->psInterface->LIN_vGpioInit();
  if (psHandle->psInterface->LIN_vDmaRxInit)
    psHandle->psInterface->LIN_vDmaRxInit();
  if (psHandle->psInterface->LIN_vDmaTxInit)
    psHandle->psInterface->LIN_vDmaTxInit();
}

/**
 * @brief lin 从机处理反初始化
 * @param[in] psHandle lin从机处理实例
 */
void LIN_vSlaveDeinit(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if (psHandle->psConfig != 0)
    LIN_vSlaveDmaRxTeardown(psHandle);

  if (psHandle->psConfig != 0 && psHandle->psConfig->psDmaTx)
    DMA_DeInit(psHandle->psConfig->psDmaTx);
  if (psHandle->psConfig != 0 && psHandle->psConfig->psDmaRx)
    DMA_DeInit(psHandle->psConfig->psDmaRx);
  if (psHandle->psConfig != 0 && psHandle->psConfig->psUart)
    UART_DeInit(psHandle->psConfig->psUart);

  psHandle->psConfig       = 0;
  psHandle->psInterface    = 0;
  psHandle->psCurrentFrame = 0;
  psHandle->vXferStart     = 0;
  psHandle->vXferComplete  = 0;
  psHandle->eState         = LIN_SLAVE_STOP;
  psHandle->eError         = LIN_ERROR_NONE;
  psHandle->u8Count        = 0;
  psHandle->u8DmaRxPending = 0u;
  psHandle->u8TxInFlight   = 0u;
}

/**
 * @brief lin 从机启动
 * @param[in] psHandle      lin从机处理实例
 * @param[in] vXferStart    lin从机数据传输开始回调
 * @param[in] vXferComplete lin从机数据传输完成回调
 * @return uint8_t lin从机启动是否成功
 * @retval 1 启动成功
 * @retval 0 启动失败
 */
uint8_t LIN_u8SlaveStart(LIN_S_SLAVE_HANDLE_STRU *psHandle, LIN_V_SLAVE_CALLBACK vXferStart, LIN_V_SLAVE_CALLBACK vXferComplete)
{
  if (psHandle->eState != LIN_SLAVE_STOP)
  {
    return 0;
  }

  psHandle->vXferStart    = vXferStart;
  psHandle->vXferComplete = vXferComplete;

  if (psHandle->psInterface->LIN_vClkCmd)
    psHandle->psInterface->LIN_vClkCmd(1);
  if (psHandle->psInterface->LIN_vUartInit)
    psHandle->psInterface->LIN_vUartInit(psHandle->psConfig->u32Baudrate);
  if (psHandle->psInterface->LIN_vIrqCmd)
    psHandle->psInterface->LIN_vIrqCmd(1);

  psHandle->eState = LIN_SLAVE_IDLE;
  return 1;
}

/**
 * @brief lin 从机停止
 * @param[in] psHandle lin从机处理实例
 * @return uint8_t lin从机停止是否成功
 * @retval 1 停止成功
 * @retval 0 停止失败
 */
uint8_t LIN_u8SlaveStop(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if (psHandle->eState == LIN_SLAVE_STOP)
  {
    return 0;
  }

  LIN_vSlaveDmaRxTeardown(psHandle);

  if (psHandle->psInterface->LIN_vIrqCmd)
    psHandle->psInterface->LIN_vIrqCmd(0);
  if (psHandle->psInterface->LIN_vClkCmd)
    psHandle->psInterface->LIN_vClkCmd(0);

  psHandle->u8TxInFlight = 0u;
  psHandle->eState       = LIN_SLAVE_STOP;
  return 1;
}

/**
 * @brief lin 从机波特率设置
 * @param[in] psHandle   lin从机处理实例
 * @param[in] u32Baudrate 波特率
 */
void LIN_vSlaveSetBaudrate(LIN_S_SLAVE_HANDLE_STRU *psHandle, uint32_t u32Baudrate)
{
  psHandle->psConfig->u32Baudrate = u32Baudrate;
}

/** Disable UART RX DMA only; does not touch LIN state machine. */
static inline void LIN_vSlaveDmaRxTeardown(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if ((psHandle->psConfig == 0) || (psHandle->psConfig->psDmaRx == 0))
    return;
  if (psHandle->u8DmaRxPending == 0u)
    return;

  DMA_Cmd(psHandle->psConfig->psDmaRx, DISABLE);
  psHandle->psConfig->psUart->DMACR &= ~UART_DMAReq_Rx;
  psHandle->u8DmaRxPending = 0u;
}

/**
 * @brief lin 从机状态机复位
 * @param[in] psHandle lin从机处理实例
 */
static inline void LIN_vSlaveReset(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  LIN_vSlaveDmaRxTeardown(psHandle);
  psHandle->u8Count        = 0;
  psHandle->u8TxInFlight   = 0u;
  psHandle->eState         = LIN_SLAVE_IDLE;
  psHandle->psConfig->psUart->IMSC &= ~UART_IT_RX;
}

/**
 * @brief lin 从机DMA接收数据
 * @param[in] psHandle lin从机处理实例
 */
static inline void LIN_vSlaveRecvData(LIN_S_SLAVE_HANDLE_STRU *psHandle, uint32_t u32Address)
{
  LIN_vSlaveDmaRxTeardown(psHandle);
  psHandle->psConfig->psDmaRx->DAR    = u32Address ? u32Address : (uint32_t)psHandle->psCurrentFrame->pu8Data;
  psHandle->psConfig->psDmaRx->CTL_H  = psHandle->psCurrentFrame->u8Length + 1;
  DMA_Cmd(psHandle->psConfig->psDmaRx, ENABLE);
  psHandle->psConfig->psUart->DMACR  |= UART_DMAReq_Rx;
  psHandle->u8DmaRxPending            = 1u;
}

/**
 * @brief lin 从机发送数据
 * @param[in] psHandle lin从机处理实例
 */
static inline void LIN_vSlaveSendData(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if (psHandle->psConfig->psDmaTx)
  {
    DMA_Cmd(psHandle->psConfig->psDmaTx, DISABLE);
    psHandle->psConfig->psUart->DMACR &= ~UART_DMAReq_Tx;
    psHandle->psConfig->psDmaTx->SAR   = (uint32_t)psHandle->psCurrentFrame->pu8Data;
    psHandle->psConfig->psDmaTx->CTL_H = psHandle->psCurrentFrame->u8Length + 1;
    DMA_Cmd(psHandle->psConfig->psDmaTx, ENABLE);
    psHandle->psConfig->psUart->DMACR |= UART_DMAReq_Tx;
  }
  else
  {
    for (uint8_t i = 0; i <= psHandle->psCurrentFrame->u8Length; i++)
    {
      while ((psHandle->psConfig->psUart->FR & UARTFR_TXFF))
      {
      }
      psHandle->psConfig->psUart->DR = psHandle->psCurrentFrame->pu8Data[i];
    }
    LIN_vSlaveDmaTxIrq(psHandle);
  }
}

#ifndef LIN_TX_NO_READ_BACK
static inline void LIN_vSlaveTxReadBackCheck(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  uint8_t u8Error = 0;
  for (uint8_t i = 0; i <= psHandle->psCurrentFrame->u8Length; i++)
  {
    if (psHandle->psCurrentFrame->pu8Data[i] != psHandle->u8ReadBackBuffer[i])
    {
      u8Error = 1;
      break;
    }
  }
  if (u8Error)
  {
    psHandle->eError = LIN_ERROR_TX_ERROR;
  }
}
#endif

static inline void LIN_vSlaveRxDataCheck(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  uint8_t eChecksum;
  eChecksum = LIN_u8DataChecksumCalc(psHandle->psCurrentFrame->uPid.u8Byte, psHandle->psCurrentFrame->pu8Data, psHandle->psCurrentFrame->u8Length, psHandle->psCurrentFrame->uInfo.sBit.eCheck);
  if (eChecksum != psHandle->psCurrentFrame->pu8Data[psHandle->psCurrentFrame->u8Length])
  {
    psHandle->eError = LIN_ERROR_DATA_INVALID;
  }
  else
  {
    if (psHandle->vXferComplete)
      psHandle->vXferComplete(psHandle->psCurrentFrame, 0);
  }
}

/**
 * @brief lin 从机帧处理
 * @param[in] psHandle lin从机处理实例
 * @note 该函数需在相应串口中断服务函数中调用
 */
void LIN_vSlaveFrameProcessor(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  UART_TypeDef          *psUartInst = psHandle->psConfig->psUart;
  uint32_t               u32Mis     = psUartInst->MIS;
  uint8_t                u8Data     = 0;
  uint8_t                u8HasData  = 0;
  LIN_E_SLAVE_STATE_ENUM eState     = psHandle->eState;

  /* UART_IT_RT is enabled at init. Clear it or the UART ISR re-enters. */
  if (u32Mis & UART_IT_RT)
    psUartInst->ICR |= UART_IT_RT;

  /*
   * Same order as the original driver: consume one RX byte BEFORE LINE.
   * LIN BREAK deposits a dummy (often 0x00) in the FIFO. If that byte is
   * left until after we enter SYNC, it is treated as a failed 0x55 and
   * the real SYNC is lost. Empty FIFO: do not read DR.
   */
  if ((psUartInst->FR & UARTFR_RXFE) == 0u)
  {
    u8Data    = (uint8_t)(psUartInst->DR & 0xFFu);
    u8HasData = 1u;
  }

  if (u32Mis & UART_IT_LINE)
  {
    psUartInst->ICR |= UART_IT_LINE;
    if (psHandle->u8DmaRxPending != 0u)
      LIN_vSlaveDmaRxTeardown(psHandle);
    psHandle->u8TxInFlight = 0u;
    psHandle->eState       = LIN_SLAVE_SYNC;
    psUartInst->IMSC |= UART_IT_RX;
  }

  if (u32Mis & UART_IT_RX)
  {
    psUartInst->ICR |= UART_IT_RX;
    if (u8HasData == 0u)
      return;

    switch (eState)
    {
      case LIN_SLAVE_SYNC:
      {
        if (u8Data == LIN_SYNC_BYTE)
        {
          psHandle->eState = LIN_SLAVE_PID;
        }
        else
        {
          psHandle->eError = LIN_ERROR_SYNC_INVALID;
          LIN_vSlaveReset(psHandle);
        }
        break;
      }
      case LIN_SLAVE_PID:
      {
        psHandle->psCurrentFrame = LIN_psFrameSlotSearch(u8Data);
        if (psHandle->psCurrentFrame)
        {
          if (psHandle->vXferStart)
            psHandle->vXferStart(psHandle->psCurrentFrame, 0);
          if (!psHandle->psCurrentFrame->uInfo.sBit.u8Active)
          {
            LIN_vSlaveReset(psHandle);
            break;
          }
          if (psHandle->psCurrentFrame->uInfo.sBit.eDir == LIN_FRAME_DIR_TRANSMIT)
          {
            psHandle->u8TxInFlight = 1u;
            psHandle->psCurrentFrame->pu8Data[psHandle->psCurrentFrame->u8Length] = LIN_u8DataChecksumCalc(psHandle->psCurrentFrame->uPid.u8Byte, psHandle->psCurrentFrame->pu8Data, psHandle->psCurrentFrame->u8Length, psHandle->psCurrentFrame->uInfo.sBit.eCheck);
            LIN_vSlaveSendData(psHandle);
#ifdef LIN_TX_NO_READ_BACK
            psHandle->psConfig->psUart->IMSC &= ~UART_IT_RX;
            break;
#endif
          }
          if (psHandle->psConfig->psDmaRx)  // TX时反读清空FIFO
          {
            psHandle->psConfig->psUart->IMSC &= ~UART_IT_RX;
            LIN_vSlaveRecvData(psHandle, psHandle->psCurrentFrame->uInfo.sBit.eDir ? 0 : (uint32_t)&psHandle->u8ReadBackBuffer);
          }
          else
          {
            psHandle->u8Count = 0;
          }
          psHandle->eState = LIN_SLAVE_RESPONSE;
        }
        else
        {
          psHandle->eError = LIN_ERROR_ID_INVALID;
          LIN_vSlaveReset(psHandle);
        }
        break;
      }
      case LIN_SLAVE_RESPONSE:
      {
        if (!psHandle->psConfig->psDmaRx)
        {
          if (psHandle->psCurrentFrame->uInfo.sBit.eDir)
          {
            psHandle->psCurrentFrame->pu8Data[psHandle->u8Count] = u8Data;
          }
#ifndef LIN_TX_NO_READ_BACK
          else
          {
            psHandle->u8ReadBackBuffer[psHandle->u8Count] = u8Data;
          }
#endif
          psHandle->u8Count++;
          if (psHandle->u8Count > psHandle->psCurrentFrame->u8Length)
          {
            LIN_vSlaveDmaRxIrq(psHandle);
          }
        }
        break;
      }
      default:
        break;
    }
  }
}

/**
 * @brief lin 从机接收dma中断处理
 *        对接收结果进行校验
 * @param[in] psHandle lin从机处理实例
 * @note 该函数需在相应DMA传输完成中断中调用
 */
void LIN_vSlaveDmaRxIrq(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if (psHandle->u8DmaRxPending != 0u)
  {
    LIN_vSlaveDmaRxTeardown(psHandle);
    if (psHandle->eState != LIN_SLAVE_RESPONSE)
      return;
  }
  else if (psHandle->eState != LIN_SLAVE_RESPONSE)
  {
    return;
  }

  if (psHandle->psCurrentFrame == 0)
    return;

  if (psHandle->psCurrentFrame->uInfo.sBit.eDir)
  {
    LIN_vSlaveRxDataCheck(psHandle);
  }
#ifndef LIN_TX_NO_READ_BACK
  else
  {
    LIN_vSlaveTxReadBackCheck(psHandle);
  }
#endif

  LIN_vSlaveReset(psHandle);
}

/**
 * @brief lin 从机发送dma中断处理
 * @param[in] psHandle lin从机处理实例
 * @note 该函数需在相应DMA传输完成中断中调用
 */
void LIN_vSlaveDmaTxIrq(LIN_S_SLAVE_HANDLE_STRU *psHandle)
{
  if (psHandle->vXferComplete)
    psHandle->vXferComplete(psHandle->psCurrentFrame, 0);

  LIN_vSlaveReset(psHandle);
}

