#include "bl_timer.h"
#include "bl_cfg.h"
#include "lcm32f039.h"
#if !BL_IS_BOOT()
#include "lcm32f039_rcc.h"
#endif

static volatile uint32_t s_u32MsTick;

#if BL_IS_BOOT()
#define BL_SYSTICK_LOAD  ((BL_CPU_CLK_HZ / 1000u) - 1u)
#endif

uint32_t bl_timer_get_cpu_hz(void)
{
#if BL_IS_BOOT()
  return BL_CPU_CLK_HZ;
#else
  static uint32_t s_u32CpuHz;

  if (s_u32CpuHz == 0u)
  {
    RCC_ClocksTypeDef clocks;

    RCC_GetClockFreq(&clocks);
    s_u32CpuHz = (clocks.HCLK_Frequency != 0u) ? clocks.HCLK_Frequency : BL_CPU_CLK_HZ;
  }
  return s_u32CpuHz;
#endif
}

void bl_timer_1ms_isr(void)
{
  s_u32MsTick++;
}

uint32_t bl_timer_get_ms(void)
{
  return s_u32MsTick;
}

void bl_timer_init(void)
{
  s_u32MsTick = 0u;
#if BL_IS_BOOT()
  SysTick->LOAD = BL_SYSTICK_LOAD;
#else
  SysTick->LOAD = (bl_timer_get_cpu_hz() / 1000u) - 1u;
#endif
  SysTick->VAL  = 0u;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}

#ifndef BL_TIMER_NO_SYSTICK_HANDLER
void SysTick_Handler(void)
{
  bl_timer_1ms_isr();
}
#endif /* BL_TIMER_NO_SYSTICK_HANDLER */
