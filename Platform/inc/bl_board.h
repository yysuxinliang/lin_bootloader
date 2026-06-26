#ifndef BL_BOARD_H
#define BL_BOARD_H

#include <stdint.h>

void bl_board_init(void);
void bl_board_lin_gpio_init(void);
void bl_board_lin_uart_init(uint32_t baud);
void bl_board_lin_dma_rx_init(void);
void bl_board_lin_clk_cmd(uint8_t enable);
void bl_board_lin_irq_cmd(uint8_t enable);
void bl_board_lin_nvic_init(void);

#endif /* BL_BOARD_H */
