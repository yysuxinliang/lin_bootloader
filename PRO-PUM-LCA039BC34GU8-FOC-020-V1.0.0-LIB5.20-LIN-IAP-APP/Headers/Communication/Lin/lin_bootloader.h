/*******************************************************************************
 * \file name               : lin_bootloader.h
 * \description             : lin bootloader相关
 * \others                  : 
 * \modification            : 
 * \original version date   : 2023-10-18
 * \original version author : 
 * \original version        : 1.1
 * \latest version date     : 
 * \latest version author   : 
 * \latest version          : 
 * 
 * Copyright (c) 2016 Hangzhou Lingxin Microelectronics Co., Ltd.
 * All rights reserved.
 ******************************************************************************/

#ifndef LIN_BOOTLOADER_H
#define LIN_BOOTLOADER_H

#include "lin_bootloader_config.h"

/** 
 * @defgroup LIN_BOOTLOADER_FUNC
 * @brief lin bootloader function
 * @{
 */

#define LIN_vBLResetSystem NVIC_SystemReset

/**
 * @}
 */

void    LIN_vBLSetUpdateMode(void);
void    LIN_vBLClearUpdateMode(void);
uint8_t LIN_u8BLEraseApp(void);
void    LIN_vBLSetAPPValidity(uint8_t u8Valid);
void    LIN_vBLWriteMemory(uint32_t u32Address, const void *pvData, uint32_t u32Length);
uint8_t LIN_u8BLCheckAppValid(void);
void    LIN_vBLRedirectVector(void);
uint8_t LIN_u8BLCheckBootMode(void);
void    LIN_vBLJumpApp(void);

#endif
