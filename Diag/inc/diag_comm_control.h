#ifndef DIAG_COMM_CONTROL_H
#define DIAG_COMM_CONTROL_H

#include <stdint.h>
#include "tp_core.h"

void diag_communication_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_COMM_CONTROL_H */
