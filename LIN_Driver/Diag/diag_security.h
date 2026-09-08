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

/** Sync fail counters to Flash NVM before NVIC reset. */
void     diag_security_prepare_reset(void);

/** Pending 78 + sync NVM (page 116): fail-key NRC or unlock clear, then async lockout save. */
void     diag_sec_nvm_task(void);

/** 1 if Level1 unlocked (IAP / 31 / 34…). */
uint8_t  diag_security_is_unlocked(void);

/** 1 if security level 1 or 3 is unlocked. */
uint8_t  diag_security_is_level_unlocked(uint8_t u8Level);

/** Retained fail count for level (0..3); BL_DIAG_SEC_LEVEL_1 or _3. */
uint8_t  diag_security_get_fail_count(uint8_t u8Level);

void     diag_security_access(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                              uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_SECURITY_H */
