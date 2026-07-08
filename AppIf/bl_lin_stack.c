/**
 * @file bl_lin_stack.c
 * @brief App-facing init/task wrapper for diagnostic LIN (3C/3D)
 */

#include "bl_lin_stack.h"
#include "bl_board.h"
#include "bl_timer.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "diag_var.h"
#include "lin_var.h"

void bl_lin_stack_init(void)
{
  bl_board_init();
  bl_timer_init();
  diag_init();
  lin_var_init();
}

void bl_lin_stack_task(void)
{
  lin_var_poll();
  diag_timer_task();
}

uint8_t bl_lin_stack_get_session(void)
{
  return diag_var_get_session();
}
