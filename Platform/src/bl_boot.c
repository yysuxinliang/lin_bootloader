#include "bl_boot.h"
#include "bl_memory.h"
#include "bl_flash.h"
#include "bl_diag_cfg.h"
#include "diag_var.h"
#include "diag_timer.h"
#include "diag_security.h"
#include "diag_did.h"
#include "diag_gen.h"
#include "tp_var.h"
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

uint8_t bl_boot_came_from_app(void)
{
  return s_u8DfuEntryFromApp;
}

void bl_boot_on_stay(void)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;

  if (s_u8DfuEntryFromApp == 0u)
    return;

  /*
   * App already replied 7F 10 78 then reset with DFU magic.
   * Queue final 50 02 FIRST so the next 3D poll gets it.
   * Do NOT put Flash work (F0F1) before this — erase can take
   * tens of ms and the host will see empty 3D (all 0xFF).
   */
  diag_var_set_session(DIAG_SESSION_PROGRAMMING);
  diag_security_lock();
  diag_timer_refresh_s3();

  psTp = tp_var_get_processor();
  if (psTp != 0)
    diag_send_session_positive(psTp, BL_DIAG_SUBFUNC_PROG_SESSION);

  bl_boot_clear_dfu_magic();
  diag_did_inc_prog_attempt();
}

void bl_boot_reset_system(void)
{
  volatile uint32_t u32Delay;

  for (u32Delay = 0u; u32Delay < BL_RESET_DELAY_LOOPS; u32Delay++)
  {
  }

  NVIC_SystemReset();

  for (;;)
  {
  }
}
