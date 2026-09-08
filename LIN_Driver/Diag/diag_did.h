/**
 * @file diag_did.h
 * @brief DID RAM mirror + Flash NVM (page 117 @ 0x0800EA00).
 *
 * All DIDs: UDS 0x22 read.
 * Writable (0x2E): F184 / F190 / F1B2 (Boot: F184 Ext|Prog+L3, others Prog+L3; App Ext+L1).
 *
 * Lengths / storage types:
 *   F180 12B HEX | F184 19B ASCII | F186 1B HEX (session, RAM only)
 *   F18A/F17A 7B ASCII | F190 17B ASCII | F193/F195 5B ASCII
 *   F1B2 4B BCD | F1CB 4B USN | F1C1 18B ASCII
 *   F189 15B ASCII | F0FA 9B ASCII | F0F1/F0F3 4B USN
 *   F201 22B BE uint16[11] App calib (OV/UV/OT) — via lin_app_on_*_f201_*
 */

#ifndef DIAG_DID_H
#define DIAG_DID_H

#include <stdint.h>
#include "bl_cfg.h"

#define DIAG_DID_F180_LEN   12u   /* HEX */
#define DIAG_DID_F184_LEN   19u   /* ASCII */
#define DIAG_DID_F186_LEN   1u    /* HEX, runtime session */
#define DIAG_DID_F18A_LEN   7u    /* ASCII */
#define DIAG_DID_F17A_LEN   7u    /* ASCII */
#define DIAG_DID_F190_LEN   17u   /* ASCII */
#define DIAG_DID_F193_LEN   5u    /* ASCII */
#define DIAG_DID_F195_LEN   5u    /* ASCII */
#define DIAG_DID_F1B2_LEN   4u    /* BCD */
#define DIAG_DID_F1CB_LEN   4u    /* USN */
#define DIAG_DID_F1C1_LEN   18u   /* ASCII */
#define DIAG_DID_F189_LEN   15u   /* ASCII */
#define DIAG_DID_F0FA_LEN   9u    /* ASCII */
#define DIAG_DID_F0F1_LEN   4u    /* USN */
#define DIAG_DID_F0F3_LEN   4u    /* USN */
#define DIAG_DID_F201_LEN   22u   /* App calib: 11 x uint16 BE */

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
#define DIAG_DID_ID_F201    0xF201u

#define DIAG_DID_NVM_MAGIC  0x44494430u  /* "DID0" */

void     diag_did_init(void);
uint8_t  diag_did_read(uint16_t u16Did, uint8_t *pu8Buf, uint8_t *pu8Len);
uint8_t  diag_did_is_writable(uint16_t u16Did);
uint8_t  diag_did_write(uint16_t u16Did, const uint8_t *pu8Buf, uint8_t u8Len);

#if BL_IS_BOOT()
/** F0F1 programming-attempt +1 in RAM; NVM save pending (Boot: after 2E F184 in Prog). */
void     diag_did_inc_prog_attempt(void);
/** F0F3 dependency-check success +1 in RAM; mark NVM save pending. */
void     diag_did_inc_dep_check_ok(void);
/** Main-loop: when Flash idle, persist pending DID NVM (e.g. F0F1/F0F3). */
void     diag_did_nvm_task(void);
#endif

#endif /* DIAG_DID_H */
