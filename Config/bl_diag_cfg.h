#ifndef BL_DIAG_CFG_H
#define BL_DIAG_CFG_H

#include <stdint.h>

#define BL_DIAG_SID_SESSION_CONTROL   0x10u
#define BL_DIAG_SID_TESTER_PRESENT    0x3Eu

#define BL_DIAG_SUBFUNC_DEFAULT_SESSION  0x01u
#define BL_DIAG_SUBFUNC_PROG_SESSION     0x02u

/* ISO 14229: P2=50ms (1ms/LSB), P2*=5000ms (10ms/LSB => 500) */
#define BL_DIAG_P2_ENCODE_HI          0x00u
#define BL_DIAG_P2_ENCODE_LO          0x32u
#define BL_DIAG_P2_STAR_ENCODE_HI     0x01u
#define BL_DIAG_P2_STAR_ENCODE_LO     0xF4u

#define BL_DIAG_S3_TIMEOUT_MS         5000u

#define BL_DIAG_NRC_GR                0x10u
#define BL_DIAG_NRC_SNS               0x11u
#define BL_DIAG_NRC_SFNS              0x12u
#define BL_DIAG_NRC_IMLOIF            0x13u
#define BL_DIAG_NRC_SNSIAS            0x7Fu

#endif /* BL_DIAG_CFG_H */
