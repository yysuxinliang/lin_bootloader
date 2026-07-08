#ifndef BL_DIAG_CFG_H
#define BL_DIAG_CFG_H

#include <stdint.h>

#define BL_DIAG_SID_SESSION_CONTROL   0x10u
#define BL_DIAG_SID_CLEAR_DTC         0x14u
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

/* Host prepends control byte before DID: 0x00=respond, 0x80=suppress positive */
#define BL_DIAG_DID_CTRL_RESPOND      0x00u
#define BL_DIAG_DID_CTRL_SUPPRESS     0x80u

#define BL_DIAG_SEC_SUBFUNC_REQ_SEED  0x01u
#define BL_DIAG_SEC_SUBFUNC_SEND_KEY  0x02u
#define BL_DIAG_SEC_SEED_LEN          16u
#define BL_DIAG_SEC_KEY_LEN           16u

#define BL_DIAG_SUBFUNC_DEFAULT_SESSION  0x01u
#define BL_DIAG_SUBFUNC_PROG_SESSION     0x02u
#define BL_DIAG_SUBFUNC_EXT_SESSION      0x03u

#define BL_DIAG_RSID_SESSION_CONTROL     0x50u
#define BL_DIAG_RSID_CLEAR_DTC           0x54u
#define BL_DIAG_RSID_COMM_CONTROL        0x68u
#define BL_DIAG_RSID_CONTROL_DTC         0xC5u
#define BL_DIAG_SUBFUNC_HARD_RESET       0x01u

#define BL_DIAG_ROUTINE_ERASE            0xFF00u
#define BL_DIAG_ROUTINE_CHECK_APP        0xFF01u
#define BL_DIAG_ROUTINE_CRC_CHECK        0x0202u

/* ISO 14229: P2=50ms (1ms/LSB), P2*=5000ms (10ms/LSB => 500) */
#define BL_DIAG_P2_ENCODE_HI          0x00u
#define BL_DIAG_P2_ENCODE_LO          0x32u
#define BL_DIAG_P2_STAR_ENCODE_HI     0x01u
#define BL_DIAG_P2_STAR_ENCODE_LO     0xF4u

#define BL_DIAG_S3_TIMEOUT_MS         5000u

#define BL_DIAG_DOWNLOAD_MAX_BLOCK_LEN  0x0082u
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
#define BL_DIAG_NRC_SAD                0x33u
#define BL_DIAG_NRC_ROOR              0x31u
#define BL_DIAG_NRC_RCRRP             0x78u
#define BL_DIAG_NRC_WBSC              0x73u
#define BL_DIAG_NRC_GPF               0x72u
#define BL_DIAG_NRC_SNSIAS            0x7Fu

#endif /* BL_DIAG_CFG_H */
