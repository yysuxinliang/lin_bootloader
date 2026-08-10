#include "bl_crc.h"
#include <string.h>

/*
 * CRC-32: poly 0x04C11DB7, refin/refout, init/xorout 0xFFFFFFFF (Ethernet/ZIP).
 * Bit-by-bit (reflected poly 0xEDB88320) — no 1KB lookup table (Boot size).
 */
#define BL_CRC32_POLY_REF  0xEDB88320u

static uint32_t s_u32CrcAccum;

static uint32_t bl_crc32_step(uint32_t u32Crc, const uint8_t *pu8Data, uint32_t u32Len)
{
  uint32_t u32Idx;
  uint8_t  u8Bit;

  for (u32Idx = 0u; u32Idx < u32Len; u32Idx++)
  {
    u32Crc ^= (uint32_t)pu8Data[u32Idx];
    for (u8Bit = 0u; u8Bit < 8u; u8Bit++)
    {
      if ((u32Crc & 1u) != 0u)
        u32Crc = (u32Crc >> 1) ^ BL_CRC32_POLY_REF;
      else
        u32Crc >>= 1;
    }
  }

  return u32Crc;
}

void bl_crc32_reset(void)
{
  s_u32CrcAccum = 0u;
}

uint32_t bl_crc32_get(void)
{
  return s_u32CrcAccum;
}

void bl_crc32_feed(const uint8_t *pu8Data, uint32_t u32Len)
{
  if ((pu8Data == 0) || (u32Len == 0u))
    return;

  s_u32CrcAccum = bl_crc32_step(s_u32CrcAccum ^ 0xFFFFFFFFu, pu8Data, u32Len) ^ 0xFFFFFFFFu;
}

void bl_crc32_feed_flash(uint32_t u32Addr, uint32_t u32Len)
{
  uint8_t  u8Chunk[128];
  uint32_t u32Offset = 0u;

  while (u32Offset < u32Len)
  {
    uint32_t u32Copy = u32Len - u32Offset;

    if (u32Copy > sizeof(u8Chunk))
      u32Copy = (uint32_t)sizeof(u8Chunk);

    memcpy(u8Chunk, (const void *)(u32Addr + u32Offset), u32Copy);
    bl_crc32_feed(u8Chunk, u32Copy);
    u32Offset += u32Copy;
  }
}
