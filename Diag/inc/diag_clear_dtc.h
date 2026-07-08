#ifndef DIAG_CLEAR_DTC_H
#define DIAG_CLEAR_DTC_H

#include <stdint.h>
#include "tp_core.h"

void diag_clear_dtc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_CLEAR_DTC_H */
