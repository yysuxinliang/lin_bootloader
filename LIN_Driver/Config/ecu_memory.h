/**
 * @file ecu_memory.h
 * @brief ECU Flash/RAM layout — SHARED by App and Boot (not Boot-only).
 *
 * Shared App/Boot Flash/RAM map. Macro names keep BL_* prefix for now.
 *
 * Flash map (64 KB, 128 x 512 B pages):
 *   Boot        0x08000000..0x080047FF  pages   0..35   (18 KB)
 *   App         0x08004800..0x0800E5FF  pages  36..114  (39.5 KB) FF00 erase
 *   App calib   0x0800E600..0x0800E7FF  page  115       (0.5 KB) F201 OV/UV/OT/NOLOAD
 *   Sec NVM     0x0800E800..0x0800E9FF  page  116       (0.5 KB) 27 fail counters
 *   DID NVM     0x0800EA00..0x0800EBFF  page  117       (0.5 KB)
 *   Sec key     0x0800EC00..0x0800EDFF  page  118       (0.5 KB) encrypt SECRET
 *   DTC         0x0800EE00..0x0800FDFF  pages 119..126  (4 KB)
 *   App Valid   0x0800FE00..0x0800FFFF  page  127       (0.5 KB)
 */

#ifndef ECU_MEMORY_H
#define ECU_MEMORY_H

#define BL_FLASH_BASE           0x08000000u
#define BL_BOOT_SIZE            0x4800u
#define BL_APP_START            0x08004800u

#define BL_FLASH_PAGE_SIZE      0x200u
#define BL_FLASH_PAGE_COUNT     128u
#define BL_FLASH_SIZE           (BL_FLASH_PAGE_SIZE * BL_FLASH_PAGE_COUNT)
#define BL_FLASH_END            (BL_FLASH_BASE + BL_FLASH_SIZE)

/* App code: pages 36..114; page 115 reserved for App calib (not erased by FF00) */
#define BL_APP_END_PAGE         114u
#define BL_APP_END              (BL_FLASH_BASE + ((BL_APP_END_PAGE + 1u) * BL_FLASH_PAGE_SIZE))

#define BL_ERASE_START_PAGE     ((BL_APP_START - BL_FLASH_BASE) / BL_FLASH_PAGE_SIZE)
#define BL_ERASE_END_PAGE       BL_APP_END_PAGE

#define BL_APP_CALIB_PAGE_INDEX 115u
#define BL_APP_CALIB_PAGE_ADDR  (BL_FLASH_BASE + (BL_APP_CALIB_PAGE_INDEX * BL_FLASH_PAGE_SIZE))

#define BL_SEC_NVM_PAGE_INDEX   116u
#define BL_SEC_NVM_PAGE_ADDR    (BL_FLASH_BASE + (BL_SEC_NVM_PAGE_INDEX * BL_FLASH_PAGE_SIZE))

#define BL_DID_NVM_PAGE_INDEX   117u
#define BL_DID_NVM_PAGE_ADDR    (BL_FLASH_BASE + (BL_DID_NVM_PAGE_INDEX * BL_FLASH_PAGE_SIZE))

#define BL_SEC_KEY_PAGE_INDEX   118u
#define BL_SEC_KEY_PAGE_ADDR    (BL_FLASH_BASE + (BL_SEC_KEY_PAGE_INDEX * BL_FLASH_PAGE_SIZE))

#define BL_DTC_START_PAGE       119u
#define BL_DTC_END_PAGE         126u
#define BL_DTC_PAGE_ADDR        (BL_FLASH_BASE + (BL_DTC_START_PAGE * BL_FLASH_PAGE_SIZE))
#define BL_DTC_SIZE             ((BL_DTC_END_PAGE - BL_DTC_START_PAGE + 1u) * BL_FLASH_PAGE_SIZE)

#define BL_APP_VALID_ADDR       (BL_FLASH_END - BL_FLASH_PAGE_SIZE)
#define BL_APP_VALID_MAGIC      0xAC32DA98u

#define BL_RAM_BASE             0x20000000u
#define BL_RAM_SIZE             0x2000u
#define BL_RAM_END              (BL_RAM_BASE + BL_RAM_SIZE)

#define BL_SEC_NVM_MAGIC        0x53434132u  /* 'SCA2' — page 116 fail counters */

/*
 * Soft-reset retained RAM (outside scatter RW_IRAM1 zero-init):
 *   0x20001FF0..0x20001FF7  SecAccess fail counters (8 B, mirror of NVM counts)
 *   0x20001FFC..0x20001FFF  DFU handoff magic (4 B)
 */
#define BL_SEC_RETAIN_ADDR      (BL_RAM_END - 16u)
#define BL_SEC_RETAIN_SIZE      8u
#define BL_SEC_RETAIN_MAGIC     0x53454641u  /* 'SEFA' */

#define BL_DFU_MODE_REG_ADDR    (BL_RAM_END - 4u)
/* App→Boot DFU handoff (10 02 / 11 01): one magic is enough */
#define BL_DFU_MODE_MAGIC         0xFE32CABEu

#define BL_RESET_DELAY_LOOPS      500000u

#endif /* ECU_MEMORY_H */
