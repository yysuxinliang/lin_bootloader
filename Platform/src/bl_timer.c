#include "bl_timer.h"
#include "bl_build.h"
#include "lcm32f039.h"
#include "lcm32f039_rcc.h"

static volatile uint32_t s_u32MsTick;
static uint32_t          s_u32CpuHz;

uint32_t bl_timer_get_cpu_hz(void)
{
  return s_u32CpuHz;
}

void bl_timer_1ms_isr(void)
{
  s_u32MsTick++;
}

uint32_t bl_timer_get_ms(void)
{
  return s_u32MsTick;
}

static uint32_t bl_timer_query_hclk(void)
{
  RCC_ClocksTypeDef clocks;

  RCC_GetClockFreq(&clocks);
  if (clocks.HCLK_Frequency != 0u)
    return clocks.HCLK_Frequency;
  return BL_CPU_CLK_HZ;
}

void bl_timer_init(void)
{
  s_u32MsTick = 0u;
  s_u32CpuHz  = bl_timer_query_hclk();
  SysTick->LOAD = (s_u32CpuHz / 1000u) - 1u;
  SysTick->VAL  = 0u;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}

#ifndef BL_TIMER_NO_SYSTICK_HANDLER
void SysTick_Handler(void)
{
  bl_timer_1ms_isr();
}
#endif /* BL_TIMER_NO_SYSTICK_HANDLER */
