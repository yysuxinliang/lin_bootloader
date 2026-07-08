/**
 * @file diag_did_data.c
 * @brief SGMW DID RAM defaults; F184 writable after 0x27 unlock (via WDBI)
 */

#include "diag_did_data.h"
#include "diag_var.h"
#include "bl_build.h"
#include "bl_system.h"
#include <string.h>

typedef struct DIAG_S_DID_RAM_STRU_
{
  uint8_t au8F180[DIAG_DID_F180_LEN];
  uint8_t au8F184[DIAG_DID_F184_LEN];
  uint8_t au8F18A[DIAG_DID_F18A_LEN];
  uint8_t au8F17A[DIAG_DID_F17A_LEN];
  uint8_t au8F190[DIAG_DID_F190_LEN];
  uint8_t au8F193[DIAG_DID_F193_LEN];
  uint8_t au8F195[DIAG_DID_F195_LEN];
  uint8_t au8F1B2[DIAG_DID_F1B2_LEN];
  uint8_t au8F1CB[DIAG_DID_F1CB_LEN];
  uint8_t au8F1C1[DIAG_DID_F1C1_LEN];
  uint8_t au8F189[DIAG_DID_F189_LEN];
  uint8_t au8F0FA[DIAG_DID_F0FA_LEN];
  uint8_t au8F0F1[DIAG_DID_F0F1_LEN];
  uint8_t au8F0F3[DIAG_DID_F0F3_LEN];
} DIAG_S_DID_RAM_STRU;

static DIAG_S_DID_RAM_STRU s_sDid;

typedef struct DIAG_S_DID_DESC_STRU_
{
  uint16_t u16Id;
  uint8_t  u8Len;
  uint8_t  u8Writable;
  uint8_t *pu8Data;
} DIAG_S_DID_DESC_STRU;

static const DIAG_S_DID_DESC_STRU s_astDidTable[] =
{
  { DIAG_DID_ID_F180, DIAG_DID_F180_LEN, 0u, s_sDid.au8F180 },
  { DIAG_DID_ID_F184, DIAG_DID_F184_LEN, 1u, s_sDid.au8F184 },
  { DIAG_DID_ID_F18A, DIAG_DID_F18A_LEN, 0u, s_sDid.au8F18A },
  { DIAG_DID_ID_F17A, DIAG_DID_F17A_LEN, 0u, s_sDid.au8F17A },
  { DIAG_DID_ID_F190, DIAG_DID_F190_LEN, 0u, s_sDid.au8F190 },
  { DIAG_DID_ID_F193, DIAG_DID_F193_LEN, 0u, s_sDid.au8F193 },
  { DIAG_DID_ID_F195, DIAG_DID_F195_LEN, 0u, s_sDid.au8F195 },
  { DIAG_DID_ID_F1B2, DIAG_DID_F1B2_LEN, 0u, s_sDid.au8F1B2 },
  { DIAG_DID_ID_F1CB, DIAG_DID_F1CB_LEN, 0u, s_sDid.au8F1CB },
  { DIAG_DID_ID_F1C1, DIAG_DID_F1C1_LEN, 0u, s_sDid.au8F1C1 },
  { DIAG_DID_ID_F189, DIAG_DID_F189_LEN, 0u, s_sDid.au8F189 },
  { DIAG_DID_ID_F0FA, DIAG_DID_F0FA_LEN, 0u, s_sDid.au8F0FA },
  { DIAG_DID_ID_F0F1, DIAG_DID_F0F1_LEN, 0u, s_sDid.au8F0F1 },
  { DIAG_DID_ID_F0F3, DIAG_DID_F0F3_LEN, 0u, s_sDid.au8F0F3 },
};

#define DIAG_DID_TABLE_COUNT  ((uint8_t)(sizeof(s_astDidTable) / sizeof(s_astDidTable[0])))

static const DIAG_S_DID_DESC_STRU *diag_did_find(uint16_t u16Did)
{
  uint8_t u8I;

  for (u8I = 0u; u8I < DIAG_DID_TABLE_COUNT; u8I++)
  {
    if (s_astDidTable[u8I].u16Id == u16Did)
      return &s_astDidTable[u8I];
  }
  return 0;
}

static void diag_did_fill_padding(uint8_t *pu8Buf, uint8_t u8Len, uint8_t u8Pad)
{
  uint8_t u8I;

  for (u8I = 0u; u8I < u8Len; u8I++)
    pu8Buf[u8I] = u8Pad;
}

void diag_did_init(void)
{
  memset(&s_sDid, 0, sizeof(s_sDid));

  /* F180 BootSoftwareIdentification (12B HEX placeholder) */
  s_sDid.au8F180[0] = 0x42u;
  s_sDid.au8F180[1] = 0x4Fu;
  s_sDid.au8F180[2] = 0x4Fu;
  s_sDid.au8F180[3] = 0x54u;

  /* F184: year/month/day + ASCII pad 0x20 (19B) */
  s_sDid.au8F184[0] = 0x19u;
  s_sDid.au8F184[1] = 0x01u;
  s_sDid.au8F184[2] = 0x01u;
  diag_did_fill_padding(&s_sDid.au8F184[3], (uint8_t)(DIAG_DID_F184_LEN - 3u), 0x20u);

  /* Supplier IDs (ASCII) */
  memcpy(s_sDid.au8F18A, "SUPPLR1", DIAG_DID_F18A_LEN);
  memcpy(s_sDid.au8F17A, "SUPPLR2", DIAG_DID_F17A_LEN);

  /* F190 VIN default all 0x00 (already zero) */

  /* BCD version placeholders */
  s_sDid.au8F193[0] = 0x01u;
  s_sDid.au8F193[1] = 0x00u;
  s_sDid.au8F195[0] = 0x01u;
  s_sDid.au8F195[1] = 0x00u;
  s_sDid.au8F1B2[0] = 0x20u;
  s_sDid.au8F1B2[1] = 0x25u;
  s_sDid.au8F1B2[2] = 0x01u;
  s_sDid.au8F1B2[3] = 0x01u;

  memcpy(s_sDid.au8F1CB, "PN01", DIAG_DID_F1CB_LEN);
  diag_did_fill_padding(s_sDid.au8F1C1, DIAG_DID_F1C1_LEN, 0x20u);
  diag_did_fill_padding(s_sDid.au8F189, DIAG_DID_F189_LEN, 0x20u);
  memcpy(s_sDid.au8F0FA, "SW1", DIAG_DID_F0FA_LEN);

  /* F0F1/F0F3 counters default 0 */
}

uint8_t diag_did_is_writable(uint16_t u16Did)
{
  const DIAG_S_DID_DESC_STRU *psDesc;

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 0u;
  return psDesc->u8Writable;
}

uint8_t diag_did_read(uint16_t u16Did, uint8_t *pu8Buf, uint8_t *pu8Len)
{
  const DIAG_S_DID_DESC_STRU *psDesc;

  if ((pu8Buf == 0) || (pu8Len == 0))
    return 1u;

  if (u16Did == DIAG_DID_ID_F186)
  {
    *pu8Len = DIAG_DID_F186_LEN;
    pu8Buf[0] = diag_var_get_session();
    return 0u;
  }

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 1u;

  *pu8Len = psDesc->u8Len;
  memcpy(pu8Buf, psDesc->pu8Data, psDesc->u8Len);
  return 0u;
}

#if BL_DEBUG_PRINT && BL_DEBUG_DID
static void diag_did_dbg_print(const char *prefix, const uint8_t *pu8Data, uint8_t u8Len)
{
  bl_dbg_print_str(prefix);
  bl_dbg_print_hex(pu8Data, u8Len);
  bl_dbg_print_str("\r\n");
}
#endif

uint8_t diag_did_write(uint16_t u16Did, const uint8_t *pu8Buf, uint8_t u8Len)
{
  const DIAG_S_DID_DESC_STRU *psDesc;

  if (pu8Buf == 0)
    return 1u;

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 1u;
  if (psDesc->u8Writable == 0u)
    return 2u;
  if (u8Len != psDesc->u8Len)
    return 3u;

  memcpy(psDesc->pu8Data, pu8Buf, psDesc->u8Len);

#if BL_DEBUG_PRINT && BL_DEBUG_DID
  if (u16Did == DIAG_DID_ID_F184)
    diag_did_dbg_print("DID: wr F184 ", psDesc->pu8Data, psDesc->u8Len);
#endif

  return 0u;
}
