#ifndef TP_VAR_H
#define TP_VAR_H

#include "bl_build.h"
#include "tp_core.h"

void tp_var_init(void);
LIN_S_TL_PROCESSOR_STRU *tp_var_get_processor(void);
uint8_t tp_var_tx_fifo_empty(void);

#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
uint8_t tp_var_debug_pdu_active(void);
uint8_t tp_var_debug_pdu_seq(void);
#endif

#endif /* TP_VAR_H */
