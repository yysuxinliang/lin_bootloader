#ifndef BL_LIN_STACK_H
#define BL_LIN_STACK_H

#include <stdint.h>
#include "lin_var.h"

/**
 * App diagnostic LIN stack (3C/3D only).
 * Call bl_lin_stack_init() once at startup; bl_lin_stack_task() periodically.
 */
void bl_lin_stack_init(void);
void bl_lin_stack_task(void);
uint8_t bl_lin_stack_get_session(void);

#endif /* BL_LIN_STACK_H */
