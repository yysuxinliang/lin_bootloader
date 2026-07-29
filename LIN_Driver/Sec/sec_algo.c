/**
 * @file sec_algo.c
 * @brief AES-128 CMAC (NIST SP 800-38B), Level1 + Level3 secrets
 */

#include "sec_algo.h"
#include "aes.h"

/* EFM Level1 (27 01/02) */
static const uint8_t SEC_ALGO_SECRET_L1[SEC_ALGO_KEY_LEN] = {
    0xEC, 0x8E, 0x26, 0x14, 0x98, 0xD2, 0xC6, 0x35,
    0x77, 0xB1, 0xF5, 0x84, 0x34, 0xBA, 0x56, 0x2B
};

/* EFM Level3 (27 11/12) */
static const uint8_t SEC_ALGO_SECRET_L3[SEC_ALGO_KEY_LEN] = {
    0x06, 0x71, 0x67, 0x0F, 0xEC, 0x88, 0x09, 0xBB,
    0x74, 0x90, 0x56, 0xE4, 0x0B, 0xCD, 0xD7, 0xFC
};

static void sec_algo_xor_block(uint8_t au8Dst[16], const uint8_t au8Src[16])
{
  uint8_t u8I;

  for (u8I = 0u; u8I < 16u; u8I++)
    au8Dst[u8I] ^= au8Src[u8I];
}

static void sec_algo_leftshift_one(const uint8_t au8In[16], uint8_t au8Out[16])
{
  uint8_t u8I;

  for (u8I = 0u; u8I < 15u; u8I++)
    au8Out[u8I] = (uint8_t)((au8In[u8I] << 1) | ((au8In[u8I + 1u] >> 7) & 1u));
  au8Out[15] = (uint8_t)(au8In[15] << 1);
}

static void sec_algo_generate_subkey(const uint8_t au8In[16], uint8_t au8Out[16])
{
  static const uint8_t s_au8Rb[16] = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x87
  };

  sec_algo_leftshift_one(au8In, au8Out);
  if ((au8In[0] & 0x80u) != 0u)
    sec_algo_xor_block(au8Out, s_au8Rb);
}

static void sec_algo_aes_encrypt(const uint8_t au8Key[16],
                                 const uint8_t au8In[16],
                                 uint8_t au8Out[16])
{
  struct AES_ctx sCtx;
  uint8_t        u8I;

  AES_init_ctx(&sCtx, au8Key);
  for (u8I = 0u; u8I < 16u; u8I++)
    au8Out[u8I] = au8In[u8I];
  AES_ECB_encrypt(&sCtx, au8Out);
}

static void sec_algo_aes_cmac(const uint8_t au8Key[16],
                              const uint8_t *pu8Msg,
                              uint32_t u32MsgLen,
                              uint8_t au8Mac[16])
{
  uint8_t  au8L[16];
  uint8_t  au8K1[16];
  uint8_t  au8K2[16];
  uint8_t  au8X[16];
  uint8_t  au8Y[16];
  uint8_t  au8Mlast[16];
  uint8_t  au8Zero[16];
  uint32_t u32Blocks;
  uint32_t u32I;
  uint32_t u32J;
  uint8_t  u8CompleteLast;
  uint8_t  u8I;

  for (u8I = 0u; u8I < 16u; u8I++)
    au8Zero[u8I] = 0u;

  sec_algo_aes_encrypt(au8Key, au8Zero, au8L);
  sec_algo_generate_subkey(au8L, au8K1);
  sec_algo_generate_subkey(au8K1, au8K2);

  u32Blocks = (u32MsgLen + 15u) / 16u;
  if (u32Blocks == 0u)
    u32Blocks = 1u;

  u8CompleteLast = ((u32MsgLen != 0u) && ((u32MsgLen % 16u) == 0u)) ? 1u : 0u;

  for (u8I = 0u; u8I < 16u; u8I++)
    au8X[u8I] = 0u;

  for (u32I = 0u; u32I < u32Blocks - 1u; u32I++)
  {
    for (u32J = 0u; u32J < 16u; u32J++)
      au8Y[u32J] = pu8Msg[(u32I * 16u) + u32J];
    sec_algo_xor_block(au8X, au8Y);
    sec_algo_aes_encrypt(au8Key, au8X, au8X);
  }

  for (u32J = 0u; u32J < 16u; u32J++)
    au8Mlast[u32J] = 0u;

  if (u8CompleteLast != 0u)
  {
    for (u32J = 0u; u32J < 16u; u32J++)
      au8Mlast[u32J] = pu8Msg[((u32Blocks - 1u) * 16u) + u32J];
    sec_algo_xor_block(au8Mlast, au8K1);
  }
  else
  {
    uint32_t u32Remain = u32MsgLen - ((u32Blocks - 1u) * 16u);
    for (u32J = 0u; u32J < u32Remain; u32J++)
      au8Mlast[u32J] = pu8Msg[((u32Blocks - 1u) * 16u) + u32J];
    au8Mlast[u32Remain] = 0x80u;
    sec_algo_xor_block(au8Mlast, au8K2);
  }

  sec_algo_xor_block(au8X, au8Mlast);
  sec_algo_aes_encrypt(au8Key, au8X, au8Mac);
}

int sec_algo_compute_key_level(uint8_t u8Level,
                               const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                               uint8_t au8KeyOut[SEC_ALGO_KEY_LEN])
{
  const uint8_t *pu8Secret;

  if ((au8Seed == 0) || (au8KeyOut == 0))
    return -1;

  if (u8Level == SEC_ALGO_LEVEL_1)
    pu8Secret = SEC_ALGO_SECRET_L1;
  else if (u8Level == SEC_ALGO_LEVEL_3)
    pu8Secret = SEC_ALGO_SECRET_L3;
  else
    return -1;

  sec_algo_aes_cmac(pu8Secret, au8Seed, SEC_ALGO_SEED_LEN, au8KeyOut);
  return 0;
}

int sec_algo_compute_key(const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                         uint8_t au8KeyOut[SEC_ALGO_KEY_LEN])
{
  return sec_algo_compute_key_level(SEC_ALGO_LEVEL_1, au8Seed, au8KeyOut);
}
