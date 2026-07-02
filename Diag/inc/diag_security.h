/**
 * @file diag_security.h
 * @brief UDS 0x27 SecurityAccess
 */

#ifndef DIAG_SECURITY_H
#define DIAG_SECURITY_H

#include "tp_core.h"

void     diag_security_init(void);
void     diag_security_lock(void);
uint8_t  diag_security_is_unlocked(void);
void     diag_security_access(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                              uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_SECURITY_H */
