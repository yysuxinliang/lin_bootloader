/**
 * @file diag_dispatch_boot.h
 * @brief Boot UDS SID dispatcher API.
 *
 * App builds use diag_dispatch_app.h instead (selected in tp_service_id_process).
 * Gate matrix: diag_sid_gates.h
 */

#ifndef DIAG_DISPATCH_BOOT_H
#define DIAG_DISPATCH_BOOT_H

#include "tp_core.h"

void diag_dispatch_boot_process(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                uint8_t u8Sid,
                                void *pvData,
                                uint32_t u32Length);

#endif /* DIAG_DISPATCH_BOOT_H */
