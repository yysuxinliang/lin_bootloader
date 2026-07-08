/**
 * @file diag_did_data.h
 * @brief SGMW DID RAM storage (Phase1: defaults in RAM, no NVM)
 */

#ifndef DIAG_DID_DATA_H
#define DIAG_DID_DATA_H

#include <stdint.h>

#define DIAG_DID_F180_LEN   12u
#define DIAG_DID_F184_LEN   19u
#define DIAG_DID_F186_LEN   1u
#define DIAG_DID_F18A_LEN   7u
#define DIAG_DID_F17A_LEN   7u
#define DIAG_DID_F190_LEN   17u
#define DIAG_DID_F193_LEN   5u
#define DIAG_DID_F195_LEN   5u
#define DIAG_DID_F1B2_LEN   4u
#define DIAG_DID_F1CB_LEN   4u
#define DIAG_DID_F1C1_LEN   18u
#define DIAG_DID_F189_LEN   16u
#define DIAG_DID_F0FA_LEN   3u
#define DIAG_DID_F0F1_LEN   4u
#define DIAG_DID_F0F3_LEN   4u

#define DIAG_DID_ID_F180    0xF180u
#define DIAG_DID_ID_F184    0xF184u
#define DIAG_DID_ID_F186    0xF186u
#define DIAG_DID_ID_F18A    0xF18Au
#define DIAG_DID_ID_F17A    0xF17Au
#define DIAG_DID_ID_F190    0xF190u
#define DIAG_DID_ID_F193    0xF193u
#define DIAG_DID_ID_F195    0xF195u
#define DIAG_DID_ID_F1B2    0xF1B2u
#define DIAG_DID_ID_F1CB    0xF1CBu
#define DIAG_DID_ID_F1C1    0xF1C1u
#define DIAG_DID_ID_F189    0xF189u
#define DIAG_DID_ID_F0FA    0xF0FAu
#define DIAG_DID_ID_F0F1    0xF0F1u
#define DIAG_DID_ID_F0F3    0xF0F3u

void     diag_did_init(void);
uint8_t  diag_did_read(uint16_t u16Did, uint8_t *pu8Buf, uint8_t *pu8Len);
uint8_t  diag_did_write(uint16_t u16Did, const uint8_t *pu8Buf, uint8_t u8Len);
uint8_t  diag_did_is_writable(uint16_t u16Did);

#endif /* DIAG_DID_DATA_H */
