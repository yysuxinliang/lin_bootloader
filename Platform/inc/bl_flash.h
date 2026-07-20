#ifndef BL_FLASH_H
#define BL_FLASH_H

#include <stdint.h>

typedef enum BL_E_FLASH_STATE_ENUM_
{
  BL_FLASH_IDLE = 0,
  BL_FLASH_BUSY_ERASE,
  BL_FLASH_BUSY_PROGRAM,
  BL_FLASH_DONE,
  BL_FLASH_ERROR
} BL_E_FLASH_STATE_ENUM;

void     bl_flash_init(void);
void     bl_flash_poll(void);

BL_E_FLASH_STATE_ENUM bl_flash_get_state(void);
uint8_t  bl_flash_get_last_error(void);

void     bl_flash_unlock(void);
void     bl_flash_lock(void);

void     bl_flash_reset_idle(void);
uint8_t  bl_flash_is_busy(void);

uint8_t  bl_flash_erase_page(uint32_t u32PageAddr);
uint8_t  bl_flash_erase_app_sync(void);

uint8_t  bl_flash_program(uint32_t u32Addr, const uint8_t *pu8Data, uint32_t u32Len);
uint8_t  bl_flash_read(uint32_t u32Addr, uint8_t *pu8Data, uint32_t u32Len);

uint8_t  bl_flash_is_app_addr(uint32_t u32Addr, uint32_t u32Len);

uint8_t  bl_flash_is_did_nvm_addr(uint32_t u32Addr, uint32_t u32Len);

uint8_t  bl_flash_erase_app_start(void);
uint8_t  bl_flash_program_start(uint32_t u32Addr, const uint8_t *pu8Data, uint32_t u32Len);

uint8_t  bl_flash_set_app_valid(uint8_t u8Valid);
uint8_t  bl_flash_is_app_valid(void);

#endif /* BL_FLASH_H */
