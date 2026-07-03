#include "bl_flash.h"
#include "bl_memory.h"
#include "bl_build.h"
#include "bl_dbg_lite.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "lcm32f039_flash.h"
#include <string.h>

static BL_E_FLASH_STATE_ENUM s_eFlashState;
static uint8_t               s_u8FlashError;
static uint8_t               s_u8ErasePageIdx;
static uint32_t              s_u32ProgAddr;
static const uint8_t        *s_pu8ProgData;
static uint32_t              s_u32ProgLen;
static uint32_t              s_u32ProgOffset;

static uint8_t bl_flash_map_error(FLASH_Status eStatus)
{
  if (eStatus == FLASH_COMPLETE)
    return 0u;
  if (eStatus == FLASH_ERROR_WRP)
    return 1u;
  if (eStatus == FLASH_ERROR_PROGRAM)
    return 2u;
  if (eStatus == FLASH_TIMEOUT)
    return 3u;
  return 4u;
}

static uint8_t bl_flash_is_page_aligned(uint32_t u32Addr)
{
  return (uint8_t)((u32Addr & (BL_FLASH_PAGE_SIZE - 1u)) == 0u);
}

void bl_flash_init(void)
{
  s_eFlashState    = BL_FLASH_IDLE;
  s_u8FlashError   = 0u;
  s_u8ErasePageIdx = 0u;
  s_u32ProgAddr    = 0u;
  s_pu8ProgData    = 0;
  s_u32ProgLen     = 0u;
  s_u32ProgOffset  = 0u;
}

BL_E_FLASH_STATE_ENUM bl_flash_get_state(void)
{
  return s_eFlashState;
}

uint8_t bl_flash_get_last_error(void)
{
  return s_u8FlashError;
}

void bl_flash_unlock(void)
{
  FLASH_Unlock();
}

void bl_flash_lock(void)
{
  FLASH_Lock();
}

uint8_t bl_flash_is_app_addr(uint32_t u32Addr, uint32_t u32Len)
{
  uint32_t u32End;

  if (u32Len == 0u)
    return 0u;

  u32End = u32Addr + u32Len - 1u;
  if (u32Addr < BL_APP_START)
    return 0u;
  if (u32End >= BL_APP_VALID_ADDR)
    return 0u;
  return 1u;
}

uint8_t bl_flash_erase_page(uint32_t u32PageAddr)
{
  FLASH_Status eStatus;

  if (!bl_flash_is_page_aligned(u32PageAddr))
    return 5u;
  if (!bl_flash_is_app_addr(u32PageAddr, 1u))
    return 6u;

  /* Keep IRQ enabled during FLASH_WaitForLastOperation so LIN 3D can respond. */
  bl_flash_unlock();
  eStatus = FLASH_ErasePage(u32PageAddr);
  bl_flash_lock();

  return bl_flash_map_error(eStatus);
}

uint8_t bl_flash_erase_app_sync(void)
{
  uint8_t u8Page;

  for (u8Page = (uint8_t)BL_ERASE_START_PAGE; u8Page <= (uint8_t)BL_ERASE_END_PAGE; u8Page++)
  {
    uint8_t u8Err;

    u8Err = bl_flash_erase_page(BL_FLASH_BASE + ((uint32_t)u8Page * BL_FLASH_PAGE_SIZE));
    if (u8Err != 0u)
      return u8Err;
  }
  return 0u;
}

uint8_t bl_flash_program(uint32_t u32Addr, const uint8_t *pu8Data, uint32_t u32Len)
{
  uint32_t u32Idx;
  FLASH_Status eStatus = FLASH_COMPLETE;

  if ((pu8Data == 0) || (u32Len == 0u))
    return 7u;
  if (!bl_flash_is_app_addr(u32Addr, u32Len))
    return 6u;
  if ((u32Addr & 0x01u) != 0u)
    return 8u;

  bl_flash_unlock();

  for (u32Idx = 0u; u32Idx < u32Len; u32Idx += 2u)
  {
    uint16_t u16HalfWord;
    uint32_t u32WriteAddr = u32Addr + u32Idx;

    if ((u32Idx + 1u) < u32Len)
      u16HalfWord = (uint16_t)((uint16_t)pu8Data[u32Idx] | ((uint16_t)pu8Data[u32Idx + 1u] << 8));
    else
      u16HalfWord = (uint16_t)((uint16_t)pu8Data[u32Idx] | 0xFF00u);

    eStatus = FLASH_ProgramHalfWord(u32WriteAddr, u16HalfWord);
    if (eStatus != FLASH_COMPLETE)
      break;
  }

  bl_flash_lock();

  return bl_flash_map_error(eStatus);
}

uint8_t bl_flash_read(uint32_t u32Addr, uint8_t *pu8Data, uint32_t u32Len)
{
  uint32_t u32Idx;

  if ((pu8Data == 0) || (u32Len == 0u))
    return 7u;
  if (!bl_flash_is_app_addr(u32Addr, u32Len))
    return 6u;

  for (u32Idx = 0u; u32Idx < u32Len; u32Idx++)
    pu8Data[u32Idx] = *(const volatile uint8_t *)(u32Addr + u32Idx);

  return 0u;
}

void bl_flash_reset_idle(void)
{
  s_eFlashState    = BL_FLASH_IDLE;
  s_u8FlashError   = 0u;
  s_u8ErasePageIdx = 0u;
  s_u32ProgAddr    = 0u;
  s_pu8ProgData    = 0;
  s_u32ProgLen     = 0u;
  s_u32ProgOffset  = 0u;
}

uint8_t bl_flash_is_busy(void)
{
  if ((s_eFlashState == BL_FLASH_BUSY_ERASE) || (s_eFlashState == BL_FLASH_BUSY_PROGRAM))
    return 1u;
  return 0u;
}

static uint8_t bl_flash_erase_valid_page(void)
{
  FLASH_Status eStatus;

  bl_flash_unlock();
  eStatus = FLASH_ErasePage(BL_APP_VALID_ADDR);
  bl_flash_lock();

  return bl_flash_map_error(eStatus);
}

uint8_t bl_flash_set_app_valid(uint8_t u8Valid)
{
  FLASH_Status eStatus;
  volatile uint32_t u32Current;

  if (u8Valid == 0u)
    return bl_flash_erase_valid_page();

  u32Current = *(volatile uint32_t *)BL_APP_VALID_ADDR;
  if (u32Current != 0xFFFFFFFFu)
  {
    uint8_t u8Err = bl_flash_erase_valid_page();
    if (u8Err != 0u)
      return u8Err;
  }

  bl_flash_unlock();
  eStatus = FLASH_ProgramHalfWord(BL_APP_VALID_ADDR, (uint16_t)(BL_APP_VALID_MAGIC & 0xFFFFu));
  if (eStatus == FLASH_COMPLETE)
    eStatus = FLASH_ProgramHalfWord(BL_APP_VALID_ADDR + 2u, (uint16_t)((BL_APP_VALID_MAGIC >> 16) & 0xFFFFu));
  bl_flash_lock();

  return bl_flash_map_error(eStatus);
}

uint8_t bl_flash_is_app_valid(void)
{
  return (*(volatile uint32_t *)BL_APP_VALID_ADDR == BL_APP_VALID_MAGIC) ? 1u : 0u;
}

uint8_t bl_flash_erase_app_start(void)
{
  uint8_t u8Err;

  if (s_eFlashState != BL_FLASH_IDLE)
    return 9u;

#if BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
  bl_dbg_print_str("FLASH: valid clr start t=");
  bl_dbg_print_u32(bl_timer_get_ms());
  bl_dbg_print_str("\r\n");
#endif

  u8Err = bl_flash_set_app_valid(0u);
  if (u8Err != 0u)
  {
#if BL_DEBUG_IAP_LITE
    BL_DBG_LITE_STR("ER:valid err=");
    BL_DBG_LITE_U32((uint32_t)u8Err);
    BL_DBG_LITE_STR(" t=");
    BL_DBG_LITE_U32(BL_DBG_LITE_MS());
    BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
    bl_dbg_print_str("FLASH: valid clr fail err=");
    bl_dbg_print_u32((uint32_t)u8Err);
    bl_dbg_print_str(" t=");
    bl_dbg_print_u32(bl_timer_get_ms());
    bl_dbg_print_str("\r\n");
#endif
    return u8Err;
  }

  s_u8ErasePageIdx = (uint8_t)BL_ERASE_START_PAGE;
  s_u8FlashError   = 0u;
  s_eFlashState    = BL_FLASH_BUSY_ERASE;

#if BL_DEBUG_IAP_LITE
  BL_DBG_LITE_STR("ER:beg pg=");
  BL_DBG_LITE_U32((uint32_t)s_u8ErasePageIdx);
  BL_DBG_LITE_STR("-");
  BL_DBG_LITE_U32((uint32_t)BL_ERASE_END_PAGE);
  BL_DBG_LITE_STR(" t=");
  BL_DBG_LITE_U32(BL_DBG_LITE_MS());
  BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
  bl_dbg_print_str("FLASH: busy erase pg=");
  bl_dbg_print_u32((uint32_t)s_u8ErasePageIdx);
  bl_dbg_print_str("..");
  bl_dbg_print_u32((uint32_t)BL_ERASE_END_PAGE);
  bl_dbg_print_str(" t=");
  bl_dbg_print_u32(bl_timer_get_ms());
  bl_dbg_print_str("\r\n");
#endif

  return 0u;
}

uint8_t bl_flash_program_start(uint32_t u32Addr, const uint8_t *pu8Data, uint32_t u32Len)
{
  if (s_eFlashState != BL_FLASH_IDLE)
    return 9u;
  if ((pu8Data == 0) || (u32Len == 0u))
    return 7u;
  if (!bl_flash_is_app_addr(u32Addr, u32Len))
    return 6u;

  s_u32ProgAddr   = u32Addr;
  s_pu8ProgData   = pu8Data;
  s_u32ProgLen    = u32Len;
  s_u32ProgOffset = 0u;
  s_u8FlashError  = 0u;
  s_eFlashState   = BL_FLASH_BUSY_PROGRAM;
  return 0u;
}

void bl_flash_poll(void)
{
  uint8_t u8Err;

  if (s_eFlashState == BL_FLASH_BUSY_ERASE)
  {
    uint32_t u32PageAddr;

    u32PageAddr = BL_FLASH_BASE + ((uint32_t)s_u8ErasePageIdx * BL_FLASH_PAGE_SIZE);

#if BL_DEBUG_IAP_LITE
    if (s_u8ErasePageIdx == (uint8_t)BL_ERASE_START_PAGE)
    {
      BL_DBG_LITE_STR("ER:pg0 t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
    }
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
    bl_dbg_print_str("FLASH: pg=");
    bl_dbg_print_u32((uint32_t)s_u8ErasePageIdx);
    bl_dbg_print_str(" addr=0x");
    bl_dbg_print_hex32(u32PageAddr);
    bl_dbg_print_str(" t=");
    bl_dbg_print_u32(bl_timer_get_ms());
    bl_dbg_print_str("\r\n");
#endif

    u8Err = bl_flash_erase_page(u32PageAddr);
    if (u8Err != 0u)
    {
      s_u8FlashError = u8Err;
      s_eFlashState  = BL_FLASH_ERROR;
#if BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("FLASH: pg err=");
      bl_dbg_print_u32((uint32_t)u8Err);
      bl_dbg_print_str(" t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str("\r\n");
#endif
      return;
    }

    if (s_u8ErasePageIdx >= (uint8_t)BL_ERASE_END_PAGE)
    {
      s_eFlashState = BL_FLASH_DONE;
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:pgL t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("FLASH: all pages done t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str("\r\n");
#endif
    }
    else
      s_u8ErasePageIdx++;
  }
  else if (s_eFlashState == BL_FLASH_BUSY_PROGRAM)
  {
    uint8_t u8Chunk[16];
    uint32_t u32Remain  = s_u32ProgLen - s_u32ProgOffset;
    uint32_t u32CopyLen = (u32Remain > 16u) ? 16u : u32Remain;

    memcpy(u8Chunk, &s_pu8ProgData[s_u32ProgOffset], u32CopyLen);
    u8Err = bl_flash_program(s_u32ProgAddr + s_u32ProgOffset, u8Chunk, u32CopyLen);
    if (u8Err != 0u)
    {
      s_u8FlashError = u8Err;
      s_eFlashState  = BL_FLASH_ERROR;
      return;
    }

    s_u32ProgOffset += u32CopyLen;
    if (s_u32ProgOffset >= s_u32ProgLen)
      s_eFlashState = BL_FLASH_DONE;
  }
}
