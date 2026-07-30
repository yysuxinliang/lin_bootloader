/**
 * @file ecu_memory.h
 * @brief ECU Flash/RAM layout — SHARED by App and Boot (not Boot-only).
 *
 * Shared App/Boot Flash/RAM map. Macro names keep BL_* prefix for now.
 *
 * Flash map (64 KB, 128 x 512 B pages):
 *   Boot        0x08000000..0x08003FFF  pages   0..31   (16 KB)
 *   App         0x08004000..0x0800E7FF  pages  32..115  (42 KB)  FF00 erase
 *   App calib   0x0800E800..0x0800E9FF  page  116       (0.5 KB)
 *   DID NVM     0x0800EA00..0x0800EBFF  page  117       (0.5 KB)
 *   Sec key     0x0800EC00..0x0800EDFF  page  118       (0.5 KB)
 *   DTC         0x0800EE00..0x0800FDFF  pages 119..126  (4 KB)
 *   App Valid   0x0800FE00..0x0800FFFF  page  127       (0.5 KB)
 */

#ifndef ECU_MEMORY_H
#define ECU_MEMORY_H

#define BL_FLASH_BASE           0x08000000u
#define BL_BOOT_SIZE            0x4000u
#define BL_APP_START            0x08004000u

#define BL_FLASH_PAGE_SIZE      0x200u
#define BL_FLASH_PAGE_COUNT     128u
#define BL_FLASH_SIZE           (BL_FLASH_PAGE_SIZE * BL_FLASH_PAGE_COUNT)
#define BL_FLASH_END            (BL_FLASH_BASE + BL_FLASH_SIZE)

/* App code: pages 32..115; first reserved page after App is calib (116) */
#define BL_APP_END_PAGE         115u
#define BL_APP_END              (BL_FLASH_BASE + ((BL_APP_END_PAGE + 1u) * BL_FLASH_PAGE_SIZE))

#define BL_ERASE_START_PAGE     ((BL_APP_START - BL_FLASH_BASE) / BL_FLASH_PAGE_SIZE)
#define BL_ERASE_END_PAGE       BL_APP_END_PAGE

#define BL_APP_CALIB_PAGE_INDEX 116u
#define BL_APP_CALIB_PAGE_ADDR  (BL_FLASH_BASE + (BL_APP_CALIB_PAGE_INDEX * BL_FLASH_PAGE_SIZE))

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

#define BL_DFU_MODE_REG_ADDR    (BL_RAM_END - 4u)
/* App→Boot DFU handoff (10 02 / 11 01): one magic is enough */
#define BL_DFU_MODE_MAGIC         0xFE32CABEu

#define BL_RESET_DELAY_LOOPS      500000u

#endif /* ECU_MEMORY_H */
