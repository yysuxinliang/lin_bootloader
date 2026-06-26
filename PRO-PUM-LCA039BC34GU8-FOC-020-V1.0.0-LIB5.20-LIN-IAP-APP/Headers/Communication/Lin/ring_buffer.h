/**
 * @file ring_buffer.h
 * @author 
 * @brief ring buffer template
 * @version 1.1
 * @date 2023-07-24
 * 
 * @copyright Copyright (c) 2023
 * 
 */

#include "UserIncludes.h"

#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>

/** 
 * @defgroup ringbuffer_API
 * @brief ring buffer apis
 * @{
 */

/**
 * @struct RB_S_RING_BUFFER_STRU
 * @brief ring buffer struct
 */
typedef struct RB_S_RING_BUFFER_STRU_
{
  uint32_t u32Read;  /*!< read pointer      */
  uint32_t u32Write; /*!< write pointer     */
  uint32_t u32Mask;  /*!< index mask        */
  void    *pvPool;   /*!< memory pool       */
} RB_S_RING_BUFFER_STRU;

/**
 * @enum RB_E_RING_BUFFER_STATE_ENUM
 * @brief ring buffer state
 */
typedef enum RB_E_RING_BUFFER_STATE_ENUM_
{
  RING_BUFFER_EMPTY   = 0, /*!< ring buffer is empty      */
  RING_BUFFER_NOEMPTY = 1, /*!< ring buffer is not empty  */
  RING_BUFFER_FULL    = 2, /*!< ring buffer is full       */
} RB_E_RING_BUFFER_STATE_ENUM;

// ring buffer apis
uint8_t RB_u8RingBufferInit(RB_S_RING_BUFFER_STRU *psRBInst, void *pvPool, uint32_t u32Size);
void    RB_vRingBufferDeinit(RB_S_RING_BUFFER_STRU *psRBInst);
void    RB_vRingBufferReset(RB_S_RING_BUFFER_STRU *psRBInst);

uint32_t RB_u32GetTotalSize(RB_S_RING_BUFFER_STRU *psRBInst);
uint32_t RB_u32GetUsedSize(RB_S_RING_BUFFER_STRU *psRBInst);
uint32_t RB_u32GetUnusedSize(RB_S_RING_BUFFER_STRU *psRBInst);

RB_E_RING_BUFFER_STATE_ENUM RB_eCheck(RB_S_RING_BUFFER_STRU *psRBInst);

uint8_t  RB_u8WriteByte(RB_S_RING_BUFFER_STRU *psRBInst, const uint8_t u8Byte, uint8_t u8Force);
uint8_t  RB_u8ReadByte(RB_S_RING_BUFFER_STRU *psRBInst, uint8_t *pu8Byte, uint8_t u8Peek);
uint8_t  RB_u8DiscardByte(RB_S_RING_BUFFER_STRU *psRBInst);
uint32_t RB_u32Write(RB_S_RING_BUFFER_STRU *psRBInst, const void *pvData, uint32_t u32Size, uint8_t u8Force);
uint32_t RB_u32Read(RB_S_RING_BUFFER_STRU *psRBInst, void *pvData, uint32_t u32Size, uint8_t u8Peek);
uint32_t RB_u32Discard(RB_S_RING_BUFFER_STRU *psRBInst, uint32_t u32Size);

void    *RB_pvPrepareDmaWrite(RB_S_RING_BUFFER_STRU *psRBInst, uint32_t *pu32Size);
void    *RB_pvPrepareDmaRead(RB_S_RING_BUFFER_STRU *psRBInst, uint32_t *pu32Size);
uint32_t RB_u32FinishDmaWrite(RB_S_RING_BUFFER_STRU *psRBInst, uint32_t u32Size);
uint32_t RB_u32FinishDmaRead(RB_S_RING_BUFFER_STRU *psRBInst, uint32_t u32Size);

/**
 * @}
 */

#endif
