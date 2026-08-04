#include "bl_scheduler.h"
#include "lin_var.h"
#include "diag_runtime.h"
#include "diag_reset.h"
#include "diag_did.h"
#include "bl_flash.h"
#include "iap_core.h"

void bl_run_forever(void)
{
  while (1)
  {
    lin_var_poll();
    bl_flash_poll();
    iap_task();
    diag_timer_task();
    diag_reset_task();
    diag_did_nvm_task();
  }
}
