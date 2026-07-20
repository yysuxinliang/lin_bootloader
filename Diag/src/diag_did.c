/**
 * @file diag_did.c
 * @brief DID RAM mirror + Flash NVM @ BL_DID_NVM_PAGE_ADDR (page 117).
 *
 * Image: Header(8) + Payload + CRC32(4).
 * Boot: first-boot factory write, 2E persist, F0F1/F0F3 update.
 * App:  load NVM to RAM for 0x22 read only (no Flash write).
 */

#include "diag_did.h"
#include "bl_did_nvm_cfg.h"
#include "bl_memory.h"
#include "bl_crc.h"
#include "diag_var.h"
#include <string.h>

#if BL_IS_BOOT()
#include "bl_flash.h"
#endif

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
static const uint8_t s_au8FactoryF193[DIAG_DID_F193_LEN] = BL_DID_FACTORY_F193;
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

static uint32_t diag_did_be32_read(const uint8_t au8Buf[4])
{
  return ((uint32_t)au8Buf[0] << 24) |
         ((uint32_t)au8Buf[1] << 16) |
         ((uint32_t)au8Buf[2] << 8) |
         (uint32_t)au8Buf[3];
}

static void diag_did_be32_write(uint8_t au8Buf[4], uint32_t u32Val)
{
  au8Buf[0] = (uint8_t)((u32Val >> 24) & 0xFFu);
  au8Buf[1] = (uint8_t)((u32Val >> 16) & 0xFFu);
  au8Buf[2] = (uint8_t)((u32Val >> 8) & 0xFFu);
  au8Buf[3] = (uint8_t)(u32Val & 0xFFu);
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

  memset(psPay, 0, sizeof(*psPay));
  memcpy(psPay->au8F180, s_au8FactoryF180, DIAG_DID_F180_LEN);
  memcpy(psPay->au8F18A, BL_DID_FACTORY_F18A, DIAG_DID_F18A_LEN);
  memcpy(psPay->au8F17A, BL_DID_FACTORY_F17A, DIAG_DID_F17A_LEN);
  memcpy(psPay->au8F193, s_au8FactoryF193, DIAG_DID_F193_LEN);
  memcpy(psPay->au8F195, s_au8BuildF195, DIAG_DID_F195_LEN);
  memcpy(psPay->au8F1B2, s_au8DefaultF1B2, DIAG_DID_F1B2_LEN);
  memcpy(psPay->au8F1CB, BL_DID_FACTORY_F1CB, DIAG_DID_F1CB_LEN);
  memcpy(psPay->au8F1C1, BL_DID_FACTORY_F1C1, DIAG_DID_F1C1_LEN);
  diag_did_fill_pad(psPay->au8F189, DIAG_DID_F189_LEN, BL_DID_DEFAULT_F189_PAD);
  memcpy(psPay->au8F0FA, BL_DID_DEFAULT_F0FA, DIAG_DID_F0FA_LEN);
  psPay->au8F184[0] = BL_DID_DEFAULT_F184_YEAR;
  psPay->au8F184[1] = BL_DID_DEFAULT_F184_MONTH;
  psPay->au8F184[2] = BL_DID_DEFAULT_F184_DAY;
  diag_did_fill_pad(&psPay->au8F184[3], (uint8_t)(DIAG_DID_F184_LEN - 3u), 0x20u);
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

#if BL_IS_BOOT()

static void diag_did_prepare_hdr(void)
{
  s_sNvmImage.sHdr.u32Magic    = DIAG_DID_NVM_MAGIC;
  s_sNvmImage.sHdr.u32Reserved = 0u;
}

static uint8_t diag_did_flash_save(void)
{
  uint8_t u8Err;

  if (bl_flash_is_busy())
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
    default:
      return 2u;
  }

  u8Err = diag_did_flash_save();
  return (u8Err != 0u) ? 1u : 0u;
}

#endif /* BL_IS_BOOT() */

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

  diag_did_apply_to_ram();
}

uint8_t diag_did_is_writable(uint16_t u16Did)
{
#if BL_IS_APP()
  (void)u16Did;
  return 0u;
#else
  {
    const DIAG_S_DID_DESC_STRU *psDesc;

    psDesc = diag_did_find(u16Did);
    if (psDesc == 0)
      return 0u;
    return psDesc->u8Writable;
  }
#endif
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

#if BL_IS_BOOT()

uint8_t diag_did_write(uint16_t u16Did, const uint8_t *pu8Buf, uint8_t u8Len)
{
  const DIAG_S_DID_DESC_STRU *psDesc;
  uint8_t u8Err;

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

  u8Err = diag_did_persist_did(u16Did);
  if (u8Err != 0u)
    return 4u;

  return 0u;
}

void diag_did_inc_prog_attempt(void)
{
  uint32_t u32Count;

  u32Count = diag_did_be32_read(s_sNvmImage.sPay.au8F0F1);
  u32Count++;
  diag_did_be32_write(s_sNvmImage.sPay.au8F0F1, u32Count);
  (void)diag_did_flash_save();
  diag_did_apply_to_ram();
}

void diag_did_on_verify_success(void)
{
  uint32_t u32Count;

  u32Count = diag_did_be32_read(s_sNvmImage.sPay.au8F0F3);
  u32Count++;
  diag_did_be32_write(s_sNvmImage.sPay.au8F0F3, u32Count);
  memcpy(s_sNvmImage.sPay.au8F195, s_au8BuildF195, DIAG_DID_F195_LEN);
  (void)diag_did_flash_save();
  diag_did_apply_to_ram();
}

#endif /* BL_IS_BOOT() */
