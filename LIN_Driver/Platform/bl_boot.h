#ifndef BL_BOOT_H
#define BL_BOOT_H

#include <stdint.h>

uint8_t  bl_boot_try_run_app(void);
uint8_t  bl_boot_check_app_valid(void);
void     bl_boot_jump_app(void);
void     bl_boot_reset_system(void);

/** 1 if Boot stayed because App DFU magic was set (10 02 / DFU path). */
uint8_t  bl_boot_came_from_app(void);

/**
 * After stay-in-boot (call after LIN/TP init, before lin_var_start):
 * Programming session + queue 50 02 for next 3D poll, clear DFU magic.
 */
void     bl_boot_on_stay(void);

#endif /* BL_BOOT_H */
