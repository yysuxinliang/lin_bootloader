#ifndef DIAG_DOWNLOAD_H
#define DIAG_DOWNLOAD_H

#include <stdint.h>
#include "tp_core.h"

void     diag_request_download(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
void     diag_transfer_exit(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);

uint8_t  diag_download_is_active(void);
uint8_t  diag_download_is_xfer_complete(void);
/** 1 after successful 37 this programming cycle (sticky across DFFF reset). */
uint8_t  diag_download_has_image(void);
/** Clear sticky image flag (erase / leave programming). */
void     diag_download_clear_image(void);
uint32_t diag_download_get_bytes_written(void);
void     diag_download_reset(void);
void     diag_download_crc_feed(uint32_t u32Addr, uint32_t u32Len);
uint8_t  diag_download_crc_verify(uint32_t u32Expected);
/** 1 after successful DFFF this programming cycle (sticky across reset_all). */
uint8_t  diag_download_is_crc_ok(void);
/** After 76 sent for a block — allows same BSC retransmit to 76-only. */
void     diag_download_note_block_ok(uint8_t u8Block);
/** Latch xfer chain failed (e.g. sync 36 GPF from iap_task). */
void     diag_download_mark_xfer_failed(void);

#endif /* DIAG_DOWNLOAD_H */
