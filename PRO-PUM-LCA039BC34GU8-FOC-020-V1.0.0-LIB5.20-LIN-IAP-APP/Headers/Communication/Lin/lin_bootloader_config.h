/*******************************************************************************
 * \file name               : lin_bootloader_config.h
 * \description             : lin bootloader相关配置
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

#ifndef LIN_BL_CONFIG_H
#define LIN_BL_CONFIG_H

#include "lcm32f039.h"

/** 
 * @defgroup Memory
 * @brief 芯片Memory相关信息配置
 * @{
 */

/** 
 * @defgroup Flash
 * @brief 芯片Flash区域信息配置
 * @ingroup Memory
 * @{
 */
#define LIN_BL_FLASH_BASE_ADDR  0x08000000
#define LIN_BL_FLASH_PAGE_COUNT 128
#define LIN_BL_FLASH_PAGE_SIZE  0x200
#define LIN_BL_FLASH_SIZE       (LIN_BL_FLASH_PAGE_COUNT * LIN_BL_FLASH_PAGE_SIZE)
#define LIN_BL_FLASH_END_ADDR   (LIN_BL_FLASH_BASE_ADDR + LIN_BL_FLASH_SIZE)
/** @} */

/** 
 * @defgroup Ram
 * @brief 芯片RAM区域信息配置
 * @ingroup Memory
 * @{
 */
#define LIN_BL_RAM_BASE_ADDR 0x20000000
#define LIN_BL_RAM_SIZE      0x2000
#define LIN_BL_RAM_END_ADDR  (LIN_BL_RAM_BASE_ADDR + LIN_BL_RAM_SIZE)
/** @} */

/**
 * @}
 */

/** @defgroup Bootloader相关信息配置
 * @{
 */

/// Bootloader APP程序起始地址
#define LIN_BL_APP_START_ADDR 0x08002000
/// Bootloader APP程序起始地址所在页，需扇区对齐
#define LIN_BL_ERASE_START_PAGE ((LIN_BL_APP_START_ADDR - LIN_BL_FLASH_BASE_ADDR) / LIN_BL_FLASH_PAGE_SIZE)
/// Bootloader APP程序跳转标志位寄存器地址
#define LIN_BL_DFU_MODE_REG_ADDR (LIN_BL_RAM_END_ADDR - 4)
/// Bootloader APP程序跳转标志位寄存器
#define LIN_BL_DFU_MODE_REG (*(volatile uint32_t *)LIN_BL_DFU_MODE_REG_ADDR)
/// Bootloader DFU MODE标志位密钥
#define LIN_BL_DFU_MODE_MAGIC 0xfe32cabe
/// Bootloader DFU MODE标志位连续两次复位生效密钥
#define LIN_BL_DFU_MODE_DBL_MAGIC 0xad31ad89
/// Bootloader 使能连续两次复位进入bootloader
//#define LIN_BL_DFU_MODE_DBL_RST
/// Bootloader 使能连续复位判断指令数
#define LIN_BL_DFU_MODE_WAIT_TIME 500000
/// Bootloader 使能在bl中向量表重定向
#define LIN_BL_VERCTOR_REDIRECT
/// Bootloader 复位等待响应时间
#define LIN_BL_UDS_WAIT_FOR_RESET_TIME 500000
/// Bootloader LIN UDS PDU块长度(=4*n+2)
#define LIN_BL_UDS_BLOCK_SIZE 514
/// Bootloader LIN UDS 是BOOT还是APP程序
#define LIN_BL_UDS_SW_TYPE LIN_BL_UDS_SW_APP
/// Bootloader LIN UDS APP有效位位置
#define LIN_BL_UDS_APP_VALID_REG_ADDR (LIN_BL_FLASH_END_ADDR - LIN_BL_FLASH_PAGE_SIZE)
/// Bootloader LIN UDS APP有效位位置
#define LIN_BL_UDS_APP_VALID_REG (*(volatile uint32_t *)LIN_BL_UDS_APP_VALID_REG_ADDR)
/// Bootloader LIN UDS APP有效位密钥
#define LIN_BL_UDS_APP_VALID_MAGIC 0xac32da98

/**
 * @}
 */

#define LIN_BL_RAM_ALIGNX __attribute__((aligned(4)))

#endif
