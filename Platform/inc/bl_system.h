#ifndef BL_SYSTEM_H
#define BL_SYSTEM_H

#include <stdint.h>

void bl_dbg_uart_init(void);
void bl_dbg_putc(char c);
void bl_dbg_print_str(const char *str);
void bl_dbg_print_hex(const uint8_t *data, uint8_t len);
void bl_dbg_print_hex32(uint32_t val);
void bl_dbg_print_u32(uint32_t val);

#endif /* BL_SYSTEM_H */
