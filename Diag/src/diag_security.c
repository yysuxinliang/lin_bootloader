/**
 * @file diag_security.c
 * @brief UDS 0x27 SecurityAccess (AES-128 CMAC, 16-byte seed/key)
 */

#include "diag_security.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "sec_algo.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_system.h"
#include "bl_timer.h"

static uint8_t s_u8ExpectedSubFunc;
static uint8_t s_au8LastSeed[BL_DIAG_SEC_SEED_LEN];
static uint8_t s_u8SeedValid;
static uint8_t s_u8Unlocked;

void diag_security_init(void)
{
  s_u8ExpectedSubFunc = BL_DIAG_SEC_SUBFUNC_REQ_SEED;
  s_u8SeedValid       = 0u;
  s_u8Unlocked        = 0u;
}

void diag_security_lock(void)
{
  s_u8ExpectedSubFunc = BL_DIAG_SEC_SUBFUNC_REQ_SEED;
  s_u8SeedValid       = 0u;
  s_u8Unlocked        = 0u;

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("SEC: locked\r\n");
#endif
}

uint8_t diag_security_is_unlocked(void)
{
  return s_u8Unlocked;
}

static void diag_security_fill_seed(uint8_t au8Seed[BL_DIAG_SEC_SEED_LEN])
{
  uint32_t u32Tick;
  uint8_t  u8I;

  if (s_u8Unlocked != 0u)
  {
    for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
      au8Seed[u8I] = 0u;
    return;
  }

  u32Tick = bl_timer_get_ms();
  for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
  {
    u32Tick = (u32Tick * 1103515245u) + 12345u + (uint32_t)u8I;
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

static void diag_security_handle_req_seed(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8SubFunc)
{
  uint8_t au8Resp[1u + BL_DIAG_SEC_SEED_LEN];
  uint8_t u8I;

  diag_security_fill_seed(s_au8LastSeed);
  s_u8SeedValid       = 1u;
  s_u8ExpectedSubFunc = BL_DIAG_SEC_SUBFUNC_SEND_KEY;

  au8Resp[0] = u8SubFunc;
  for (u8I = 0u; u8I < BL_DIAG_SEC_SEED_LEN; u8I++)
    au8Resp[1u + u8I] = s_au8LastSeed[u8I];

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("SEC: req seed\r\n");
#endif

  tp_response_process(psProcessor, 0x67u, au8Resp, (uint32_t)sizeof(au8Resp));
}

static void diag_security_handle_send_key(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                          uint8_t u8SubFunc,
                                          const uint8_t *pu8Key)
{
  uint8_t au8Expected[BL_DIAG_SEC_KEY_LEN];
  uint8_t au8Resp[1];
  int     iRet;

  if (s_u8ExpectedSubFunc != BL_DIAG_SEC_SUBFUNC_SEND_KEY)
  {
    diag_security_lock();
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_RSE);
    return;
  }

  if (s_u8SeedValid == 0u)
  {
    diag_security_lock();
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_RSE);
    return;
  }

  iRet = sec_algo_compute_key(s_au8LastSeed, au8Expected);
  if (iRet != 0)
  {
    diag_security_lock();
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_GPF);
    return;
  }

  if (diag_security_keys_match(pu8Key, au8Expected) == 0u)
  {
#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
    bl_dbg_print_str("SEC: invalid key\r\n");
#endif
    diag_security_lock();
    diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IK);
    return;
  }

  s_u8Unlocked        = 1u;
  s_u8SeedValid       = 0u;
  s_u8ExpectedSubFunc = BL_DIAG_SEC_SUBFUNC_REQ_SEED;

  au8Resp[0] = u8SubFunc;
  tp_response_process(psProcessor, 0x67u, au8Resp, 1u);

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("SEC: unlock OK\r\n");
#endif
}

void diag_security_access(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;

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

  u8SubFunc = pu8Data[0];

  switch (u8SubFunc)
  {
    case BL_DIAG_SEC_SUBFUNC_REQ_SEED:
      if (u32Length != 1u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
        return;
      }
      diag_security_handle_req_seed(psProcessor, u8SubFunc);
      break;

    case BL_DIAG_SEC_SUBFUNC_SEND_KEY:
      if (u32Length != (1u + BL_DIAG_SEC_KEY_LEN))
      {
        diag_security_lock();
        diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_IMLOIF);
        return;
      }
      diag_security_handle_send_key(psProcessor, u8SubFunc, &pu8Data[1]);
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_SECURITY_ACCESS, BL_DIAG_NRC_SFNS);
      break;
  }
}
