#ifndef DIAG_PROFILE_APP_H
#define DIAG_PROFILE_APP_H

#include <stdint.h>
#include "tp_core.h"

void diag_profile_app_process(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length);

#endif /* DIAG_PROFILE_APP_H */
