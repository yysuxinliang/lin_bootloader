/**
 * @file sec_algo.h
 * @brief AES-128 CMAC security algorithm (EFM Level1 + Level3)
 *
 * Level1 (27 01/02):
 *   Secret: EC 8E 26 14 98 D2 C6 35 77 B1 F5 84 34 BA 56 2B
 *   Seed:   01 02 03 04 05 06 07 08 09 00 01 02 03 04 05 06
 *   Key:    B5 83 EF B0 BA B8 F7 D6 74 7E 69 A2 05 32 17 81
 *
 * Level3 (27 11/12):
 *   Secret: 06 71 67 0F EC 88 09 BB 74 90 56 E4 0B CD D7 FC
 *   Seed:   01 02 03 04 05 06 07 08 09 00 01 02 03 04 05 06
 *   Key:    00 F8 6A 2F 80 28 E8 D0 E6 5D FA 3F 15 24 36 C4
 *
 * Key = AES-128-CMAC(Secret, Seed)
 */

#ifndef SEC_ALGO_H
#define SEC_ALGO_H

#include <stdint.h>

#define SEC_ALGO_SEED_LEN  16u
#define SEC_ALGO_KEY_LEN   16u

#define SEC_ALGO_LEVEL_1   1u
#define SEC_ALGO_LEVEL_3   3u

/** Level1 only (backward compatible). */
int sec_algo_compute_key(const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                         uint8_t au8KeyOut[SEC_ALGO_KEY_LEN]);

/** Level1 or Level3. */
int sec_algo_compute_key_level(uint8_t u8Level,
                               const uint8_t au8Seed[SEC_ALGO_SEED_LEN],
                               uint8_t au8KeyOut[SEC_ALGO_KEY_LEN]);

#endif /* SEC_ALGO_H */
