#ifndef LIN_VAR_H
#define LIN_VAR_H

#include "bl_cfg.h"
#include "lin_driver.h"

/** Init TP + frame slots + slave hardware; does not enable LIN RX/TX yet. */
void lin_var_init(void);

/** Enable LIN slave (call after any pending TX is queued, e.g. Boot 50 02). */
void lin_var_start(void);

/** Peek TP TX FIFO into 3D last-cache so empty-FIFO path can replay (avoid all-FF). */
void lin_var_prime_tx3d_from_tp(void);

void lin_var_poll(void);
/** 1 = TP TX FIFO empty and no 3D response still on the LIN bus. */
uint8_t lin_var_tx_bus_idle(void);
void lin_var_on_s3_timeout(void);
void lin_var_recover(void);
LIN_S_SLAVE_HANDLE_STRU *lin_var_get_slave_handle(void);

#endif /* LIN_VAR_H */
