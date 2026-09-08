#include "bl_startup.h"
#include "bl_scheduler.h"
#include "bl_boot.h"
#include "bl_cfg.h"
#include "bl_timer.h"
#include "diag_routine.h"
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
  uint32_t u32T0;

  /* DFU magic @ 0x20001FFC — capture before init may wipe it. */
  bl_boot_capture_dfu();

  bl_startup_init();

  /* App 10 02 / 11 01: stay Programming + queue 50 02. */
  if (bl_boot_came_from_app() != 0u)
  {
    bl_boot_on_stay();
    lin_var_start();
    bl_run_forever();
  }

  lin_var_start();

  /* No valid App: stay Default, no stay-in-boot window. */
  if (bl_boot_check_app_valid() == 0u)
    bl_run_forever();

#if !BL_STAY_IN_BOOT
  /* App Valid: wait for 31 01 DD 01, else jump App. */
  u32T0 = bl_timer_get_ms();
  while ((bl_timer_get_ms() - u32T0) < BL_STAY_IN_BOOT_WINDOW_MS)
  {
    lin_var_poll();
    if (diag_routine_stay_in_boot() != 0u)
      break;
  }

  if (diag_routine_stay_in_boot() == 0u)
    bl_boot_jump_app();
#endif

  bl_run_forever();
}
