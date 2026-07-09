#ifndef LIN_VAR_H
#define LIN_VAR_H

#include "bl_build.h"
#include "lin_driver.h"

void lin_var_init(void);
void lin_var_poll(void);
LIN_S_SLAVE_HANDLE_STRU *lin_var_get_slave_handle(void);

#endif /* LIN_VAR_H */
