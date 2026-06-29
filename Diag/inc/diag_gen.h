#ifndef DIAG_GEN_H
#define DIAG_GEN_H

#include "tp_core.h"

void diag_init(void);
void diag_send_nrc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, uint8_t u8Nrc);
void diag_send_pending(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid);
void diag_send_session_positive(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8SubFunc);

#endif /* DIAG_GEN_H */
