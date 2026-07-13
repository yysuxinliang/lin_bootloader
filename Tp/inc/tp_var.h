#ifndef TP_VAR_H
#define TP_VAR_H

#include "tp_core.h"

void tp_var_init(void);
void tp_var_flush_tx(void);
LIN_S_TL_PROCESSOR_STRU *tp_var_get_processor(void);
uint8_t tp_var_tx_fifo_empty(void);

#endif /* TP_VAR_H */
