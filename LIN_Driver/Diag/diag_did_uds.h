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

#endif /* DIAG_DID_UDS_H */
