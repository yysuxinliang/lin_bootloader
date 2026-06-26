#include "bl_timer.h"
#include "bl_system.h"
#include "bl_build.h"
#include "lcm32f039.h"
#include "lcm32f039_rcc.h"

static volatile uint32_t s_u32MsTick;
static uint32_t          s_u32CpuHz;

static void bl_clock_print_line(const char *label, uint32_t hz)
{
  bl_dbg_print_str(label);
  bl_dbg_print_u32(hz);
  bl_dbg_print_str(" Hz\r\n");
}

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

void bl_clock_print_info(void)
{
  RCC_ClocksTypeDef clocks;

  RCC_GetClockFreq(&clocks);

  bl_dbg_print_str("=== RCC Clock ===\r\n");
  bl_clock_print_line("HSI       = ", clocks.HSI_Frequency);
  bl_clock_print_line("SYSCLK_IN = ", clocks.SYSCLK_IN_Frequency);
  bl_clock_print_line("SYSCLK    = ", clocks.SYSCLK_Frequency);
  bl_clock_print_line("HCLK      = ", clocks.HCLK_Frequency);
  bl_clock_print_line("PCLK0     = ", clocks.PCLK0_Frequency);
  bl_clock_print_line("PCLK1     = ", clocks.PCLK1_Frequency);

  if (RCC_GetSYSCLKSource() == RCC_SYSCLKSource_PLLCLK)
    bl_clock_print_line("PLL       = ", clocks.PLL_Frequency);
  else
    bl_dbg_print_str("PLL       = OFF (HSI direct)\r\n");

  bl_clock_print_line("UART0     = ", clocks.UART0_Frequency);
  bl_clock_print_line("UART1     = ", clocks.UART1_Frequency);
  bl_dbg_print_str("SysTick   = HCLK ");
  bl_dbg_print_u32(s_u32CpuHz);
  bl_dbg_print_str(" Hz\r\n");
}

void SysTick_Handler(void)
{
  bl_timer_1ms_isr();
}
