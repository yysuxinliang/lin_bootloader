#ifndef DIAG_DOWNLOAD_H
#define DIAG_DOWNLOAD_H

#include "tp_core.h"

void     diag_request_download(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_exit(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
uint8_t  diag_download_is_active(void);

#endif /* DIAG_DOWNLOAD_H */
