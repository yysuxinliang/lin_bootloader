/**
 * @file lin_diag_stack.c
 * @brief Init/task wrapper for diagnostic LIN (3C/3D)
 *
 * Formerly bl_lin_stack.c
 */

#include "lin_diag_stack.h"
#include "bl_board.h"
#include "bl_timer.h"
#include "diag_runtime.h"
#include "diag_reset.h"
#include "lin_var.h"

void lin_diag_stack_init(void)
{
  bl_board_init();
  bl_timer_init();
  diag_init();
  lin_var_init();
  lin_var_start();
}

void lin_diag_stack_task(void)
{
  lin_var_poll();
  diag_timer_task();
  diag_reset_task();
}

uint8_t lin_diag_stack_get_session(void)
{
  return diag_var_get_session();
}
