#ifndef BL_FLASH_H
#define BL_FLASH_H

#include <stdint.h>

void     bl_flash_init(void);

void     bl_flash_unlock(void);
void     bl_flash_lock(void);

uint8_t  bl_flash_erase_page(uint32_t u32PageAddr);
uint8_t  bl_flash_erase_app_sync(void);

uint8_t  bl_flash_program(uint32_t u32Addr, const uint8_t *pu8Data, uint32_t u32Len);
uint8_t  bl_flash_read(uint32_t u32Addr, uint8_t *pu8Data, uint32_t u32Len);

uint8_t  bl_flash_is_app_addr(uint32_t u32Addr, uint32_t u32Len);

uint8_t  bl_flash_is_did_nvm_addr(uint32_t u32Addr, uint32_t u32Len);

uint8_t  bl_flash_is_sec_nvm_addr(uint32_t u32Addr, uint32_t u32Len);

uint8_t  bl_flash_set_app_valid(uint8_t u8Valid);
uint8_t  bl_flash_is_app_valid(void);

#endif /* BL_FLASH_H */
