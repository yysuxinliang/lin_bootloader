/*******************************************************************************
 * \file name               : lin_bl_uds.h
 * \description             : lin uds bootloader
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

#include "UserIncludes.h"

#ifndef LIN_BL_UDS_H
#define LIN_BL_UDS_H

#include "lin_tl.h"

/** 
 * @defgroup LIN_BL_UDS
 * @brief lin uds bootloader
 * @{
 */

/**
 *  Service         Description
 *   0x10           Enter into programming
 *   0x11           ECU Reset
 *   0x22           Identify the ECU
 *   0x2E           Write Configuration Data
 *   0x27           Unlock the ECU
 *   0x28           Enable/Disable Non Diagnostic Communication
 *   0x31           Erase flash memory, calculate checksums,
 *   0x34           Request download
 *   0x36           Transfer data
 *   0x37           Request transfer exit
 *   0x3E           The tester indicates to the ECU(s) that it is still present
 *   0x85           stop or resume the setting of diagnostic trouble codes
 */
#define LIN_SID_BL_UPDATE           0x10
#define LIN_SID_BL_RESET            0x11
#define LIN_SID_BL_ERASE_CHECK      0x31
#define LIN_SID_BL_REQUEST_DOWNLOAD 0x34
#define LIN_SID_BL_XFER_DATA        0x36
#define LIN_SID_BL_REQUEST_EXIT     0x37

#define LIN_BL_UDS_SW_BOOT 0
#define LIN_BL_UDS_SW_APP  1

#ifndef LIN_BL_UDS_WAIT_FOR_RESET_TIME
  #define LIN_BL_UDS_WAIT_FOR_RESET_TIME 500000 /*!< 复位等待时间           */
#endif

#define LIN_BL_UDS_ACK   0
#define LIN_BL_UDS_NACK  1
#define LIN_BL_UDS_TRUE  0
#define LIN_BL_UDS_FALSE 1

/**
 * @}
 */

/**
 *     Action                    Data
 *                               SID OTHER
 *   Enter into programming      10  02
 *   ECU Reset                   11  01
 *   ERASE APP                   31  01 FF 00
 *   CHECK                       31  01 FF 01
 */
uint8_t LIN_u8UDSBLProcessor(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length);

#endif
