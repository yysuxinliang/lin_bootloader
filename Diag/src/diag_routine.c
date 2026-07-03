#include "diag_routine.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "diag_download.h"
#include "iap_core.h"
#include "bl_flash.h"
#include "bl_crc.h"
#include "bl_build.h"
#include "bl_dbg_lite.h"
#include "bl_system.h"
#include "bl_timer.h"
#include "bl_diag_cfg.h"

static uint16_t diag_routine_get_id(const uint8_t *pu8Data)
{
  return (uint16_t)(((uint16_t)pu8Data[1] << 8) | pu8Data[2]);
}

void diag_routine_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8Resp[4];
  uint16_t u16RoutineId;
  uint32_t u32ExpectedCrc;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 3u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if (pu8Data[0] != 0x01u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SFNS);
    return;
  }

  diag_timer_refresh_s3();
  u16RoutineId = diag_routine_get_id(pu8Data);

  switch (u16RoutineId)
  {
    case BL_DIAG_ROUTINE_ERASE:
#if BL_DEBUG_IAP_LITE
      BL_DBG_LITE_STR("ER:31 t=");
      BL_DBG_LITE_U32(BL_DBG_LITE_MS());
      BL_DBG_LITE_STR("\r\n");
#elif BL_DEBUG_IAP_ERASE && BL_DEBUG_PRINT
      bl_dbg_print_str("UDS: 31 FF00 t=");
      bl_dbg_print_u32(bl_timer_get_ms());
      bl_dbg_print_str("\r\n");
#endif
      if (iap_is_busy())
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_CNC);
        return;
      }
      if (iap_erase_app_begin(psProcessor) != 0u)
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_GPF);
      break;

    case BL_DIAG_ROUTINE_CHECK_APP:
      u8Resp[0] = 0x01u;
      u8Resp[1] = 0xFFu;
      u8Resp[2] = 0x01u;
      u8Resp[3] = bl_flash_is_app_valid() ? BL_DIAG_ROUTINE_ACK : BL_DIAG_ROUTINE_NACK;
      tp_response_process(psProcessor, 0x71u, u8Resp, 4u);
      break;

    case BL_DIAG_ROUTINE_CRC_CHECK:
      if (u32Length < 7u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      if (iap_is_busy())
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_CNC);
        return;
      }
      if (diag_download_is_xfer_complete() == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_RSE);
        return;
      }

      u32ExpectedCrc = ((uint32_t)pu8Data[3] << 24) |
                       ((uint32_t)pu8Data[4] << 16) |
                       ((uint32_t)pu8Data[5] << 8) |
                       (uint32_t)pu8Data[6];

#if BL_DEBUG_VERBOSE && BL_DEBUG_PRINT
      bl_dbg_print_str("CRC: check expect=0x");
      bl_dbg_print_hex32(u32ExpectedCrc);
      bl_dbg_print_str(" calc=0x");
      bl_dbg_print_hex32(bl_crc32_get());
      bl_dbg_print_str(" bytes=0x");
      bl_dbg_print_hex32(diag_download_get_bytes_written());
      bl_dbg_print_str("\r\n");
#endif

      u8Resp[0] = 0x01u;
      u8Resp[1] = 0x02u;
      u8Resp[2] = 0x02u;
      if (diag_download_crc_verify(u32ExpectedCrc) != 0u)
        u8Resp[3] = BL_DIAG_ROUTINE_ACK;
      else
        u8Resp[3] = BL_DIAG_ROUTINE_NACK;
      tp_response_process(psProcessor, 0x71u, u8Resp, 4u);
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_ROOR);
      break;
  }
}
