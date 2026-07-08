/**
 * @file diag_wdbi.h
 * @brief UDS 0x2E WriteDataByIdentifier
 */

#ifndef DIAG_WDBI_H
#define DIAG_WDBI_H

#include "tp_core.h"

void diag_write_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_WDBI_H */
