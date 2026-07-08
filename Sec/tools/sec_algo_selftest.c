/**
 * Host self-test: gcc sec_algo_selftest.c ../src/sec_algo.c ../src/aes.c -I../inc -o sec_algo_selftest
 * Run: ./sec_algo_selftest  (expect exit 0)
 */
#include "sec_algo.h"
#include <stdio.h>
#include <string.h>

static int bytes_eq(const uint8_t *a, const uint8_t *b, unsigned n)
{
  unsigned i;
  for (i = 0u; i < n; i++)
    if (a[i] != b[i])
      return 0;
  return 1;
}

int main(void)
{
  static const uint8_t seed[16] = {
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
      0x09, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06
  };
  static const uint8_t expect[16] = {
      0xB5, 0x83, 0xEF, 0xB0, 0xBA, 0xB8, 0xF7, 0xD6,
      0x74, 0x7E, 0x69, 0xA2, 0x05, 0x32, 0x17, 0x81
  };
  uint8_t key[16];
  unsigned i;

  if (sec_algo_compute_key(seed, key) != 0)
  {
    printf("FAIL: sec_algo_compute_key returned error\n");
    return 1;
  }

  if (!bytes_eq(key, expect, 16u))
  {
    printf("FAIL: EFM level1 vector mismatch\n");
    printf("  got: ");
    for (i = 0u; i < 16u; i++)
      printf("%02X ", key[i]);
    printf("\n  exp: ");
    for (i = 0u; i < 16u; i++)
      printf("%02X ", expect[i]);
    printf("\n");
    return 2;
  }

  printf("PASS: EFM level1 CMAC vector OK\n");
  return 0;
}
