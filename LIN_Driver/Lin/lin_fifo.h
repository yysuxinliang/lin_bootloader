#ifndef LIN_FIFO_H
#define LIN_FIFO_H

#include <stdint.h>

typedef struct RB_S_RING_BUFFER_STRU_
{
  uint32_t u32Read;
  uint32_t u32Write;
  uint32_t u32Mask;
  void    *pvPool;
} RB_S_RING_BUFFER_STRU;

typedef enum RB_E_RING_BUFFER_STATE_ENUM_
{
  RING_BUFFER_EMPTY   = 0,
  RING_BUFFER_NOEMPTY = 1,
  RING_BUFFER_FULL    = 2,
} RB_E_RING_BUFFER_STATE_ENUM;

uint8_t RB_u8RingBufferInit(RB_S_RING_BUFFER_STRU *psRBInst, void *pvPool, uint32_t u32Size);
void    RB_vRingBufferDeinit(RB_S_RING_BUFFER_STRU *psRBInst);
void    RB_vRingBufferReset(RB_S_RING_BUFFER_STRU *psRBInst);
uint32_t RB_u32Write(RB_S_RING_BUFFER_STRU *psRBInst, const void *pvData, uint32_t u32Size, uint8_t u8Force);
uint32_t RB_u32Read(RB_S_RING_BUFFER_STRU *psRBInst, void *pvData, uint32_t u32Size, uint8_t u8Peek);

#endif /* LIN_FIFO_H */
