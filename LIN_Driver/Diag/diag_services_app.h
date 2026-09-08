/**
 * @file diag_services_app.h
 * @brief App-oriented UDS services: 0x14 / 0x19 / 0x28 / 0x2F / 0x3E / 0x85
 *
 * Merged from: diag_clear_dtc / diag_rdti / diag_comm_control /
 *              diag_tester / diag_dtc_setting
 */

#ifndef DIAG_SERVICES_APP_H
#define DIAG_SERVICES_APP_H

#include "tp_core.h"

void diag_clear_dtc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_read_dtc_info(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_communication_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_tester_present(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_control_dtc_setting(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_io_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_SERVICES_APP_H */
