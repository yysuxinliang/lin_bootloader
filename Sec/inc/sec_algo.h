/**
 * @file sec_algo.h
 * @brief AES-128 CMAC security algorithm (EFM level1, 27 01/02)
 *
 * Secret (16 bytes):
 *   EC 8E 26 14 98 D2 C6 35 77 B1 F5 84 34 BA 56 2B
 *
 * Key = AES-128-CMAC(Secret, Seed)
 *
 * Manufacturer test vector:
 *   Seed: 01 02 03 04 05 06 07 08 09 00 01 02 03 04 05 06
 *   Key:  B5 83 EF B0 BA B8 F7 D6 74 7E 69 A2 05 32 17 81
 */

#ifndef SEC_ALGO_H
#define SEC_ALGO_H

#include <stdint.h>

#define SEC_ALGO_SEED_LEN  16u
#define SEC_ALGO_KEY_LEN   16u

int sec_algo_compute_key(const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                         uint8_t au8KeyOut[SEC_ALGO_KEY_LEN]);

#endif /* SEC_ALGO_H */
