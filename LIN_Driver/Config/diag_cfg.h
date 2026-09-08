/**
 * @file diag_cfg.h
 * UDS SID/NRC/session constants — SHARED by App and Boot.
 * Macro names keep BL_DIAG_* for now (batch rename later if needed).
 */

#ifndef DIAG_CFG_H
#define DIAG_CFG_H
#ifndef BL_DIAG_CFG_H
#define BL_DIAG_CFG_H

#include <stdint.h>

#define BL_DIAG_SID_SESSION_CONTROL   0x10u
#define BL_DIAG_SID_CLEAR_DTC         0x14u
#define BL_DIAG_SID_READ_DTC_INFO     0x19u
#define BL_DIAG_SID_COMM_CONTROL      0x28u
#define BL_DIAG_SID_ECU_RESET         0x11u
#define BL_DIAG_SID_CONTROL_DTC       0x85u
#define BL_DIAG_SID_ROUTINE_CONTROL   0x31u
#define BL_DIAG_SID_REQUEST_DOWNLOAD  0x34u
#define BL_DIAG_SID_TRANSFER_DATA     0x36u
#define BL_DIAG_SID_TRANSFER_EXIT     0x37u
#define BL_DIAG_SID_TESTER_PRESENT    0x3Eu
#define BL_DIAG_SID_SECURITY_ACCESS   0x27u
#define BL_DIAG_SID_READ_DATA_BY_ID   0x22u
#define BL_DIAG_SID_WRITE_DATA_BY_ID  0x2Eu
#define BL_DIAG_SID_IO_CONTROL        0x2Fu

/* Host prepends control byte before DID: 0x00=respond, 0x80=suppress positive */
#define BL_DIAG_DID_CTRL_RESPOND      0x00u
#define BL_DIAG_DID_CTRL_SUPPRESS     0x80u

#define BL_DIAG_SEC_SUBFUNC_REQ_SEED      0x01u  /* Level1 requestSeed */
#define BL_DIAG_SEC_SUBFUNC_SEND_KEY      0x02u  /* Level1 sendKey */
#define BL_DIAG_SEC_SUBFUNC_REQ_SEED_L3   0x11u  /* Level3 requestSeed (OEM programming) */
#define BL_DIAG_SEC_SUBFUNC_SEND_KEY_L3   0x12u  /* Level3 sendKey (OEM programming) */
#define BL_DIAG_SEC_SEED_LEN              16u
#define BL_DIAG_SEC_KEY_LEN               16u

#define BL_DIAG_SEC_LEVEL_1               1u
#define BL_DIAG_SEC_LEVEL_3               3u

#define BL_DIAG_SEC_MAX_FAIL_COUNT        3u
#define BL_DIAG_SEC_LOCKOUT_MS            180000u  /* 3 min */
#define BL_DIAG_SEC_LOCKOUT_SEC           180u

#define BL_DIAG_SUBFUNC_DEFAULT_SESSION  0x01u
#define BL_DIAG_SUBFUNC_PROG_SESSION     0x02u
#define BL_DIAG_SUBFUNC_EXT_SESSION      0x03u

#define BL_DIAG_RSID_SESSION_CONTROL     0x50u
#define BL_DIAG_RSID_CLEAR_DTC           0x54u
#define BL_DIAG_RSID_READ_DTC_INFO       0x59u
#define BL_DIAG_RSID_COMM_CONTROL        0x68u
#define BL_DIAG_RSID_TESTER_PRESENT      0x7Eu
#define BL_DIAG_RSID_CONTROL_DTC         0xC5u
#define BL_DIAG_RSID_IO_CONTROL          0x6Fu
#define BL_DIAG_SUBFUNC_HARD_RESET       0x01u

#define BL_DIAG_ROUTINE_ERASE            0xFF00u  /* eraseMemory */
#define BL_DIAG_ROUTINE_CHECK_DEP        0xFF01u  /* checkProgrammingDependencies */
#define BL_DIAG_ROUTINE_CRC_CHECK        0xDFFFu  /* checkProgrammingIntegrity */
#define BL_DIAG_ROUTINE_SEC_SIGN         0xDD02u  /* security signature check (stub) */
#define BL_DIAG_ROUTINE_STAY_IN_BOOT     0xDD01u  /* stayInBoot (Boot only; App ROOR) */
#define BL_DIAG_ROUTINE_PROG_COND        0x0203u  /* programming condition check (App) */

#define BL_DIAG_IO_DID_FAN_RUN           0x0200u  /* FANrun — ShortTermAdjustment (App) */
#define BL_DIAG_IO_SUBFUNC_SHORT_TERM    0x03u
#define BL_DIAG_IO_0200_03_REQ_LEN       4u       /* after SID: DID(2)+subFunc(1)+state(1) */

/* ISO 14229: P2=50ms (1ms/LSB), P2*=5000ms (10ms/LSB => 500) */
#define BL_DIAG_P2_ENCODE_HI          0x00u
#define BL_DIAG_P2_ENCODE_LO          0x32u
#define BL_DIAG_P2_STAR_ENCODE_HI     0x01u
#define BL_DIAG_P2_STAR_ENCODE_LO     0xF4u

/* LIN: discard pending diag TX if first 3D arrives after this (P2_ECU_max). */
#define BL_DIAG_P2_ECU_MAX_MS         500u

#define BL_DIAG_S3_TIMEOUT_MS         5000u

/* maxNumberOfBlockLength: SID(1)+BSC(1)+data; 0x0202 => 512 data bytes/block */
#define BL_DIAG_DOWNLOAD_MAX_BLOCK_LEN  0x0202u
#define BL_DIAG_DOWNLOAD_BLOCK_STRIDE     (BL_DIAG_DOWNLOAD_MAX_BLOCK_LEN - 2u)

#define BL_DIAG_ROUTINE_ACK           0x00u
#define BL_DIAG_ROUTINE_NACK          0x01u

#define BL_DIAG_NRC_GR                0x10u
#define BL_DIAG_NRC_SNS               0x11u
#define BL_DIAG_NRC_SFNS              0x12u
#define BL_DIAG_NRC_IMLOIF            0x13u
#define BL_DIAG_NRC_CNC               0x22u
#define BL_DIAG_NRC_RSE               0x24u
#define BL_DIAG_NRC_IK                0x35u
#define BL_DIAG_NRC_ENOA              0x36u  /* exceededNumberOfAttempts */
#define BL_DIAG_NRC_RTDNE             0x37u  /* requiredTimeDelayNotExpired */
#define BL_DIAG_NRC_SAD                0x33u
#define BL_DIAG_NRC_ROOR              0x31u
#define BL_DIAG_NRC_RCRRP             0x78u
#define BL_DIAG_NRC_WBSC              0x73u
#define BL_DIAG_NRC_GPF               0x72u
#define BL_DIAG_NRC_SFNSIAS           0x7Eu  /* subFunctionNotSupportedInActiveSession */
#define BL_DIAG_NRC_SNSIAS            0x7Fu

#endif /* BL_DIAG_CFG_H */
#endif /* DIAG_CFG_H */
