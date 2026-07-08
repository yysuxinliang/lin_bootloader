/**
 * @file diag_rdbi.h
 * @brief UDS 0x22 ReadDataByIdentifier
 */

#ifndef DIAG_RDBI_H
#define DIAG_RDBI_H

#include "tp_core.h"

void diag_read_data_by_id(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

#endif /* DIAG_RDBI_H */
