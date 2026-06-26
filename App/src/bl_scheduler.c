#include "bl_scheduler.h"
#include "lin_var.h"
#include "diag_timer.h"

void bl_run_forever(void)
{
  while (1)
  {
    lin_var_poll();
    diag_timer_task();
  }
}
