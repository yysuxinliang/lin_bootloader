#ifndef BL_SYSTEM_H
#define BL_SYSTEM_H

#include <stdint.h>

/**
 * Debug UART1 (PA2 TX / PA3 RX @ 256000).
 * Call bl_dbg_init() before first print (e.g. before bl_boot_try_run_app).
 */
void bl_dbg_init(void);
void bl_dbg_putc(char c);
void bl_dbg_print_str(const char *ps);
void bl_dbg_print_u32_hex(uint32_t u32Val);

#endif /* BL_SYSTEM_H */
