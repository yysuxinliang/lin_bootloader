/**
 * @file    lin_app_if.h
 * @brief   LIN Driver -> APP layer callback interface
 *
 * Naming: lin_app_on_<SID>_<sub>_<semantic>
 *   e.g. lin_app_on_10_01_default_session  == UDS 0x10 sub 0x01
 *
 * Called when UDS diagnostic commands arrive after driver-side checks.
 * APP overrides weak empty stubs in lin_app_if.c.
 */

#ifndef LIN_APP_IF_H
#define LIN_APP_IF_H

#include <stdint.h>

/* ==================================================================
 * UDS 0x10  DiagnosticSessionControl
 *
 * Called AFTER diag_var_set_session() + diag_security_lock().
 * ================================================================== */

/* 10 01 — defaultSession */
void lin_app_on_10_01_default_session(void);

/* 10 02 — programmingSession（App：停机后由 diag_session 写魔数进 Boot） */
void lin_app_on_10_02_programming_session(void);

/* 10 03 — extendedDiagnosticSession */
void lin_app_on_10_03_extended_session(void);

/* ==================================================================
 * UDS 0x11  ECUReset
 *
 * Called BEFORE / as part of reset path — APP may save params / stop safely.
 * ================================================================== */

/* 11 01 — hardReset */
void lin_app_on_11_01_hard_reset(void);

/* ==================================================================
 * UDS 0x14  ClearDiagnosticInformation
 * ================================================================== */

/* 14 — clearDiagnosticInformation */
void lin_app_on_14_clear_diagnostic_info(void);

/* ==================================================================
 * UDS 0x19  ReadDTCInformation
 * Fill positive response payload (from sub-function byte) into pu8Out.
 * Return length written; 0 => driver uses minimal stub response.
 * ================================================================== */

/* 19 01 — reportNumberOfDTCByStatusMask */
uint16_t lin_app_on_19_01_number_of_dtc_by_status_mask(uint8_t u8StatusMask,
                                                       uint8_t *pu8Out,
                                                       uint16_t u16Max);

/* 19 02 — reportDTCByStatusMask */
uint16_t lin_app_on_19_02_dtc_by_status_mask(uint8_t u8StatusMask,
                                             uint8_t *pu8Out,
                                             uint16_t u16Max);

/* 19 04 — reportDTCSnapshotRecordByDTCNumber */
uint16_t lin_app_on_19_04_snapshot_record_by_dtc(uint8_t u8DtcHi,
                                                 uint8_t u8DtcMid,
                                                 uint8_t u8DtcLo,
                                                 uint8_t u8RecNum,
                                                 uint8_t *pu8Out,
                                                 uint16_t u16Max);

/* 19 06 — reportDTCExtendedDataRecordByDTCNumber */
uint16_t lin_app_on_19_06_extended_data_by_dtc(uint8_t u8DtcHi,
                                               uint8_t u8DtcMid,
                                               uint8_t u8DtcLo,
                                               uint8_t u8RecNum,
                                               uint8_t *pu8Out,
                                               uint16_t u16Max);

/* 19 0A — reportSupportedDTCs */
uint16_t lin_app_on_19_0A_supported_dtc(uint8_t *pu8Out, uint16_t u16Max);

/* ==================================================================
 * UDS 0x28  CommunicationControl
 *
 * OEM App: only Extended (Phys/Func); no security.
 *   00 / 80 — enableRxAndTx
 *   03 / 83 — disableRxAndTx
 * ================================================================== */

/* 28 00 — enableRxAndTx */
void lin_app_on_28_00_enable_rx_tx(void);

/* 28 03 — disableRxAndTx */
void lin_app_on_28_03_disable_rx_tx(void);

/* ==================================================================
 * UDS 0x31  RoutineControl — RID 0x0203 programmingConditions
 *
 * Return BL_DIAG_ROUTINE_ACK (0x00) or BL_DIAG_ROUTINE_NACK (0x01).
 * App: motor stopped + output zero + Standby + no OV/UV/OT.
 * Boot weak stub: ACK (no actuator).
 * ================================================================== */

uint8_t lin_app_on_31_0203_prog_cond_check(void);

/* ==================================================================
 * UDS 0x85  ControlDTCSetting
 * @param u8Enable   0x01 = ON, 0x02 = OFF
 * ================================================================== */

void lin_app_on_85_control_dtc_setting(uint8_t u8Enable);

/* ==================================================================
 * UDS 0x2F  InputOutputControlByIdentifier — DID 0x0200 FANrun
 * ShortTermAdjustment (03): u8DutyPct 0..100 (%), no security.
 * ================================================================== */

void lin_app_on_2f_0200_short_term_adjust(uint8_t u8DutyPct);

/* ==================================================================
 * UDS 0x22 / 0x2E — DID F201 (App OV/UV/OT calib)
 * Return codes align with diag_did_read/write (0=ok, 1=arg, 2=ROOR, 4=GPF)
 * ================================================================== */

uint8_t lin_app_on_22_f201_read(uint8_t *pu8Buf, uint8_t *pu8Len);
uint8_t lin_app_on_2e_f201_write(const uint8_t *pu8Buf, uint8_t u8Len);
uint8_t lin_app_on_2e_f201_is_writable(void);

/* ==================================================================
 * Non-diagnostic signal frame registration (generic, PID-independent)
 * ================================================================== */

#define LIN_APP_FRAME_DIR_TX  0  /* ECU transmits to master */
#define LIN_APP_FRAME_DIR_RX  1  /* ECU receives from master */

typedef void (*lin_signal_rx_fn)(uint8_t *pu8Data, uint8_t u8Len);
typedef void (*lin_signal_tx_fn)(uint8_t *pu8Data, uint8_t u8Len);

void lin_app_register_signal_frame(uint8_t u8Pid, uint8_t eDir,
    uint8_t *pu8Buf, uint8_t u8Len,
    lin_signal_rx_fn rxFn, lin_signal_tx_fn txFn);

void lin_app_signal_init(void);

#endif /* LIN_APP_IF_H */
