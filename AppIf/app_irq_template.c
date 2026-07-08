/**
 * @file app_irq_template.c
 * @brief Copy UART/DMA handlers into your App project (do not compile this file as-is).
 */

#if 0

#include "lin_driver.h"
#include "lin_var.h"
#include "lcm32f039_dma.h"

void UART0_Handler(void)
{
  LIN_vSlaveFrameProcessor(lin_var_get_slave_handle());
}

void DMAC_CH0_Handler(void)
{
  if (DMA_GetFlagStatus(DMA1_IT_TC0))
  {
    DMA_ClearITPendingBit(DMA1_IT_TC0);
    LIN_vSlaveDmaRxIrq(lin_var_get_slave_handle());
  }
}

#endif
