#ifndef BL_TIMER_H
#define BL_TIMER_H

#include <stdint.h>

void     bl_timer_init(void);
uint32_t bl_timer_get_ms(void);
uint32_t bl_timer_get_cpu_hz(void);
void     bl_timer_1ms_isr(void);
void     bl_clock_print_info(void);

#endif /* BL_TIMER_H */
