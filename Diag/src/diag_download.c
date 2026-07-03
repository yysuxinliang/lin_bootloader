#include "diag_download.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "iap_core.h"
#include "bl_flash.h"
#include "bl_crc.h"
#include "bl_memory.h"
#include "bl_build.h"
#include "bl_system.h"
#include "bl_diag_cfg.h"
#include <string.h>

typedef struct DIAG_S_DOWNLOAD_CTX_STRU_
{
  uint8_t  u8Active;
  uint8_t  u8XferComplete;
  uint8_t  u8ExpectedBlock;
  uint32_t u32Address;
  uint32_t u32Size;
  uint32_t u32BytesWritten;
} DIAG_S_DOWNLOAD_CTX_STRU;

static DIAG_S_DOWNLOAD_CTX_STRU s_sDownloadCtx;
static uint8_t                  s_u8XferBuffer[BL_DIAG_DOWNLOAD_BLOCK_STRIDE];

static void diag_download_reset_all(void)
{
  s_sDownloadCtx.u8Active        = 0u;
  s_sDownloadCtx.u8XferComplete  = 0u;
  s_sDownloadCtx.u8ExpectedBlock = 1u;
  s_sDownloadCtx.u32Address      = 0u;
  s_sDownloadCtx.u32Size         = 0u;
  s_sDownloadCtx.u32BytesWritten = 0u;
  bl_crc32_reset();
}

uint8_t diag_download_is_active(void)
{
  return s_sDownloadCtx.u8Active;
}

uint8_t diag_download_is_xfer_complete(void)
{
  return s_sDownloadCtx.u8XferComplete;
}

uint32_t diag_download_get_bytes_written(void)
{
  return s_sDownloadCtx.u32BytesWritten;
}

void diag_download_crc_feed(uint32_t u32Addr, uint32_t u32Len)
{
  if (u32Len == 0u)
    return;

  bl_crc32_feed_flash(u32Addr, u32Len);
}

uint8_t diag_download_crc_verify(uint32_t u32Expected)
{
  if (s_sDownloadCtx.u8XferComplete == 0u)
    return 0u;
  if (s_sDownloadCtx.u32BytesWritten == 0u)
    return 0u;

  if (bl_crc32_get() != u32Expected)
  {
#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
    bl_dbg_print_str("CRC: FAIL expect=0x");
    bl_dbg_print_hex32(u32Expected);
    bl_dbg_print_str(" calc=0x");
    bl_dbg_print_hex32(bl_crc32_get());
    bl_dbg_print_str("\r\n");
#endif
    return 0u;
  }

  if (bl_flash_set_app_valid(1u) != 0u)
    return 0u;

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("CRC: PASS valid=0x");
  bl_dbg_print_hex32(BL_APP_VALID_MAGIC);
  bl_dbg_print_str(" @0x");
  bl_dbg_print_hex32(BL_APP_VALID_ADDR);
  bl_dbg_print_str("\r\n");
#endif

  diag_download_reset_all();
  return 1u;
}

void diag_request_download(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8Resp[3];
  uint32_t u32Addr;
  uint32_t u32Size;

  if ((psProcessor == 0) || (pu8Data == 0))
    return;

  if (iap_is_busy())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_REQUEST_DOWNLOAD, BL_DIAG_NRC_CNC);
    return;
  }

  if (u32Length < 10u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_REQUEST_DOWNLOAD, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((pu8Data[0] != 0x00u) || (pu8Data[1] != 0x44u))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_REQUEST_DOWNLOAD, BL_DIAG_NRC_ROOR);
    return;
  }

  u32Addr = ((uint32_t)pu8Data[2] << 24) |
            ((uint32_t)pu8Data[3] << 16) |
            ((uint32_t)pu8Data[4] << 8) |
            (uint32_t)pu8Data[5];
  u32Size = ((uint32_t)pu8Data[6] << 24) |
            ((uint32_t)pu8Data[7] << 16) |
            ((uint32_t)pu8Data[8] << 8) |
            (uint32_t)pu8Data[9];

  if (!bl_flash_is_app_addr(u32Addr, u32Size))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_REQUEST_DOWNLOAD, BL_DIAG_NRC_ROOR);
    return;
  }

  diag_timer_refresh_s3();
  diag_download_reset_all();

  s_sDownloadCtx.u8Active   = 1u;
  s_sDownloadCtx.u32Address = u32Addr;
  s_sDownloadCtx.u32Size    = u32Size;

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("DL: start addr=0x");
  bl_dbg_print_hex32(u32Addr);
  bl_dbg_print_str(" size=0x");
  bl_dbg_print_hex32(u32Size);
  bl_dbg_print_str("\r\n");
#endif

  u8Resp[0] = 0x20u;
  u8Resp[1] = (uint8_t)((BL_DIAG_DOWNLOAD_MAX_BLOCK_LEN >> 8) & 0xFFu);
  u8Resp[2] = (uint8_t)(BL_DIAG_DOWNLOAD_MAX_BLOCK_LEN & 0xFFu);
  tp_response_process(psProcessor, 0x74u, u8Resp, 3u);
}

void diag_transfer_data(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8BlockSeq;
  uint32_t u32DataLen;
  uint32_t u32WriteAddr;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (s_sDownloadCtx.u8Active == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_RSE);
    return;
  }

  if (s_sDownloadCtx.u8XferComplete != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_RSE);
    return;
  }

  if (iap_is_busy())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_CNC);
    return;
  }

  u8BlockSeq = pu8Data[0];
  if (u8BlockSeq != s_sDownloadCtx.u8ExpectedBlock)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_WBSC);
    return;
  }

  u32DataLen = u32Length - 1u;
  if ((u32DataLen == 0u) || (u32DataLen > BL_DIAG_DOWNLOAD_BLOCK_STRIDE))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((s_sDownloadCtx.u32BytesWritten + u32DataLen) > s_sDownloadCtx.u32Size)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u32WriteAddr = s_sDownloadCtx.u32Address +
                 ((uint32_t)(u8BlockSeq - 1u) * BL_DIAG_DOWNLOAD_BLOCK_STRIDE);

  if (!bl_flash_is_app_addr(u32WriteAddr, u32DataLen))
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_ROOR);
    return;
  }

  diag_timer_refresh_s3();
  memcpy(s_u8XferBuffer, &pu8Data[1], u32DataLen);

  if (iap_program_block_begin(psProcessor, u32WriteAddr, s_u8XferBuffer, u32DataLen, u8BlockSeq) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_DATA, BL_DIAG_NRC_GPF);
    return;
  }

  s_sDownloadCtx.u32BytesWritten += u32DataLen;
  s_sDownloadCtx.u8ExpectedBlock++;
}

void diag_transfer_exit(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  (void)pu8Data;
  (void)u32Length;

  if (psProcessor == 0)
    return;

  if (iap_is_busy())
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_EXIT, BL_DIAG_NRC_CNC);
    return;
  }

  if (s_sDownloadCtx.u8Active == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TRANSFER_EXIT, BL_DIAG_NRC_RSE);
    return;
  }

  diag_timer_refresh_s3();
  s_sDownloadCtx.u8Active       = 0u;
  s_sDownloadCtx.u8XferComplete = 1u;

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
  bl_dbg_print_str("DL: exit bytes=0x");
  bl_dbg_print_hex32(s_sDownloadCtx.u32BytesWritten);
  bl_dbg_print_str("\r\n");
#endif

  tp_response_process(psProcessor, 0x77u, 0, 0u);
}
