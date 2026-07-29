/**
 * @file diag_security.c
 * @brief UDS 0x27 SecurityAccess
 *
 * Level1: 27 01 / 27 02
 * Level3: 27 11 / 27 12  — programming security (2E / …)
 */

#include "diag_security.h"
#include "diag_runtime.h"
#include "sec_algo.h"
#include "diag_cfg.h"
#include "bl_timer.h"
#include "bl_cfg.h"
#include "tp_core.h"

#define DIAG_SEC_MASK_L1  0x01u
#define DIAG_SEC_MASK_L3  0x02u

static uint8_t s_u8ExpectedSubFunc;
static uint8_t s_u8PendingLevel;
static uint8_t s_au8LastSeed[BL_DIAG_SEC_SEED_LEN];
static uint8_t s_u8SeedValid;
static uint8_t s_u8UnlockedMask;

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
  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;
  s_u8SeedValid       = 0u;
  s_u8UnlockedMask    = 0u;
}

void diag_security_lock(void)
{
  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;
  s_u8SeedValid       = 0u;
  s_u8UnlockedMask    = 0u;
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
    s_u8SeedValid       = 0u;
    s_u8ExpectedSubFunc = 0u;
    s_u8PendingLevel    = 0u;
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IK);
    return;
  }

  s_u8UnlockedMask   |= diag_security_level_to_mask(u8Level);
  s_u8SeedValid       = 0u;
  s_u8ExpectedSubFunc = 0u;
  s_u8PendingLevel    = 0u;

  au8Resp[0] = u8SubFunc;
  tp_response_process(psProcessor, 0x67u, au8Resp, 1u);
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
