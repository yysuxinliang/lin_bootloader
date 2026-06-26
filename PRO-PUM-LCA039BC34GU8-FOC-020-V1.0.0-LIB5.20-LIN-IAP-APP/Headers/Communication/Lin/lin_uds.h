/*******************************************************************************
 * \file name               : lin_uds.h
 * \description             : lin uds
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

#ifndef LIN_UDS_H
#define LIN_UDS_H

#include "lin_tl.h"

/** 
 * @defgroup LIN_UDS_NRC
 * @brief lin uds 否定响应定义
 * @{
 */

#define LIN_UDS_NRC_PR      0x00
#define LIN_UDS_NRC_GR      0x10
#define LIN_UDS_NRC_SNS     0x11
#define LIN_UDS_NRC_SFNS    0x12
#define LIN_UDS_NRC_IMLOIF  0x13
#define LIN_UDS_NRC_RTL     0x14
#define LIN_UDS_NRC_BRR     0x21
#define LIN_UDS_NRC_CNC     0x22
#define LIN_UDS_NRC_RSE     0x24
#define LIN_UDS_NRC_NRFSC   0x25
#define LIN_UDS_NRC_FPEORA  0x26
#define LIN_UDS_NRC_ROOR    0x31
#define LIN_UDS_NRC_SAD     0x33
#define LIN_UDS_NRC_IK      0x35
#define LIN_UDS_NRC_ENOA    0x36
#define LIN_UDS_NRC_RTDNE   0x37
#define LIN_UDS_NRC_UDNA    0x70
#define LIN_UDS_NRC_TDS     0x71
#define LIN_UDS_NRC_GPF     0x72
#define LIN_UDS_NRC_WBSC    0x73
#define LIN_UDS_NRC_RCRRP   0x78
#define LIN_UDS_NRC_SFNSIAS 0x7E
#define LIN_UDS_NRC_SNSIAS  0x7F
#define LIN_UDS_NRC_RPMTH   0x81
#define LIN_UDS_NRC_RPMTL   0x82
#define LIN_UDS_NRC_EIR     0x83
#define LIN_UDS_NRC_EINR    0x84
#define LIN_UDS_NRC_ERTTL   0x85
#define LIN_UDS_NRC_TEMPTH  0x86
#define LIN_UDS_NRC_TEMPTL  0x87
#define LIN_UDS_NRC_VSTH    0x88
#define LIN_UDS_NRC_VSTL    0x89
#define LIN_UDS_NRC_TPTH    0x8A
#define LIN_UDS_NRC_TPTL    0x8B
#define LIN_UDS_NRC_TRNIN   0x8C
#define LIN_UDS_NRC_TRNIG   0x8D
#define LIN_UDS_NRC_BSNC    0x8F
#define LIN_UDS_NRC_SLNIP   0x90
#define LIN_UDS_NRC_TCCL    0x91
#define LIN_UDS_NRC_VTH     0x92
#define LIN_UDS_NRC_VTL     0x93

/**
 * @}
 */

uint8_t LIN_u8UDSServiceIDProcess(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, void *pvData, uint32_t u32Length);

#endif
