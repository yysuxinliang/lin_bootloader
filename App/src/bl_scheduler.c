#include "bl_scheduler.h"
#include "lin_var.h"
#include "diag_runtime.h"
#include "diag_reset.h"
#include "diag_did.h"
#include "diag_security.h"
#include "bl_boot.h"
#include "iap_core.h"
#include "diag_did_uds.h"

void bl_run_forever(void)
{
  while (1)
  {
    lin_var_poll();
    iap_task();
    diag_write_data_by_id_task();
    diag_timer_task();
    diag_reset_task();
    diag_did_nvm_task();
    diag_sec_nvm_task();
    bl_boot_jump_task();
  }
}
