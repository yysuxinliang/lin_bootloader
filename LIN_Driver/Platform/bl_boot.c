#include "bl_boot.h"
#include "bl_cfg.h"
#include "ecu_memory.h"
#include "bl_flash.h"
#include "diag_cfg.h"
#include "bl_system.h"
#include "diag_runtime.h"
#include "diag_security.h"
#include "tp_var.h"
#include "lin_var.h"
#include "lcm32f039.h"
#include <string.h>

#define BL_BOOT_VECTOR_COPY_SIZE  0xC0u

static uint8_t s_u8DfuEntryFromApp;

/* Last DFU magic word seen in bl_boot_should_jump (watch in debugger). */
volatile uint32_t g_u32DfuMagicSeen;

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
  uint32_t u32Magic;

#if BL_STAY_IN_BOOT
  return 0u;
#else
  u32Magic = *bl_boot_dfu_reg();
  g_u32DfuMagicSeen = u32Magic;

#if BL_DEBUG_DFU_MAGIC
  bl_dbg_print_str("DFU magic=");
  bl_dbg_print_u32_hex(u32Magic);
  bl_dbg_print_str(" expect=");
  bl_dbg_print_u32_hex(BL_DFU_MODE_MAGIC);
  bl_dbg_print_str("\r\n");
#endif

  /*
   * DFU magic MUST be checked before app-valid.
   * Old order: app invalid -> return stay with flag=0, never queue 50 02
   * even when App set magic for 10 02 handoff -> first 3D is all 0xFF.
   */
  if (u32Magic == BL_DFU_MODE_MAGIC)
  {
    s_u8DfuEntryFromApp = 1u;
#if BL_DEBUG_DFU_MAGIC
    bl_dbg_print_str("BOOT stay: magic OK -> on_stay\r\n");
#endif
    return 0u;
  }

  if (bl_boot_check_app_valid() == 0u)
  {
#if BL_DEBUG_DFU_MAGIC
    bl_dbg_print_str("BOOT stay: app invalid\r\n");
#endif
    return 0u;
  }

#if BL_DEBUG_DFU_MAGIC
  bl_dbg_print_str("BOOT jump app: magic miss\r\n");
#endif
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

  /* Fallback: flag may be 0 if older path skipped magic; register still holds it. */
  if (s_u8DfuEntryFromApp == 0u)
  {
    if (*bl_boot_dfu_reg() == BL_DFU_MODE_MAGIC)
      s_u8DfuEntryFromApp = 1u;
    else
    {
#if BL_DEBUG_DFU_MAGIC
      bl_dbg_print_str("on_stay skip: not from app\r\n");
#endif
      return;
    }
  }

  /*
   * App saw 10 02, sent 7F 10 78, set DFU magic and reset.
   * Boot must finish that request: Programming session + 50 02 on first 3D.
   * (Cannot go Default->Prog via a new 10 02 under Boot transition matrix.)
   */
  diag_var_set_session(DIAG_SESSION_PROGRAMMING);
  diag_security_lock();
  diag_timer_refresh_s3();

  psTp = tp_var_get_processor();
  if (psTp != 0)
  {
    diag_send_session_positive(psTp, BL_DIAG_SUBFUNC_PROG_SESSION);
    lin_var_prime_tx3d_from_tp();
#if BL_DEBUG_DFU_MAGIC
    bl_dbg_print_str("on_stay: queued 50 02\r\n");
#endif
  }
#if BL_DEBUG_DFU_MAGIC
  else
    bl_dbg_print_str("on_stay: TP null, no 50\r\n");
#endif

  bl_boot_clear_dfu_magic();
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
