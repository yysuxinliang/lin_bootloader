/**
 * @file sec_algo.h
 * @brief AES-128 CMAC security algorithm (shared with host tester)
 *
 * Placeholder secret (16 bytes):
 *   00 11 22 33 44 55 66 77 88 99 AA BB CC DD EE FF
 *
 * Key = AES-128-CMAC(Secret, Seed)
 *
 * Test vectors:
 *   Seed(all 0) -> Key 53 E1 07 B3 6E F2 C5 38 1B 62 D8 3D 46 BB 21 49
 *   Seed(01..10) -> Key 41 75 F2 1A 57 DB 98 63 64 25 A6 42 4C 60 21 C3
 */

#ifndef SEC_ALGO_H
#define SEC_ALGO_H

#include <stdint.h>

#define SEC_ALGO_SEED_LEN  16u
#define SEC_ALGO_KEY_LEN   16u

int sec_algo_compute_key(const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                         uint8_t au8KeyOut[SEC_ALGO_KEY_LEN]);

#endif /* SEC_ALGO_H */
