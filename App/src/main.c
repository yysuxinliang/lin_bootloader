#include "bl_startup.h"
#include "bl_scheduler.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "lin_var.h"
#include "lin_driver.h"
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

int main(void)
{
  bl_dbg_uart_init();
  bl_startup_init();
  bl_clock_print_info();
  bl_dbg_print_str("BOOT UDS Phase3\r\n");
  bl_run_forever();
}
