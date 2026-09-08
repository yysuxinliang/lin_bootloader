#include "bl_startup.h"
#include "bl_board.h"
#include "bl_timer.h"
#include "bl_flash.h"
#include "iap_core.h"
#include "diag_runtime.h"
#include "lin_var.h"
#include "bl_cfg.h"

#if BL_IS_BOOT()
void HSI_SetSysClockTo48(void);
#endif

void bl_startup_init(void)
{
#if BL_IS_BOOT()
  HSI_SetSysClockTo48();
#endif
  bl_board_init();
  bl_timer_init();
  bl_flash_init();
  iap_init();
  diag_init();
  lin_var_init();
}
