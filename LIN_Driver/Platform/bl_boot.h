#ifndef BL_BOOT_H
#define BL_BOOT_H

#include <stdint.h>

uint8_t  bl_boot_try_run_app(void);
uint8_t  bl_boot_check_app_valid(void);
void     bl_boot_jump_app(void);
void     bl_boot_reset_system(void);

/** If App valid, jump immediately; else stay in Boot. */
void     bl_boot_try_jump_if_app_valid(void);
/** After 10 01 50 xx: wait TX empty (or timeout) then try_jump_if_app_valid. */
void     bl_boot_schedule_jump_after_tx(void);
/** Poll pending jump (call from main loop). */
void     bl_boot_jump_task(void);

/** Read DFU magic into flag before BSS/init may wipe 0x20001FFC. */
void     bl_boot_capture_dfu(void);

/** 1 if Boot stayed because App DFU magic was set (10 02 / DFU path). */
uint8_t  bl_boot_came_from_app(void);

/**
 * After stay-in-boot (call after LIN/TP init, before lin_var_start):
 * Programming session + queue 50 02 for next 3D poll, clear DFU magic.
 */
void     bl_boot_on_stay(void);

#endif /* BL_BOOT_H */
