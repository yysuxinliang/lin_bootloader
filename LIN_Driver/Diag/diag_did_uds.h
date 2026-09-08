/**
 * @file diag_did_uds.h
 * @brief UDS 0x22 ReadDataByIdentifier / 0x2E WriteDataByIdentifier
 *
 * Merged from: diag_rdbi / diag_wdbi
 */

#ifndef DIAG_DID_UDS_H
#define DIAG_DID_UDS_H

#include "tp_core.h"

void diag_read_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void diag_write_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
/** After 7F 2E 78 TX: sync NVM erase/program, then 6E (or NRC). Call from main loop. */
void diag_write_data_by_id_task(void);
uint8_t diag_wdbi_is_busy(void);

#endif /* DIAG_DID_UDS_H */
