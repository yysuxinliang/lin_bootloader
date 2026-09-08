#ifndef DIAG_ROUTINE_H
#define DIAG_ROUTINE_H

#include "tp_core.h"
#include "bl_cfg.h"

void diag_routine_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length);
/** Clear sign-ok latch (new download / erase / session reset). */
void diag_routine_prog_flags_reset(void);

#if BL_IS_BOOT()
/** 1 after Boot handled 31 01 DD 01 (stayInBoot). */
uint8_t diag_routine_stay_in_boot(void);
#endif

#endif /* DIAG_ROUTINE_H */
