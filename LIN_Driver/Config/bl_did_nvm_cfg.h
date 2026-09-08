#ifndef BL_DID_NVM_CFG_H
#define BL_DID_NVM_CFG_H

/**
 * @file bl_did_nvm_cfg.h
 * @brief Factory-fixed DID defaults (edit before production build).
 *
 * ASCII DIDs: pad unused bytes with 0x30 ('0'), except F184 tail uses 0x20 (' ').
 * HEX/BCD/USN unused bytes 0x00.
 */

#include <stdint.h>

#define BL_DID_ASCII_PAD_BYTE        0x30u   /* '0' — general ASCII DID padding */
#define BL_DID_F184_PAD_BYTE         0x20u   /* ' ' — F184 date field tail only */

/* F180 BootSoftwareIdentification — 12B HEX ("F521MBOOT" + 0 pad) */
#define BL_DID_FACTORY_F180          { 0x46u, 0x35u, 0x32u, 0x31u, 0x4Du, 0x42u, 0x4Fu, 0x4Fu, 0x54u, 0x00u, 0x00u, 0x00u }

/* F18A / F17A Supplier IDs — 7B ASCII */
#define BL_DID_FACTORY_F18A          "8320088"   /* 一级供应商 */
#define BL_DID_FACTORY_F17A          "2130003"   /* 二级供应商 */

/* F193 HW version — 5B ASCII */
#define BL_DID_FACTORY_F193          "V1.00"

/* F1CB — 4B USN, big-endian uint32 = 27254807 (0x019FE017) */
#define BL_DID_FACTORY_F1CB          { 0x01u, 0x9Fu, 0xE0u, 0x17u }

/* F1C1 SGMW ECU App SW version — 18B ASCII */
#define BL_DID_FACTORY_F1C1          "F521M059SCA0110001"

/* F195 SW version — 5B ASCII */
#define BL_DID_BUILD_F195            "V1.00"

/* F1B2 — 4B BCD default */
#define BL_DID_DEFAULT_F1B2          { 0x00u, 0x00u, 0x00u, 0x00u }

/* F189 Huawei SW version — 15B ASCII */
#define BL_DID_DEFAULT_F189          "01.01.01_260721"

/* F0FA Huawei version — 9B ASCII */
#define BL_DID_DEFAULT_F0FA          "BOD38E001"

/* F184 — 19B ASCII: YY MM DD + space pad (first 3 as hex-like year/month/day digits) */
#define BL_DID_DEFAULT_F184_YEAR     0x19u
#define BL_DID_DEFAULT_F184_MONTH    0x01u
#define BL_DID_DEFAULT_F184_DAY      0x01u

/* F0F1 / F0F3 — 4B USN default zero */
#define BL_DID_DEFAULT_F0F1          { 0x00u, 0x00u, 0x00u, 0x00u }
#define BL_DID_DEFAULT_F0F3          { 0x00u, 0x00u, 0x00u, 0x00u }

#endif /* BL_DID_NVM_CFG_H */
