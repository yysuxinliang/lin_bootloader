#ifndef IAP_CORE_H
#define IAP_CORE_H

#include <stdint.h>
#include "tp_core.h"

typedef enum IAP_E_PENDING_ENUM_
{
  IAP_PENDING_NONE = 0,
  IAP_ERASE_WAIT_78,    /* 7F 31 78 queued; wait 3D, then sync erase + 71 */
  IAP_PROGRAM_WAIT_78   /* 7F 36 78 queued; wait 3D, then sync program + 76 */
} IAP_E_PENDING_ENUM;

void     iap_init(void);
void     iap_task(void);
uint8_t  iap_is_busy(void);
void     iap_reset_if_idle(void);

uint8_t  iap_erase_app_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor);
uint8_t  iap_program_block_begin(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                                 uint32_t u32Addr,
                                 const uint8_t *pu8Data,
                                 uint32_t u32Len,
                                 uint8_t u8BlockSeq);

#endif /* IAP_CORE_H */
