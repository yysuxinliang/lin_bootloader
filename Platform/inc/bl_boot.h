#ifndef BL_BOOT_H
#define BL_BOOT_H

#include <stdint.h>

uint8_t  bl_boot_try_run_app(void);
uint8_t  bl_boot_check_app_valid(void);
void     bl_boot_jump_app(void);
void     bl_boot_reset_system(void);

#endif /* BL_BOOT_H */
