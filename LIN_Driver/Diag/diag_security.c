/**
 * @file diag_security.c
 * @brief UDS 0x27 SecurityAccess
 *
 * Level1: 27 01 / 27 02
 * Level3: 27 11 / 27 12  — programming security (2E / …)
 *
 * Fail counters in Flash NVM @ BL_SEC_NVM_PAGE_ADDR (page 116) + RAM mirror
 * @ BL_SEC_RETAIN_ADDR. 180s lockout uses RAM only (full duration on boot if SAFC==3).
 * Lockout expiry is polled in diag_sec_nvm_task() and clears SAFC in NVM (OEM).
 * L1 and L3 are independent.
 *
 * Wrong key / unlock-with-prior-fails: 7F 27 78 -> sync NVM -> final response.
 */

#include "diag_security.h"
#include "diag_runtime.h"
#include "sec_algo.h"
#include "diag_cfg.h"
#include "ecu_memory.h"
#include "bl_timer.h"
#include "bl_cfg.h"
#include "bl_flash.h"
#include "bl_crc.h"
#include "tp_core.h"
#include "tp_var.h"
#include "lin_var.h"
#if BL_IS_BOOT()
#include "iap_core.h"
#else
#include "diag_did_uds.h"
#endif
#include <string.h>

#define DIAG_SEC_MASK_L1  0x01u
#define DIAG_SEC_MASK_L3  0x02u

#define DIAG_SEC_IDX_L1     0u
#define DIAG_SEC_IDX_L3     1u
#define DIAG_SEC_IDX_COUNT  2u

#define DIAG_SEC_NVM_VERSION  1u

#define DIAG_SEC_PENDING_NONE          0u
#define DIAG_SEC_PENDING_UNLOCK        1u  /* 78 -> clear NVM -> 67 */
#define DIAG_SEC_PENDING_FAIL_KEY      2u  /* 78 -> save NVM -> 7F 27 35/36 */
#define DIAG_SEC_PENDING_78_TIMEOUT_MS 2000u

typedef struct BL_SEC_RETAIN_STRU_
{
  uint32_t u32Magic;
  uint8_t  u8FailCountL1;
  uint8_t  u8FailCountL3;
} BL_SEC_RETAIN_STRU;

typedef struct DIAG_SEC_NVM_PAYLOAD_STRU_
{
  uint8_t u8FailCountL1;
  uint8_t u8FailCountL3;
  uint8_t au8Pad[2];
} DIAG_SEC_NVM_PAYLOAD_STRU;

typedef struct DIAG_SEC_NVM_HDR_STRU_
{
  uint32_t u32Magic;
  uint32_t u32Version;
} DIAG_SEC_NVM_HDR_STRU;

typedef struct DIAG_SEC_NVM_IMAGE_STRU_
{
  DIAG_SEC_NVM_HDR_STRU     sHdr;
  DIAG_SEC_NVM_PAYLOAD_STRU sPay;
  uint32_t                  u32Crc32;
} DIAG_SEC_NVM_IMAGE_STRU;

static uint8_t  s_u8ExpectedSubFunc;
static uint8_t  s_u8PendingLevel;
static uint8_t  s_au8LastSeed[BL_DIAG_SEC_SEED_LEN];
static uint8_t  s_u8SeedValid;
static uint8_t  s_u8UnlockedMask;
static uint32_t s_au32LockUntilMs[DIAG_SEC_IDX_COUNT];

static DIAG_SEC_NVM_IMAGE_STRU s_sSecNvm;
static uint8_t                 s_u8SecNvmSavePending;

static uint8_t  s_u8PendingState;
static uint32_t s_u32Pending78Ms;
static uint8_t  s_u8PendingSubFunc;
static uint8_t  s_u8PendingOpLevel;
static uint8_t  s_u8PendingNrc;

static uint8_t diag_sec_pending_is_busy(void)
{
  return (s_u8PendingState != DIAG_SEC_PENDING_NONE) ? 1u : 0u;
}

static uint8_t diag_sec_nvm_flash_busy(void)
{
#if BL_IS_BOOT()
  return iap_is_busy();
#else
  return diag_wdbi_is_busy();
#endif
}

static uint8_t diag_sec_flash_op_busy(void)
{
  if (diag_sec_pending_is_busy() != 0u)
    return 1u;
  return diag_sec_nvm_flash_busy();
}

static BL_SEC_RETAIN_STRU *diag_sec_retain(void)
{
  return (BL_SEC_RETAIN_STRU *)(uintptr_t)BL_SEC_RETAIN_ADDR;
}

static uint8_t diag_sec_level_to_idx(uint8_t u8Level)
{
  if (u8Level == BL_DIAG_SEC_LEVEL_1)
    return DIAG_SEC_IDX_L1;
  if (u8Level == BL_DIAG_SEC_LEVEL_3)
    return DIAG_SEC_IDX_L3;
  return DIAG_SEC_IDX_COUNT;
}

static uint8_t *diag_sec_retain_fail_count(BL_SEC_RETAIN_STRU *psRet, uint8_t u8Idx)
{
  if (u8Idx == DIAG_SEC_IDX_L1)
    return &psRet->u8FailCountL1;
  return &psRet->u8FailCountL3;
}

static void diag_sec_retain_factory(void)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();

  psRet->u32Magic      = BL_SEC_RETAIN_MAGIC;
  psRet->u8FailCountL1 = 0u;
  psRet->u8FailCountL3 = 0u;
}

static void diag_sec_sync_nvm_from_retain(void)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();

  s_sSecNvm.sPay.u8FailCountL1 = psRet->u8FailCountL1;
  s_sSecNvm.sPay.u8FailCountL3 = psRet->u8FailCountL3;
}

static void diag_sec_apply_nvm_to_retain(void)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();

  psRet->u32Magic      = BL_SEC_RETAIN_MAGIC;
  psRet->u8FailCountL1 = s_sSecNvm.sPay.u8FailCountL1;
  psRet->u8FailCountL3 = s_sSecNvm.sPay.u8FailCountL3;
}

static uint32_t diag_sec_nvm_crc_calc(const DIAG_SEC_NVM_IMAGE_STRU *psImg)
{
  bl_crc32_reset();
  bl_crc32_feed((const uint8_t *)&psImg->sHdr, (uint32_t)sizeof(psImg->sHdr));
  bl_crc32_feed((const uint8_t *)&psImg->sPay, (uint32_t)sizeof(psImg->sPay));
  return bl_crc32_get();
}

static uint8_t diag_sec_nvm_image_valid(const DIAG_SEC_NVM_IMAGE_STRU *psImg)
{
  if (psImg->sHdr.u32Magic != BL_SEC_NVM_MAGIC)
    return 0u;
  if (psImg->sHdr.u32Version != DIAG_SEC_NVM_VERSION)
    return 0u;
  return (diag_sec_nvm_crc_calc(psImg) == psImg->u32Crc32) ? 1u : 0u;
}

static void diag_sec_nvm_factory_defaults(void)
{
  memset(&s_sSecNvm, 0, sizeof(s_sSecNvm));
  s_sSecNvm.sHdr.u32Magic    = BL_SEC_NVM_MAGIC;
  s_sSecNvm.sHdr.u32Version  = DIAG_SEC_NVM_VERSION;
  s_sSecNvm.sPay.u8FailCountL1 = 0u;
  s_sSecNvm.sPay.u8FailCountL3 = 0u;
}

static void diag_sec_nvm_prepare_hdr(void)
{
  s_sSecNvm.sHdr.u32Magic   = BL_SEC_NVM_MAGIC;
  s_sSecNvm.sHdr.u32Version = DIAG_SEC_NVM_VERSION;
}

static uint8_t diag_sec_nvm_flash_save(void)
{
  uint8_t u8Err;

  if (diag_sec_nvm_flash_busy() != 0u)
    return 1u;

  diag_sec_nvm_prepare_hdr();
  s_sSecNvm.u32Crc32 = diag_sec_nvm_crc_calc(&s_sSecNvm);

  u8Err = bl_flash_erase_page(BL_SEC_NVM_PAGE_ADDR);
  if (u8Err != 0u)
    return u8Err;

  return bl_flash_program(BL_SEC_NVM_PAGE_ADDR,
                          (const uint8_t *)&s_sSecNvm,
                          (uint32_t)sizeof(s_sSecNvm));
}

static void diag_sec_nvm_request_save(void)
{
  s_u8SecNvmSavePending = 1u;
}

static uint8_t diag_sec_nvm_save_sync(void)
{
  diag_sec_sync_nvm_from_retain();
  return diag_sec_nvm_flash_save();
}

/** Flash NVM with one level's fail counter cleared (retain updated only after success). */
static uint8_t diag_sec_nvm_save_cleared_level(uint8_t u8Level)
{
  uint8_t u8Idx = diag_sec_level_to_idx(u8Level);

  if (u8Idx >= DIAG_SEC_IDX_COUNT)
    return 1u;

  diag_sec_sync_nvm_from_retain();
  if (u8Idx == DIAG_SEC_IDX_L1)
    s_sSecNvm.sPay.u8FailCountL1 = 0u;
  else
    s_sSecNvm.sPay.u8FailCountL3 = 0u;

  return diag_sec_nvm_flash_save();
}

static void diag_sec_pending_abort(void)
{
  s_u8PendingState   = DIAG_SEC_PENDING_NONE;
  s_u8PendingSubFunc = 0u;
  s_u8PendingOpLevel = 0u;
  s_u8PendingNrc     = 0u;
  s_u32Pending78Ms   = 0u;
}

static void diag_sec_pending_arm(uint8_t u8State, uint8_t u8Level, uint8_t u8SubFunc, uint8_t u8Nrc)
{
  s_u8PendingState   = u8State;
  s_u8PendingOpLevel = u8Level;
  s_u8PendingSubFunc = u8SubFunc;
  s_u8PendingNrc     = u8Nrc;
  s_u32Pending78Ms   = bl_timer_get_ms();
}

static void diag_sec_nvm_load(void)
{
  const DIAG_SEC_NVM_IMAGE_STRU *psFlash;

  psFlash = (const DIAG_SEC_NVM_IMAGE_STRU *)BL_SEC_NVM_PAGE_ADDR;
  if (diag_sec_nvm_image_valid(psFlash) != 0u)
  {
    s_sSecNvm = *psFlash;
    diag_sec_apply_nvm_to_retain();
    return;
  }

  diag_sec_nvm_factory_defaults();
  diag_sec_apply_nvm_to_retain();
  (void)diag_sec_nvm_save_sync();
}

static void diag_sec_restore_lock_from_count(uint8_t u8Idx)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();

  if (*diag_sec_retain_fail_count(psRet, u8Idx) >= BL_DIAG_SEC_MAX_FAIL_COUNT)
  {
    s_au32LockUntilMs[u8Idx] =
        bl_timer_get_ms() + (uint32_t)BL_DIAG_SEC_LOCKOUT_MS;
  }
  else
  {
    s_au32LockUntilMs[u8Idx] = 0u;
  }
}

static void diag_sec_level_clear(uint8_t u8Idx)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();

  *diag_sec_retain_fail_count(psRet, u8Idx) = 0u;
  s_au32LockUntilMs[u8Idx]                  = 0u;
}

static void diag_sec_on_delay_expired(uint8_t u8Idx)
{
  diag_sec_level_clear(u8Idx);
  diag_sec_sync_nvm_from_retain();
  diag_sec_nvm_request_save();
}

/** OEM: when 3 min lockout elapses, clear SAFC in NVM without waiting for 0x27. */
static void diag_sec_poll_lockout_expiry(void)
{
  uint8_t  u8I;
  uint32_t u32Now = bl_timer_get_ms();

  for (u8I = 0u; u8I < DIAG_SEC_IDX_COUNT; u8I++)
  {
    if (s_au32LockUntilMs[u8I] == 0u)
      continue;
    if (u32Now < s_au32LockUntilMs[u8I])
      continue;

    diag_sec_on_delay_expired(u8I);
  }
}

static uint8_t diag_sec_is_locked(uint8_t u8Level)
{
  uint8_t  u8Idx = diag_sec_level_to_idx(u8Level);
  uint32_t u32Now;

  if (u8Idx >= DIAG_SEC_IDX_COUNT)
    return 0u;

  if (s_au32LockUntilMs[u8Idx] == 0u)
    return 0u;

  u32Now = bl_timer_get_ms();
  if (u32Now < s_au32LockUntilMs[u8Idx])
    return 1u;

  diag_sec_on_delay_expired(u8Idx);
  return 0u;
}

static uint8_t diag_sec_reject_if_locked(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Level)
{
  if (diag_sec_is_locked(u8Level) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_RTDNE);
    return 1u;
  }
  return 0u;
}

static void diag_sec_on_invalid_key(uint8_t u8Level)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();
  uint8_t             u8Idx = diag_sec_level_to_idx(u8Level);
  uint8_t            *pu8Count;

  if (u8Idx >= DIAG_SEC_IDX_COUNT)
    return;

  pu8Count = diag_sec_retain_fail_count(psRet, u8Idx);
  if (*pu8Count < 255u)
    (*pu8Count)++;

  if (*pu8Count >= BL_DIAG_SEC_MAX_FAIL_COUNT)
  {
    s_au32LockUntilMs[u8Idx] =
        bl_timer_get_ms() + (uint32_t)BL_DIAG_SEC_LOCKOUT_MS;
  }
}

static uint8_t diag_security_level_to_mask(uint8_t u8Level)
{
  if (u8Level == BL_DIAG_SEC_LEVEL_1)
    return DIAG_SEC_MASK_L1;
  if (u8Level == BL_DIAG_SEC_LEVEL_3)
    return DIAG_SEC_MASK_L3;
  return 0u;
}

static uint8_t diag_security_subfunc_to_level(uint8_t u8SubFunc)
{
  if ((u8SubFunc == BL_DIAG_SEC_SUBFUNC_REQ_SEED) ||
      (u8SubFunc == BL_DIAG_SEC_SUBFUNC_SEND_KEY))
    return BL_DIAG_SEC_LEVEL_1;
  if ((u8SubFunc == BL_DIAG_SEC_SUBFUNC_REQ_SEED_L3) ||
      (u8SubFunc == BL_DIAG_SEC_SUBFUNC_SEND_KEY_L3))
    return BL_DIAG_SEC_LEVEL_3;
  return 0u;
}

static uint8_t diag_security_is_req_seed(uint8_t u8SubFunc)
{
  return ((u8SubFunc == BL_DIAG_SEC_SUBFUNC_REQ_SEED) ||
          (u8SubFunc == BL_DIAG_SEC_SUBFUNC_REQ_SEED_L3)) ? 1u : 0u;
}

static uint8_t diag_security_is_send_key(uint8_t u8SubFunc)
{
  return ((u8SubFunc == BL_DIAG_SEC_SUBFUNC_SEND_KEY) ||
          (u8SubFunc == BL_DIAG_SEC_SUBFUNC_SEND_KEY_L3)) ? 1u : 0u;
}

static uint8_t diag_security_expected_key_subfunc(uint8_t u8Level)
{
  return (u8Level == BL_DIAG_SEC_LEVEL_3) ?
         BL_DIAG_SEC_SUBFUNC_SEND_KEY_L3 : BL_DIAG_SEC_SUBFUNC_SEND_KEY;
}

void diag_security_init(void)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();
  uint8_t             u8I;

  diag_sec_nvm_load();

  if (psRet->u32Magic != BL_SEC_RETAIN_MAGIC)
    diag_sec_retain_factory();

  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;
  s_u8SeedValid       = 0u;
  s_u8UnlockedMask    = 0u;
  s_u8SecNvmSavePending = 0u;
  diag_sec_pending_abort();

  for (u8I = 0u; u8I < DIAG_SEC_IDX_COUNT; u8I++)
    diag_sec_restore_lock_from_count(u8I);
}

void diag_security_lock(void)
{
  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;
  s_u8SeedValid       = 0u;
  s_u8UnlockedMask    = 0u;
  diag_sec_pending_abort();
}

void diag_security_prepare_reset(void)
{
  uint32_t u32Now;
  uint8_t  u8I;

  diag_sec_pending_abort();

  u32Now = bl_timer_get_ms();

  for (u8I = 0u; u8I < DIAG_SEC_IDX_COUNT; u8I++)
  {
    if (s_au32LockUntilMs[u8I] == 0u)
      continue;

    if (u32Now >= s_au32LockUntilMs[u8I])
      diag_sec_on_delay_expired(u8I);
  }

  (void)diag_sec_nvm_save_sync();
}

void diag_sec_nvm_task(void)
{
  LIN_S_TL_PROCESSOR_STRU *psTp;
  uint8_t                  u8Err;
  uint8_t                  u8Idx;
  uint8_t                  u8State;
  uint8_t                  u8Level;
  uint8_t                  u8SubFunc;
  uint8_t                  u8Nrc;
  uint8_t                  au8Resp[1];

  diag_sec_poll_lockout_expiry();

  if (s_u8PendingState != DIAG_SEC_PENDING_NONE)
  {
    if (lin_var_tx_bus_idle() == 0u)
    {
      if ((bl_timer_get_ms() - s_u32Pending78Ms) < DIAG_SEC_PENDING_78_TIMEOUT_MS)
        return;
    }

    if (diag_sec_nvm_flash_busy() != 0u)
      return;

    u8State   = s_u8PendingState;
    u8Level   = s_u8PendingOpLevel;
    u8SubFunc = s_u8PendingSubFunc;
    u8Nrc     = s_u8PendingNrc;
    u8Idx     = diag_sec_level_to_idx(u8Level);
    psTp      = tp_var_get_processor();

    if (u8State == DIAG_SEC_PENDING_UNLOCK)
      u8Err = diag_sec_nvm_save_cleared_level(u8Level);
    else
      u8Err = diag_sec_nvm_save_sync();

    diag_sec_pending_abort();

    if (psTp == 0)
      return;

    if (u8Err != 0u)
    {
      diag_send_nrc(psTp, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_GPF);
      return;
    }

    if (u8State == DIAG_SEC_PENDING_FAIL_KEY)
    {
      diag_send_nrc(psTp, BL_DIAG_SID_SECURITY_ACCESS, u8Nrc);
      return;
    }

    diag_sec_apply_nvm_to_retain();
    if (u8Idx < DIAG_SEC_IDX_COUNT)
      s_au32LockUntilMs[u8Idx] = 0u;

    s_u8UnlockedMask |= diag_security_level_to_mask(u8Level);
    au8Resp[0] = u8SubFunc;
    tp_response_process(psTp, 0x67u, au8Resp, 1u);
    return;
  }

  if (s_u8SecNvmSavePending == 0u)
    return;
  if (diag_sec_flash_op_busy() != 0u)
    return;

  diag_sec_sync_nvm_from_retain();
  if (diag_sec_nvm_flash_save() == 0u)
    s_u8SecNvmSavePending = 0u;
}

uint8_t diag_security_get_fail_count(uint8_t u8Level)
{
  BL_SEC_RETAIN_STRU *psRet = diag_sec_retain();
  uint8_t             u8Idx = diag_sec_level_to_idx(u8Level);

  if (psRet->u32Magic != BL_SEC_RETAIN_MAGIC)
    return 0u;
  if (u8Idx == DIAG_SEC_IDX_L1)
    return psRet->u8FailCountL1;
  if (u8Idx == DIAG_SEC_IDX_L3)
    return psRet->u8FailCountL3;
  return 0u;
}

uint8_t diag_security_is_unlocked(void)
{
  return ((s_u8UnlockedMask & DIAG_SEC_MASK_L1) != 0u) ? 1u : 0u;
}

uint8_t diag_security_is_level_unlocked(uint8_t u8Level)
{
  uint8_t u8Mask;

  u8Mask = diag_security_level_to_mask(u8Level);
  if (u8Mask == 0u)
    return 0u;
  return ((s_u8UnlockedMask & u8Mask) != 0u) ? 1u : 0u;
}

static void diag_security_fill_seed(uint8_t u8Level, uint8_t au8Seed[BL_DIAG_SEC_SEED_LEN])
{
  uint32_t u32Tick;
  uint8_t  u8I;

  if (diag_security_is_level_unlocked(u8Level) != 0u)
  {
    for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
      au8Seed[u8I] = 0u;
    return;
  }

  u32Tick = bl_timer_get_ms();
  for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
  {
    u32Tick = (u32Tick * 1103515245u) + 12345u + (uint32_t)u8I + (uint32_t)u8Level;
    au8Seed[u8I] = (uint8_t)((u32Tick >> 16) & 0xFFu);
  }
}

static uint8_t diag_security_keys_match(const uint8_t *pu8A, const uint8_t *pu8B)
{
  uint8_t u8I;
  uint8_t u8Diff = 0u;

  for (u8I = 0u; u8I < BL_DIAG_SEC_KEY_LEN; u8I++)
    u8Diff |= (uint8_t)(pu8A[u8I] ^ pu8B[u8I]);

  return (u8Diff == 0u) ? 1u : 0u;
}

static void diag_security_handle_req_seed(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                          uint8_t u8SubFunc,
                                          uint8_t u8Level)
{
  uint8_t au8Resp[1u + BL_DIAG_SEC_SEED_LEN];
  uint8_t u8I;

  if (diag_sec_reject_if_locked(psProcessor, u8Level) != 0u)
    return;

  diag_security_fill_seed(u8Level, s_au8LastSeed);
  s_u8SeedValid       = 1u;
  s_u8PendingLevel    = u8Level;
  s_u8ExpectedSubFunc = diag_security_expected_key_subfunc(u8Level);

  au8Resp[0] = u8SubFunc;
  for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
    au8Resp[1u + u8I] = s_au8LastSeed[u8I];

  tp_response_process(psProcessor, 0x67u, au8Resp, (uint32_t)sizeof(au8Resp));
}

static void diag_security_handle_send_key(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                          uint8_t u8SubFunc,
                                          uint8_t u8Level,
                                          const uint8_t *pu8Key)
{
  uint8_t au8Expected[BL_DIAG_SEC_KEY_LEN];
  uint8_t au8Resp[1];
  int     iRet;

  if (diag_sec_reject_if_locked(psProcessor, u8Level) != 0u)
    return;

  if ((s_u8ExpectedSubFunc != u8SubFunc) || (s_u8PendingLevel != u8Level))
  {
    s_u8SeedValid       = 0u;
    s_u8ExpectedSubFunc = 0u;
    s_u8PendingLevel    = 0u;
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_RSE);
    return;
  }

  if (s_u8SeedValid == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_RSE);
    return;
  }

  iRet = sec_algo_compute_key_level(u8Level, s_au8LastSeed, au8Expected);
  if (iRet != 0)
  {
    s_u8SeedValid       = 0u;
    s_u8ExpectedSubFunc = 0u;
    s_u8PendingLevel    = 0u;
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_GPF);
    return;
  }

  if (diag_security_keys_match(pu8Key, au8Expected) == 0u)
  {
    uint8_t u8Nrc;

    s_u8SeedValid       = 0u;
    s_u8ExpectedSubFunc = 0u;
    s_u8PendingLevel    = 0u;
    diag_sec_on_invalid_key(u8Level);
    u8Nrc = (diag_security_get_fail_count(u8Level) >= BL_DIAG_SEC_MAX_FAIL_COUNT) ?
            BL_DIAG_NRC_ENOA : BL_DIAG_NRC_IK;
    /* 7F 27 78 -> sync NVM save -> 7F 27 35/36 */
    diag_send_pending(psProcessor, BL_DIAG_SID_SECURITY_ACCESS);
    diag_sec_pending_arm(DIAG_SEC_PENDING_FAIL_KEY, u8Level, u8SubFunc, u8Nrc);
    return;
  }

  s_u8SeedValid       = 0u;
  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;

  if (diag_security_get_fail_count(u8Level) == 0u)
  {
    s_u8UnlockedMask |= diag_security_level_to_mask(u8Level);
    au8Resp[0] = u8SubFunc;
    tp_response_process(psProcessor, 0x67u, au8Resp, 1u);
    return;
  }

  /* Prior fail count: 7F 27 78, then clear NVM in diag_sec_nvm_task(), then 67. */
  diag_send_pending(psProcessor, BL_DIAG_SID_SECURITY_ACCESS);
  diag_sec_pending_arm(DIAG_SEC_PENDING_UNLOCK, u8Level, u8SubFunc, 0u);
}

void diag_security_access(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Level;

  if ((psProcessor == 0) || (pu8Data == 0))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
    return;
  }

  diag_timer_refresh_s3();

  if (diag_sec_pending_is_busy() != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_CNC);
    return;
  }

  if (u32Length < 1u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
    return;
  }

#if BL_IS_BOOT()
  /* OEM: Level3 programming security only in Programming + Physical. */
  if (tp_req_is_functional(psProcessor) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_SFNSIAS);
    return;
  }
#endif

  u8SubFunc = pu8Data[0];
  u8Level   = diag_security_subfunc_to_level(u8SubFunc);
  if (u8Level == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_SFNS);
    return;
  }

  if (diag_security_is_req_seed(u8SubFunc) != 0u)
  {
    if (u32Length != 1u)
    {
      diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
      return;
    }
    diag_security_handle_req_seed(psProcessor, u8SubFunc, u8Level);
    return;
  }

  if (diag_security_is_send_key(u8SubFunc) != 0u)
  {
    if (u32Length != (1u + BL_DIAG_SEC_KEY_LEN))
    {
      diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
      return;
    }
    diag_security_handle_send_key(psProcessor, u8SubFunc, u8Level, &pu8Data[1]);
    return;
  }

  diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_SFNS);
}
