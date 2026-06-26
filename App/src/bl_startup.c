#include "bl_startup.h"
#include "bl_board.h"
#include "bl_timer.h"
#include "diag_gen.h"
#include "lin_var.h"

void bl_startup_init(void)
{
  bl_board_init();
  bl_timer_init();
  diag_init();
  lin_var_init();
}
