#include "bl_startup.h"
#include "bl_board.h"
#include "bl_timer.h"
#include "bl_flash.h"
#include "iap_core.h"
#include "diag_runtime.h"
#include "lin_var.h"

void bl_startup_init(void)
{
  bl_board_init();
  bl_timer_init();
  bl_flash_init();
  iap_init();
  diag_init();
  lin_var_init();
}
