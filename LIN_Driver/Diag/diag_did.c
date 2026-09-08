/**
 * @file diag_did.c
 * @brief DID RAM mirror + Flash NVM @ BL_DID_NVM_PAGE_ADDR (page 117).
 *
 * Image: Header(8) + Payload + CRC32(4).
 * Boot: first-boot factory write + 2E persist (L3).
 * App:  load NVM for 0x22; 0x2E persist when Level1 unlocked (see diag_wdbi).
 *        F1C1/F195 synced from build macros after OTA (diag_did_migrate_sw_version).
 */

#include "diag_did.h"
#include "bl_did_nvm_cfg.h"
#include "ecu_memory.h"
#include "bl_crc.h"
#include "bl_flash.h"
#include "diag_runtime.h"
#include "iap_core.h"
#if BL_IS_APP()
#include "lin_app_if.h"
#endif
#include <string.h>

/* -------------------------------------------------------------------------- */
/* NVM image                                                                  */
/* -------------------------------------------------------------------------- */

typedef struct DIAG_S_DID_NVM_PAYLOAD_STRU_
{
  uint8_t au8F180[DIAG_DID_F180_LEN];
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
  uint8_t au8F184[DIAG_DID_F184_LEN];
} DIAG_S_DID_NVM_PAYLOAD_STRU;

typedef struct DIAG_S_DID_NVM_HDR_STRU_
{
  uint32_t u32Magic;
  uint32_t u32Reserved;
} DIAG_S_DID_NVM_HDR_STRU;

typedef struct DIAG_S_DID_NVM_IMAGE_STRU_
{
  DIAG_S_DID_NVM_HDR_STRU     sHdr;
  DIAG_S_DID_NVM_PAYLOAD_STRU sPay;
  uint32_t                    u32Crc32;
} DIAG_S_DID_NVM_IMAGE_STRU;

static DIAG_S_DID_NVM_IMAGE_STRU s_sNvmImage;
#if BL_IS_BOOT()
static uint8_t s_u8NvmSavePending;
#endif

/* -------------------------------------------------------------------------- */
/* RAM mirror + DID table                                                     */
/* -------------------------------------------------------------------------- */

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
  { DIAG_DID_ID_F190, DIAG_DID_F190_LEN, 1u, s_sDid.au8F190 },
  { DIAG_DID_ID_F193, DIAG_DID_F193_LEN, 0u, s_sDid.au8F193 },
  { DIAG_DID_ID_F195, DIAG_DID_F195_LEN, 0u, s_sDid.au8F195 },
  { DIAG_DID_ID_F1B2, DIAG_DID_F1B2_LEN, 1u, s_sDid.au8F1B2 },
  { DIAG_DID_ID_F1CB, DIAG_DID_F1CB_LEN, 0u, s_sDid.au8F1CB },
  { DIAG_DID_ID_F1C1, DIAG_DID_F1C1_LEN, 0u, s_sDid.au8F1C1 },
  { DIAG_DID_ID_F189, DIAG_DID_F189_LEN, 0u, s_sDid.au8F189 },
  { DIAG_DID_ID_F0FA, DIAG_DID_F0FA_LEN, 0u, s_sDid.au8F0FA },
  { DIAG_DID_ID_F0F1, DIAG_DID_F0F1_LEN, 0u, s_sDid.au8F0F1 },
  { DIAG_DID_ID_F0F3, DIAG_DID_F0F3_LEN, 0u, s_sDid.au8F0F3 },
};

#define DIAG_DID_TABLE_COUNT  ((uint8_t)(sizeof(s_astDidTable) / sizeof(s_astDidTable[0])))

static const uint8_t s_au8FactoryF180[DIAG_DID_F180_LEN] = BL_DID_FACTORY_F180;
static const uint8_t s_au8BuildF195[DIAG_DID_F195_LEN]   = BL_DID_BUILD_F195;

/* -------------------------------------------------------------------------- */
/* Helpers                                                                    */
/* -------------------------------------------------------------------------- */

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

static void diag_did_fill_pad(uint8_t *pu8Buf, uint8_t u8Len, uint8_t u8Pad)
{
  uint8_t u8I;

  for (u8I = 0u; u8I < u8Len; u8I++)
    pu8Buf[u8I] = u8Pad;
}

static void diag_did_copy_ascii(uint8_t *pu8Dst, uint8_t u8Len, const char *pszSrc, uint8_t u8Pad)
{
  uint8_t u8I;
  uint8_t u8Copy = 0u;

  if (pszSrc != 0)
  {
    while ((pszSrc[u8Copy] != '\0') && (u8Copy < u8Len))
    {
      pu8Dst[u8Copy] = (uint8_t)pszSrc[u8Copy];
      u8Copy++;
    }
  }
  for (u8I = u8Copy; u8I < u8Len; u8I++)
    pu8Dst[u8I] = u8Pad;
}

static uint32_t diag_did_crc_calc(const DIAG_S_DID_NVM_IMAGE_STRU *psImg)
{
  bl_crc32_reset();
  bl_crc32_feed((const uint8_t *)&psImg->sHdr, (uint32_t)sizeof(psImg->sHdr));
  bl_crc32_feed((const uint8_t *)&psImg->sPay, (uint32_t)sizeof(psImg->sPay));
  return bl_crc32_get();
}

static uint8_t diag_did_image_valid(const DIAG_S_DID_NVM_IMAGE_STRU *psImg)
{
  if (psImg->sHdr.u32Magic != DIAG_DID_NVM_MAGIC)
    return 0u;
  return (diag_did_crc_calc(psImg) == psImg->u32Crc32) ? 1u : 0u;
}

static void diag_did_factory_defaults(DIAG_S_DID_NVM_PAYLOAD_STRU *psPay)
{
  static const uint8_t s_au8DefaultF1B2[DIAG_DID_F1B2_LEN] = BL_DID_DEFAULT_F1B2;
  static const uint8_t s_au8FactoryF1CB[DIAG_DID_F1CB_LEN] = BL_DID_FACTORY_F1CB;
  static const uint8_t s_au8DefaultF0F1[DIAG_DID_F0F1_LEN] = BL_DID_DEFAULT_F0F1;
  static const uint8_t s_au8DefaultF0F3[DIAG_DID_F0F3_LEN] = BL_DID_DEFAULT_F0F3;

  memset(psPay, 0, sizeof(*psPay));

  /* HEX */
  memcpy(psPay->au8F180, s_au8FactoryF180, DIAG_DID_F180_LEN);

  /* ASCII (pad unused with 0x30; F184 tail keeps 0x20) */
  diag_did_copy_ascii(psPay->au8F18A, DIAG_DID_F18A_LEN, BL_DID_FACTORY_F18A, BL_DID_ASCII_PAD_BYTE);
  diag_did_copy_ascii(psPay->au8F17A, DIAG_DID_F17A_LEN, BL_DID_FACTORY_F17A, BL_DID_ASCII_PAD_BYTE);
  diag_did_fill_pad(psPay->au8F190, DIAG_DID_F190_LEN, BL_DID_ASCII_PAD_BYTE);
  diag_did_copy_ascii(psPay->au8F1C1, DIAG_DID_F1C1_LEN, BL_DID_FACTORY_F1C1, BL_DID_ASCII_PAD_BYTE);
  diag_did_copy_ascii(psPay->au8F189, DIAG_DID_F189_LEN, BL_DID_DEFAULT_F189, BL_DID_ASCII_PAD_BYTE);
  diag_did_copy_ascii(psPay->au8F0FA, DIAG_DID_F0FA_LEN, BL_DID_DEFAULT_F0FA, BL_DID_ASCII_PAD_BYTE);
  psPay->au8F184[0] = BL_DID_DEFAULT_F184_YEAR;
  psPay->au8F184[1] = BL_DID_DEFAULT_F184_MONTH;
  psPay->au8F184[2] = BL_DID_DEFAULT_F184_DAY;
  diag_did_fill_pad(&psPay->au8F184[3], (uint8_t)(DIAG_DID_F184_LEN - 3u), BL_DID_F184_PAD_BYTE);

  /* ASCII version IDs */
  diag_did_copy_ascii(psPay->au8F193, DIAG_DID_F193_LEN, BL_DID_FACTORY_F193, BL_DID_ASCII_PAD_BYTE);
  diag_did_copy_ascii(psPay->au8F195, DIAG_DID_F195_LEN, BL_DID_BUILD_F195, BL_DID_ASCII_PAD_BYTE);

  /* BCD */
  memcpy(psPay->au8F1B2, s_au8DefaultF1B2, DIAG_DID_F1B2_LEN);

  /* USN */
  memcpy(psPay->au8F1CB, s_au8FactoryF1CB, DIAG_DID_F1CB_LEN);
  memcpy(psPay->au8F0F1, s_au8DefaultF0F1, DIAG_DID_F0F1_LEN);
  memcpy(psPay->au8F0F3, s_au8DefaultF0F3, DIAG_DID_F0F3_LEN);
}

static void diag_did_apply_to_ram(void)
{
  const DIAG_S_DID_NVM_PAYLOAD_STRU *psPay = &s_sNvmImage.sPay;

  memcpy(s_sDid.au8F180, psPay->au8F180, DIAG_DID_F180_LEN);
  memcpy(s_sDid.au8F184, psPay->au8F184, DIAG_DID_F184_LEN);
  memcpy(s_sDid.au8F18A, psPay->au8F18A, DIAG_DID_F18A_LEN);
  memcpy(s_sDid.au8F17A, psPay->au8F17A, DIAG_DID_F17A_LEN);
  memcpy(s_sDid.au8F190, psPay->au8F190, DIAG_DID_F190_LEN);
  memcpy(s_sDid.au8F193, psPay->au8F193, DIAG_DID_F193_LEN);
  memcpy(s_sDid.au8F195, psPay->au8F195, DIAG_DID_F195_LEN);
  memcpy(s_sDid.au8F1B2, psPay->au8F1B2, DIAG_DID_F1B2_LEN);
  memcpy(s_sDid.au8F1CB, psPay->au8F1CB, DIAG_DID_F1CB_LEN);
  memcpy(s_sDid.au8F1C1, psPay->au8F1C1, DIAG_DID_F1C1_LEN);
  memcpy(s_sDid.au8F189, psPay->au8F189, DIAG_DID_F189_LEN);
  memcpy(s_sDid.au8F0FA, psPay->au8F0FA, DIAG_DID_F0FA_LEN);
  memcpy(s_sDid.au8F0F1, psPay->au8F0F1, DIAG_DID_F0F1_LEN);
  memcpy(s_sDid.au8F0F3, psPay->au8F0F3, DIAG_DID_F0F3_LEN);
}

static void diag_did_prepare_hdr(void)
{
  s_sNvmImage.sHdr.u32Magic    = DIAG_DID_NVM_MAGIC;
  s_sNvmImage.sHdr.u32Reserved = 0u;
}

static uint8_t diag_did_flash_save(void)
{
  uint8_t u8Err;

  if (iap_is_busy() != 0u)
    return 1u;

  diag_did_prepare_hdr();
  s_sNvmImage.u32Crc32 = diag_did_crc_calc(&s_sNvmImage);

  u8Err = bl_flash_erase_page(BL_DID_NVM_PAGE_ADDR);
  if (u8Err != 0u)
    return u8Err;

  return bl_flash_program(BL_DID_NVM_PAGE_ADDR,
                          (const uint8_t *)&s_sNvmImage,
                          (uint32_t)sizeof(s_sNvmImage));
}

/**
 * After OTA / new App boot: if NVM F1C1 or F195 differs from this build, update page 117.
 * Does not touch F184/F190/F1B2 or other persisted fields.
 */
static void diag_did_migrate_sw_version(void)
{
  DIAG_S_DID_NVM_PAYLOAD_STRU *psPay = &s_sNvmImage.sPay;
  uint8_t u8Changed = 0u;

  if (memcmp(psPay->au8F1C1, BL_DID_FACTORY_F1C1, DIAG_DID_F1C1_LEN) != 0)
  {
    memcpy(psPay->au8F1C1, BL_DID_FACTORY_F1C1, DIAG_DID_F1C1_LEN);
    u8Changed = 1u;
  }
  if (memcmp(psPay->au8F195, s_au8BuildF195, DIAG_DID_F195_LEN) != 0)
  {
    memcpy(psPay->au8F195, s_au8BuildF195, DIAG_DID_F195_LEN);
    u8Changed = 1u;
  }

  if (u8Changed != 0u)
    (void)diag_did_flash_save();
}

/** Legacy NVM: factory F190 was all 0x20; migrate to 0x30 without touching written VINs. */
static void diag_did_migrate_f190_pad(void)
{
  DIAG_S_DID_NVM_PAYLOAD_STRU *psPay = &s_sNvmImage.sPay;
  uint8_t u8I;
  uint8_t u8AllSpace = 1u;

  for (u8I = 0u; u8I < DIAG_DID_F190_LEN; u8I++)
  {
    if (psPay->au8F190[u8I] != BL_DID_F184_PAD_BYTE)
    {
      u8AllSpace = 0u;
      break;
    }
  }

  if (u8AllSpace != 0u)
  {
    diag_did_fill_pad(psPay->au8F190, DIAG_DID_F190_LEN, BL_DID_ASCII_PAD_BYTE);
    (void)diag_did_flash_save();
  }
}

static uint8_t *diag_did_get_field_ptr(uint16_t u16Did)
{
  const DIAG_S_DID_DESC_STRU *psDesc;

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 0;
  return psDesc->pu8Data;
}

static uint8_t diag_did_persist_did(uint16_t u16Did)
{
  DIAG_S_DID_NVM_PAYLOAD_STRU *psPay;
  uint8_t u8Err;
  uint8_t *pu8Field;

  psPay    = &s_sNvmImage.sPay;
  pu8Field = diag_did_get_field_ptr(u16Did);
  if (pu8Field == 0)
    return 2u;

  switch (u16Did)
  {
    case DIAG_DID_ID_F184:
      memcpy(psPay->au8F184, pu8Field, DIAG_DID_F184_LEN);
      break;
    case DIAG_DID_ID_F190:
      memcpy(psPay->au8F190, pu8Field, DIAG_DID_F190_LEN);
      break;
    case DIAG_DID_ID_F1B2:
      memcpy(psPay->au8F1B2, pu8Field, DIAG_DID_F1B2_LEN);
      break;
    case DIAG_DID_ID_F0F1:
      memcpy(psPay->au8F0F1, pu8Field, DIAG_DID_F0F1_LEN);
      break;
    case DIAG_DID_ID_F0F3:
      memcpy(psPay->au8F0F3, pu8Field, DIAG_DID_F0F3_LEN);
      break;
    default:
      return 2u;
  }

  u8Err = diag_did_flash_save();
  return (u8Err != 0u) ? 1u : 0u;
}

/* -------------------------------------------------------------------------- */
/* Public API                                                                 */
/* -------------------------------------------------------------------------- */

void diag_did_init(void)
{
  const DIAG_S_DID_NVM_IMAGE_STRU *psFlash;

  memset(&s_sDid, 0, sizeof(s_sDid));

  psFlash = (const DIAG_S_DID_NVM_IMAGE_STRU *)BL_DID_NVM_PAGE_ADDR;
  if (diag_did_image_valid(psFlash) != 0u)
  {
    memcpy(&s_sNvmImage, psFlash, sizeof(s_sNvmImage));
  }
  else
  {
    diag_did_factory_defaults(&s_sNvmImage.sPay);
#if BL_IS_BOOT()
    (void)diag_did_flash_save();
#endif
  }

  diag_did_migrate_sw_version();
  diag_did_migrate_f190_pad();
  diag_did_apply_to_ram();
}

uint8_t diag_did_is_writable(uint16_t u16Did)
{
  const DIAG_S_DID_DESC_STRU *psDesc;

#if BL_IS_APP()
  if (u16Did == DIAG_DID_ID_F201)
    return lin_app_on_2e_f201_is_writable();
#endif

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

#if BL_IS_APP()
  if (u16Did == DIAG_DID_ID_F201)
    return lin_app_on_22_f201_read(pu8Buf, pu8Len);
#endif

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 1u;

  *pu8Len = psDesc->u8Len;
  memcpy(pu8Buf, psDesc->pu8Data, psDesc->u8Len);
  return 0u;
}

uint8_t diag_did_write(uint16_t u16Did, const uint8_t *pu8Buf, uint8_t u8Len)
{
  const DIAG_S_DID_DESC_STRU *psDesc;
  uint8_t u8Err;

  if (pu8Buf == 0)
    return 1u;

#if BL_IS_APP()
  if (u16Did == DIAG_DID_ID_F201)
  {
    if (lin_app_on_2e_f201_is_writable() == 0u)
      return 2u;
    if (u8Len != DIAG_DID_F201_LEN)
      return 3u;
    return lin_app_on_2e_f201_write(pu8Buf, u8Len);
  }
#endif

  psDesc = diag_did_find(u16Did);
  if (psDesc == 0)
    return 1u;
  if (psDesc->u8Writable == 0u)
    return 2u;
  if (u8Len != psDesc->u8Len)
    return 3u;

  memcpy(psDesc->pu8Data, pu8Buf, psDesc->u8Len);

  u8Err = diag_did_persist_did(u16Did);
  if (u8Err != 0u)
    return 4u;

#if BL_IS_BOOT()
  /* F0F1: count one programming attempt when fingerprint is written in Prog session. */
  if ((u16Did == DIAG_DID_ID_F184) &&
      (diag_var_is_programming_session() != 0u))
  {
    diag_did_inc_prog_attempt();
  }
#endif

  return 0u;
}

#if BL_IS_BOOT()
void diag_did_inc_prog_attempt(void)
{
  uint32_t u32Cnt;

  u32Cnt = ((uint32_t)s_sDid.au8F0F1[0] << 24) |
           ((uint32_t)s_sDid.au8F0F1[1] << 16) |
           ((uint32_t)s_sDid.au8F0F1[2] << 8) |
           (uint32_t)s_sDid.au8F0F1[3];

  if (u32Cnt < 0xFFFFFFFFu)
    u32Cnt++;

  s_sDid.au8F0F1[0] = (uint8_t)((u32Cnt >> 24) & 0xFFu);
  s_sDid.au8F0F1[1] = (uint8_t)((u32Cnt >> 16) & 0xFFu);
  s_sDid.au8F0F1[2] = (uint8_t)((u32Cnt >> 8) & 0xFFu);
  s_sDid.au8F0F1[3] = (uint8_t)(u32Cnt & 0xFFu);
  memcpy(s_sNvmImage.sPay.au8F0F1, s_sDid.au8F0F1, DIAG_DID_F0F1_LEN);

  s_u8NvmSavePending = 1u;
}

void diag_did_inc_dep_check_ok(void)
{
  uint32_t u32Cnt;

  u32Cnt = ((uint32_t)s_sDid.au8F0F3[0] << 24) |
           ((uint32_t)s_sDid.au8F0F3[1] << 16) |
           ((uint32_t)s_sDid.au8F0F3[2] << 8) |
           (uint32_t)s_sDid.au8F0F3[3];

  if (u32Cnt < 0xFFFFFFFFu)
    u32Cnt++;

  s_sDid.au8F0F3[0] = (uint8_t)((u32Cnt >> 24) & 0xFFu);
  s_sDid.au8F0F3[1] = (uint8_t)((u32Cnt >> 16) & 0xFFu);
  s_sDid.au8F0F3[2] = (uint8_t)((u32Cnt >> 8) & 0xFFu);
  s_sDid.au8F0F3[3] = (uint8_t)(u32Cnt & 0xFFu);
  memcpy(s_sNvmImage.sPay.au8F0F3, s_sDid.au8F0F3, DIAG_DID_F0F3_LEN);

  s_u8NvmSavePending = 1u;
}

void diag_did_nvm_task(void)
{
  if (s_u8NvmSavePending == 0u)
    return;
  if (iap_is_busy() != 0u)
    return;

  if (diag_did_flash_save() == 0u)
    s_u8NvmSavePending = 0u;
}
#endif
