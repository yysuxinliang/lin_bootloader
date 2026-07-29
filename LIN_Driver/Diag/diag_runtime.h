/**
 * @file diag_runtime.h
 * @brief Diag runtime: session state, S3 timer, init, NRC/positive helpers
 *
 * Merged from: diag_var / diag_timer / diag_gen
 */

#ifndef DIAG_RUNTIME_H
#define DIAG_RUNTIME_H

#include <stdint.h>
#include "tp_core.h"

typedef enum DIAG_E_SESSION_ENUM_
{
  DIAG_SESSION_DEFAULT     = 0x01u,
  DIAG_SESSION_PROGRAMMING = 0x02u,
  DIAG_SESSION_EXTENDED    = 0x03u,
} DIAG_E_SESSION_ENUM;

void     diag_init(void);

void     diag_var_init(void);
uint8_t  diag_var_get_session(void);
void     diag_var_set_session(uint8_t u8Session);
uint8_t  diag_var_is_programming_session(void);
uint8_t  diag_var_is_default_session(void);
uint8_t  diag_var_is_extended_session(void);

void     diag_timer_init(void);
void     diag_timer_refresh_s3(void);
void     diag_timer_task(void);

void     diag_send_nrc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, uint8_t u8Nrc);
void     diag_send_pending(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid);
void     diag_send_session_positive(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8SubFunc);

#endif /* DIAG_RUNTIME_H */
