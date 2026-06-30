#ifndef BL_CRC_H
#define BL_CRC_H

#include <stdint.h>

void     bl_crc32_reset(void);
uint32_t bl_crc32_get(void);
void     bl_crc32_feed(const uint8_t *pu8Data, uint32_t u32Len);
void     bl_crc32_feed_flash(uint32_t u32Addr, uint32_t u32Len);

#endif /* BL_CRC_H */
