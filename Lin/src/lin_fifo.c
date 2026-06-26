#include "lin_fifo.h"
#include <string.h>

#ifndef NULL
#define NULL ((void *)0)
#endif

uint8_t RB_u8RingBufferInit(RB_S_RING_BUFFER_STRU *psRBInst, void *pvPool, uint32_t u32Size)
{
  if ((pvPool == NULL) || (u32Size & (u32Size - 1u)) || (u32Size < 2u))
    return 0u;

  psRBInst->u32Read  = 0u;
  psRBInst->u32Write = 0u;
  psRBInst->u32Mask  = u32Size - 1u;
  psRBInst->pvPool   = pvPool;
  return 1u;
}

void RB_vRingBufferDeinit(RB_S_RING_BUFFER_STRU *psRBInst)
{
  psRBInst->u32Read  = 0u;
  psRBInst->u32Write = 0u;
  psRBInst->u32Mask  = 0u;
  psRBInst->pvPool   = NULL;
}

void RB_vRingBufferReset(RB_S_RING_BUFFER_STRU *psRBInst)
{
  psRBInst->u32Read  = 0u;
  psRBInst->u32Write = 0u;
}

uint32_t RB_u32Write(RB_S_RING_BUFFER_STRU *psRBInst, const void *pvData, uint32_t u32Size, uint8_t u8Force)
{
  uint32_t u32Unused = psRBInst->u32Mask + 1u - (psRBInst->u32Write - psRBInst->u32Read);
  uint32_t u32Offset = psRBInst->u32Write & psRBInst->u32Mask;
  uint32_t u32Length = psRBInst->u32Mask + 1u - u32Offset;

  if (u32Size > (psRBInst->u32Mask + 1u))
    u32Size = psRBInst->u32Mask + 1u;

  if (u32Size > u32Unused)
  {
    if (u8Force)
      psRBInst->u32Read += u32Size - u32Unused;
    else
      u32Size = u32Unused;
  }

  u32Length = (u32Length > u32Size) ? u32Size : u32Length;
  memcpy(((uint8_t *)(psRBInst->pvPool)) + u32Offset, pvData, u32Length);
  memcpy(psRBInst->pvPool, ((const uint8_t *)pvData) + u32Length, u32Size - u32Length);
  psRBInst->u32Write += u32Size;
  return u32Size;
}

uint32_t RB_u32Read(RB_S_RING_BUFFER_STRU *psRBInst, void *pvData, uint32_t u32Size, uint8_t u8Peek)
{
  uint32_t u32Used   = psRBInst->u32Write - psRBInst->u32Read;
  uint32_t u32Offset = psRBInst->u32Read & psRBInst->u32Mask;
  uint32_t u32Length = psRBInst->u32Mask + 1u - u32Offset;

  if (u32Size > u32Used)
    u32Size = u32Used;

  u32Length = (u32Length > u32Size) ? u32Size : u32Length;
  memcpy(pvData, ((uint8_t *)(psRBInst->pvPool)) + u32Offset, u32Length);
  memcpy(((uint8_t *)pvData) + u32Length, psRBInst->pvPool, u32Size - u32Length);

  if (!u8Peek)
    psRBInst->u32Read += u32Size;
  return u32Size;
}
