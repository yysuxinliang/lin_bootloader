#ifndef DIAG_RESET_H
#define DIAG_RESET_H

#include "tp_core.h"

void diag_ecu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_RESET_H */
