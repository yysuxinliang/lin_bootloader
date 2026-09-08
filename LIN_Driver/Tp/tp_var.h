#ifndef TP_VAR_H
#define TP_VAR_H

#include "tp_core.h"

void tp_var_init(void);
void tp_var_flush_tx(void);
uint32_t tp_var_tx_write(const void *pvData, uint32_t u32Size, uint8_t u8Force);
uint32_t tp_var_tx_read(void *pvData, uint32_t u32Size);
uint32_t tp_var_tx_peek(void *pvData, uint32_t u32Size);
LIN_S_TL_PROCESSOR_STRU *tp_var_get_processor(void);
uint8_t tp_var_tx_fifo_empty(void);

/** Call when a UDS response is queued into TX FIFO (P2_ECU_max arm). */
void tp_var_on_response_queued(void);
/** Clear age after first 3D has taken a frame within P2_ECU_max. */
void tp_var_clear_tx_age(void);
/** 1 if pending TX older than P2_ECU_max and not yet claimed by 3D. */
uint8_t tp_var_tx_age_expired(void);

#endif /* TP_VAR_H */
