#ifndef BL_MEMORY_H
#define BL_MEMORY_H

#define BL_FLASH_BASE           0x08000000u
#define BL_BOOT_SIZE            0x4000u
#define BL_APP_START            0x08004000u

#define BL_FLASH_PAGE_SIZE      0x200u
#define BL_FLASH_PAGE_COUNT     128u
#define BL_FLASH_SIZE           (BL_FLASH_PAGE_SIZE * BL_FLASH_PAGE_COUNT)
#define BL_FLASH_END            (BL_FLASH_BASE + BL_FLASH_SIZE)

#define BL_ERASE_START_PAGE     ((BL_APP_START - BL_FLASH_BASE) / BL_FLASH_PAGE_SIZE)
#define BL_ERASE_END_PAGE       (BL_FLASH_PAGE_COUNT - 2u)
#define BL_APP_VALID_ADDR       (BL_FLASH_END - BL_FLASH_PAGE_SIZE)

#define BL_APP_VALID_MAGIC      0xAC32DA98u

#define BL_RAM_BASE             0x20000000u
#define BL_RAM_SIZE             0x2000u
#define BL_RAM_END              (BL_RAM_BASE + BL_RAM_SIZE)

#define BL_DFU_MODE_REG_ADDR    (BL_RAM_END - 4u)
#define BL_DFU_MODE_MAGIC         0xFE32CABEu

#define BL_RESET_DELAY_LOOPS      500000u

#endif /* BL_MEMORY_H */
