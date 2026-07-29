/**
 * @file lin_diag_stack.h
 * @brief App/Boot-facing diagnostic LIN stack facade (0x3C/0x3D).
 *
 * Diagnostic LIN stack facade (0x3C/0x3D), shared App entry.
 */

#ifndef LIN_DIAG_STACK_H
#define LIN_DIAG_STACK_H

#include <stdint.h>
#include "lin_var.h"

/**
 * Diagnostic LIN stack (3C/3D).
 * Call lin_diag_stack_init() once at startup; lin_diag_stack_task() periodically.
 */
void lin_diag_stack_init(void);
void lin_diag_stack_task(void);
uint8_t lin_diag_stack_get_session(void);

#endif /* LIN_DIAG_STACK_H */
