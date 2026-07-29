#ifndef BL_DID_NVM_CFG_H
#define BL_DID_NVM_CFG_H

/**
 * @file bl_did_nvm_cfg.h
 * @brief Factory-fixed DID defaults (edit before production build).
 *
 * Pad unused ASCII bytes with 0x20 (' '). HEX/BCD/USN unused bytes 0x00.
 */

#include <stdint.h>

/* F180 BootSoftwareIdentification — 12B HEX */
#define BL_DID_FACTORY_F180          { 0x42u, 0x4Fu, 0x4Fu, 0x54u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u }

/* F18A / F17A Supplier IDs — 7B ASCII */
#define BL_DID_FACTORY_F18A          "8320088"   /* 一级供应商 */
#define BL_DID_FACTORY_F17A          "2130003"   /* 二级供应商 */

/* F193 HW version — 5B BCD */
#define BL_DID_FACTORY_F193          { 0x01u, 0x00u, 0x00u, 0x00u, 0x00u }

/* F1CB — 4B USN, big-endian uint32 = 27254807 (0x019FE017) */
#define BL_DID_FACTORY_F1CB          { 0x01u, 0x9Fu, 0xE0u, 0x17u }

/* F1C1 SGMW ECU App SW version — 18B ASCII */
#define BL_DID_FACTORY_F1C1          "SGMW_APP_BOOT_DID  "

/* F195 SW version — 5B BCD */
#define BL_DID_BUILD_F195            { 0x01u, 0x00u, 0x00u, 0x00u, 0x00u }

/* F1B2 — 4B BCD default */
#define BL_DID_DEFAULT_F1B2          { 0x00u, 0x00u, 0x00u, 0x00u }

/* F189 — 15B ASCII pad byte */
#define BL_DID_DEFAULT_F189_PAD      0x20u

/* F0FA — 9B ASCII (pad with spaces to 9) */
#define BL_DID_DEFAULT_F0FA          "SW1      "

/* F184 — 19B ASCII: YY MM DD + space pad (first 3 as hex-like year/month/day digits) */
#define BL_DID_DEFAULT_F184_YEAR     0x19u
#define BL_DID_DEFAULT_F184_MONTH    0x01u
#define BL_DID_DEFAULT_F184_DAY      0x01u

/* F0F1 / F0F3 — 4B USN default zero */
#define BL_DID_DEFAULT_F0F1          { 0x00u, 0x00u, 0x00u, 0x00u }
#define BL_DID_DEFAULT_F0F3          { 0x00u, 0x00u, 0x00u, 0x00u }

#endif /* BL_DID_NVM_CFG_H */
