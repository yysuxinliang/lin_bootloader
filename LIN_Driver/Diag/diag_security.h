/**
 * @file diag_security.h
 * @brief UDS 0x27 SecurityAccess (Level1 + Level3)
 */

#ifndef DIAG_SECURITY_H
#define DIAG_SECURITY_H

#include <stdint.h>
#include "tp_core.h"

void     diag_security_init(void);
void     diag_security_lock(void);

/** 1 if Level1 unlocked (IAP / 31 / 34…). */
uint8_t  diag_security_is_unlocked(void);

/** 1 if security level 1 or 3 is unlocked. */
uint8_t  diag_security_is_level_unlocked(uint8_t u8Level);

void     diag_security_access(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                              uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_SECURITY_H */
