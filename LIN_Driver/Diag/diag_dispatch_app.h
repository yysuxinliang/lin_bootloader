/**
 * @file diag_dispatch_app.h
 * @brief App UDS SID dispatcher API.
 *
 * Boot builds use diag_dispatch_boot.h instead (selected in tp_service_id_process).
 * Gate matrix: diag_sid_gates.h
 */

#ifndef DIAG_DISPATCH_APP_H
#define DIAG_DISPATCH_APP_H

#include <stdint.h>
#include "tp_core.h"

void diag_dispatch_app_process(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                               uint8_t u8Sid,
                               void *pvData,
                               uint32_t u32Length);

#endif /* DIAG_DISPATCH_APP_H */
