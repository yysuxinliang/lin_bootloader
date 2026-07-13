#ifndef DIAG_DOWNLOAD_H
#define DIAG_DOWNLOAD_H

#include <stdint.h>
#include "tp_core.h"

void     diag_request_download(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_exit(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

uint8_t  diag_download_is_active(void);
uint8_t  diag_download_is_xfer_complete(void);
uint32_t diag_download_get_bytes_written(void);
void     diag_download_reset(void);
void     diag_download_crc_feed(uint32_t u32Addr, uint32_t u32Len);
uint8_t  diag_download_crc_verify(uint32_t u32Expected);

#endif /* DIAG_DOWNLOAD_H */
