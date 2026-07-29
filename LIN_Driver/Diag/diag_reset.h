#ifndef DIAG_RESET_H
#define DIAG_RESET_H

#include "tp_core.h"
#include <stdint.h>

void diag_ecu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_reset_task(void);
void diag_reset_schedule(void);

/** 1 while delayed reset is armed (App: replay 7F 11 78 on empty 3D). */
uint8_t diag_reset_is_pending(void);

#endif /* DIAG_RESET_H */
