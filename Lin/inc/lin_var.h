#ifndef LIN_VAR_H
#define LIN_VAR_H

#include "bl_build.h"
#include "lin_driver.h"

void lin_var_init(void);
void lin_var_poll(void);
LIN_S_SLAVE_HANDLE_STRU *lin_var_get_slave_handle(void);

#if BL_DEBUG_IAP_LITE
uint32_t lin_var_lite_tx3d_empty_count(void);
void     lin_var_lite_reset_erase_stats(void);
#endif

#endif /* LIN_VAR_H */
