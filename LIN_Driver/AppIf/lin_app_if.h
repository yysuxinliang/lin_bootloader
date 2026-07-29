/**
 * @file    lin_app_if.h
 * @brief   LIN Driver -> APP layer callback interface
 *
 * LIN_Driver defines these callbacks and calls them when UDS diagnostic
 * commands arrive.  The APP layer overrides the default weak empty stubs
 * with its own implementations (e.g. clearing DTCs, disabling comm).
 *
 * Default empty stubs are in lin_app_if.c so the project links even when
 * the APP does not implement every callback.
 */

#ifndef LIN_APP_IF_H
#define LIN_APP_IF_H

#include <stdint.h>

/* ==================================================================
 * UDS 0x10  DiagnosticSessionControl
 *
 * Called AFTER diag_var_set_session() + diag_security_lock().
 * LIN_Driver has already switched the session internally; APP just
 * needs to react (e.g. stop motor on programming session).
 * ================================================================== */

/* 0x10 sub 0x01 — 返回默认会话 */
void lin_app_on_session_default(void);

/* 0x10 sub 0x02 — 进入编程会话（可在此调用 lin_app_on_ecu_reset 立即复位） */
void lin_app_on_session_programming(void);

/* 0x10 sub 0x03 — 进入扩展会话 */
void lin_app_on_session_extended(void);

/* ==================================================================
 * UDS 0x11  ECUReset
 *
 * Called BEFORE diag_reset_schedule() — APP saves parameters,
 * then LIN_Driver handles the delayed reset sequence.
 * ================================================================== */

/* 0x11 sub 0x01 — 硬复位（复位前保存参数、安全停机） */
void lin_app_on_ecu_reset(void);

/* ------------------------------------------------------------------
 * UDS 0x14  ClearDiagnosticInformation
 * Called after parameter validation — APP should clear all DTCs.
 * ------------------------------------------------------------------ */
void lin_app_on_clear_dtc(void);

/* ------------------------------------------------------------------
 * UDS 0x19  ReadDTCInformation — reserved hooks (stub: empty data)
 * Fill real DTC payload later; driver still sends minimal positive.
 * ------------------------------------------------------------------ */
void lin_app_on_rdti_01(uint8_t u8StatusMask);
void lin_app_on_rdti_02(uint8_t u8StatusMask);
void lin_app_on_rdti_04(uint8_t u8DtcHi, uint8_t u8DtcMid, uint8_t u8DtcLo, uint8_t u8RecNum);
void lin_app_on_rdti_06(uint8_t u8DtcHi, uint8_t u8DtcMid, uint8_t u8DtcLo, uint8_t u8RecNum);
void lin_app_on_rdti_0A(void);

/* ------------------------------------------------------------------
 * UDS 0x85  ControlDTCSetting
 * @param u8Enable   0x01 = DTC reporting ON, 0x02 = DTC reporting OFF
 * ------------------------------------------------------------------ */
void lin_app_on_dtc_setting(uint8_t u8Enable);

/* ==================================================================
 * UDS 0x28  CommunicationControl
 *
 * OEM App: only Extended (Phys/Func); no security.
 *   00 / 80 — enableRxAndTx
 *   03 / 83 — disableRxAndTx
 * ================================================================== */

/* 0x28 sub 0x00 — enableRxAndTx 恢复收发 */
void lin_app_on_comm_enable(void);

/* 0x28 sub 0x03 — disableRxAndTx 禁止收发 */
void lin_app_on_comm_disable(void);

/* ==================================================================
 * Non-diagnostic signal frame registration (generic, PID-independent)
 *
 * Call lin_app_register_signal_frame() inside lin_app_signal_init()
 * for each signal frame. LIN_Driver dispatches automatically.
 * ================================================================== */

/* Frame direction constants (match LIN_E_FRAME_DIR_ENUM in lin.h) */
#define LIN_APP_FRAME_DIR_TX  0  /* ECU transmits to master */
#define LIN_APP_FRAME_DIR_RX  1  /* ECU receives from master */

typedef void (*lin_signal_rx_fn)(uint8_t *pu8Data, uint8_t u8Len);
typedef void (*lin_signal_tx_fn)(uint8_t *pu8Data, uint8_t u8Len);

/* Register a signal frame slot.
 * u8Pid : raw frame ID (0x00-0x3B, not 0x3C/0x3D)
 * eDir  : LIN_APP_FRAME_DIR_TX or LIN_APP_FRAME_DIR_RX
 * pu8Buf: APP-provided buffer (static lifetime)
 * u8Len : data length (max 8)
 * rxFn  : called on RX (NULL if TX-only)
 * txFn  : called on TX (NULL if RX-only) */
void lin_app_register_signal_frame(uint8_t u8Pid, uint8_t eDir,
    uint8_t *pu8Buf, uint8_t u8Len,
    lin_signal_rx_fn rxFn, lin_signal_tx_fn txFn);

/* Call once after all registrations — APP signal frame init entry */
void lin_app_signal_init(void);

#endif /* LIN_APP_IF_H */
