#include "bl_boot.h"
#include "bl_memory.h"
#include "bl_flash.h"
#include "bl_build.h"
#include "bl_system.h"
#include "diag_var.h"
#include "diag_timer.h"
#include "diag_security.h"
#include "lcm32f039.h"
#include <string.h>

#define BL_BOOT_VECTOR_COPY_SIZE  0xC0u

static uint8_t s_u8DfuEntryFromApp;

static volatile uint32_t *bl_boot_dfu_reg(void)
{
  return (volatile uint32_t *)BL_DFU_MODE_REG_ADDR;
}

static void bl_boot_clear_dfu_magic(void)
{
  *bl_boot_dfu_reg() = 0u;
}

uint8_t bl_boot_check_app_valid(void)
{
  volatile uint32_t const *pu32AppVector = (volatile uint32_t const *)BL_APP_START;

  if (bl_flash_is_app_valid() == 0u)
    return 0u;

  if (pu32AppVector[0] < BL_RAM_BASE || pu32AppVector[0] > BL_RAM_END)
    return 0u;

  if (pu32AppVector[1] < BL_APP_START || pu32AppVector[1] > BL_FLASH_END)
    return 0u;

  return 1u;
}

static uint8_t bl_boot_should_jump(void)
{
#if BL_STAY_IN_BOOT
  return 0u;
#else
  if (bl_boot_check_app_valid() == 0u)
    return 0u;

  if (*bl_boot_dfu_reg() == BL_DFU_MODE_MAGIC)
  {
    s_u8DfuEntryFromApp = 1u;
    return 0u;
  }

  return 1u;
#endif
}

static void bl_boot_redirect_vector(void)
{
  memcpy((void *)BL_RAM_BASE, (void *)BL_APP_START, BL_BOOT_VECTOR_COPY_SIZE);
  FLASH->CR &= ~(0x3u << 24);
  FLASH->CR |= (0x3u << 24);
}

void bl_boot_jump_app(void)
{
  volatile uint32_t const *pu32AppVector = (volatile uint32_t const *)BL_APP_START;
  void (*pfnResetHandler)(void);

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  uint32_t u32Sp = pu32AppVector[0];
  uint32_t u32Pc = pu32AppVector[1];

  bl_dbg_print_str("BOOT: jump APP SP=0x");
  bl_dbg_print_hex32(u32Sp);
  bl_dbg_print_str(" PC=0x");
  bl_dbg_print_hex32(u32Pc);
  bl_dbg_print_str("\r\n");
#endif

  __disable_irq();
  SysTick->CTRL = 0u;
  SysTick->VAL  = 0u;
  SCB->ICSR     = SCB_ICSR_PENDSTCLR_Msk;
  NVIC->ICER[0] = 0xFFFFFFFFu;
  NVIC->ICPR[0] = 0xFFFFFFFFu;

  bl_boot_redirect_vector();

  pfnResetHandler = (void (*)(void))pu32AppVector[1];
  __set_MSP(pu32AppVector[0]);
  pfnResetHandler();

  for (;;)
  {
  }
}

uint8_t bl_boot_try_run_app(void)
{
  if (bl_boot_should_jump() == 0u)
    return 0u;

  bl_boot_jump_app();
  return 1u;
}

void bl_boot_on_stay(void)
{
  if (s_u8DfuEntryFromApp == 0u)
    return;

  diag_var_set_session(DIAG_SESSION_PROGRAMMING);
  diag_security_lock();
  diag_timer_refresh_s3();
  bl_boot_clear_dfu_magic();

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("BOOT: DFU entry, prog session\r\n");
#endif
}

void bl_boot_reset_system(void)
{
  volatile uint32_t u32Delay;

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("BOOT: system reset\r\n");
#endif

  for (u32Delay = 0u; u32Delay < BL_RESET_DELAY_LOOPS; u32Delay++)
  {
  }

  NVIC_SystemReset();

  for (;;)
  {
  }
}
