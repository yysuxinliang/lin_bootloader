#include "bl_startup.h"
#include "bl_scheduler.h"
#include "bl_system.h"
#include "bl_boot.h"
#include "bl_build.h"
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
#if BL_DEBUG_PRINT
  bl_dbg_uart_init();
#endif

  /* Check magic / jump App before heavy init (magic @ 0x20001FFC must stay intact). */
  if (bl_boot_try_run_app() != 0u)
  {
    for (;;)
    {
    }
  }

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("BOOT: stay in bootloader\r\n");
#endif

  bl_startup_init();
  bl_boot_on_stay();
  bl_run_forever();
}
