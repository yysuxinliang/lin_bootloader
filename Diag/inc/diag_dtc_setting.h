#ifndef DIAG_DTC_SETTING_H
#define DIAG_DTC_SETTING_H

#include <stdint.h>
#include "tp_core.h"

void diag_control_dtc_setting(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_DTC_SETTING_H */
