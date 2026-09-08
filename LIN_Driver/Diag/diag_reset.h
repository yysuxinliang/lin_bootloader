#ifndef DIAG_RESET_H
#define DIAG_RESET_H

#include "tp_core.h"
#include <stdint.h>

void diag_ecu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_reset_task(void);

/** App 11 01 / shared: write DFU magic and arm delayed reset. */
void diag_reset_schedule(void);

/** App 10 02: same DFU magic + delayed reset (enter Boot Programming). */
void diag_dfu_schedule_programming(void);

/** 1 while delayed reset is armed (App: after one-shot 78/51 until reboot). */
uint8_t diag_reset_is_pending(void);

#endif /* DIAG_RESET_H */
