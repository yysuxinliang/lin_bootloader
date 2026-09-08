/**
 * @file diag_routine.c
 * @brief UDS 0x31 RoutineControl (startRoutine only)
 *
 * Flash path (Ext|Prog + Level3):
 *   FF00 erase → 34/36/37 → DFFF CRC → DD02 sign → FF01 deps → App Valid
 *   (34/36/37 remain Programming-only at dispatch)
 * Extended only:
 *   0203 programming conditions (App checks via lin_app_if; before 10 02)
 */

#include "diag_routine.h"
#include "diag_runtime.h"
#include "diag_download.h"
#include "diag_security.h"
#include "diag_did.h"
#include "iap_core.h"
#include "bl_flash.h"
#include "diag_cfg.h"
#include "tp_core.h"
#include "lin_app_if.h"
#include "bl_cfg.h"

#if BL_IS_BOOT()
static uint8_t s_u8StayInBoot;
#endif
static uint8_t s_u8SignOk;

void diag_routine_prog_flags_reset(void)
{
  s_u8SignOk = 0u;
}

static uint16_t diag_routine_get_id(const uint8_t *pu8Data)
{
  return (uint16_t)(((uint16_t)pu8Data[1] << 8) | pu8Data[2]);
}

static void diag_routine_pos(LIN_S_TL_PROCESSOR_STRU *psProcessor,
                             uint16_t u16Rid,
                             uint8_t u8Status)
{
  uint8_t au8Resp[4];

  au8Resp[0] = 0x01u;
  au8Resp[1] = (uint8_t)((u16Rid >> 8) & 0xFFu);
  au8Resp[2] = (uint8_t)(u16Rid & 0xFFu);
  au8Resp[3] = u8Status;
  tp_response_process(psProcessor, 0x71u, au8Resp, 4u);
}

/** RID 0203: App implements real gates; Boot weak stub returns ACK. */
static uint8_t diag_routine_prog_cond_check(void)
{
  uint8_t u8Status = lin_app_on_31_0203_prog_cond_check();

  if (u8Status == BL_DIAG_ROUTINE_ACK)
    return BL_DIAG_ROUTINE_ACK;
  return BL_DIAG_ROUTINE_NACK;
}

/** Placeholder: OEM compatibility / dependency check. Always OK for now. */
static uint8_t diag_routine_check_dependencies(void)
{
  return BL_DIAG_ROUTINE_ACK;
}

/** Placeholder: OEM security signature verify. No signature bytes yet — always OK. */
static uint8_t diag_routine_sec_sign_check(void)
{
  return BL_DIAG_ROUTINE_ACK;
}

#if BL_IS_BOOT()
uint8_t diag_routine_stay_in_boot(void)
{
  return s_u8StayInBoot;
}
#endif

/**
 * Flash RIDs (FF00/FF01/DFFF/DD02): Ext|Prog + Phys + Level3 to execute.
 * NRC order for OEM tests (e.g. Ext + locked → 33, not 7F):
 *   Default        → 7F
 *   Func addr      → 7E
 *   Ext/Prog locked→ 33
 *   Ext/Prog + L3  → OK
 */
static uint8_t diag_routine_require_prog_l3_phys(LIN_S_TL_PROCESSOR_STRU *psProcessor)
{
  uint8_t u8ExtOrProg;

  u8ExtOrProg = (uint8_t)((diag_var_is_extended_session() != 0u) ||
                          (diag_var_is_programming_session() != 0u));

  if (u8ExtOrProg == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SNSIAS);
    return 0u;
  }
  if (tp_req_is_functional(psProcessor) != 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SFNSIAS);
    return 0u;
  }
  if (diag_security_is_level_unlocked(BL_DIAG_SEC_LEVEL_3) == 0u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SAD);
    return 0u;
  }
  return 1u;
}

void diag_routine_control(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint16_t u16RoutineId;
  uint32_t u32ExpectedCrc;
  uint32_t u32Addr;
  uint32_t u32Size;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 3u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
    return;
  }

  /* OEM: only startRoutine (01); stop/results not supported. */
  if (pu8Data[0] != 0x01u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SFNS);
    return;
  }

  diag_timer_refresh_s3();
  u16RoutineId = diag_routine_get_id(pu8Data);

  switch (u16RoutineId)
  {
    case BL_DIAG_ROUTINE_PROG_COND:
      /* OEM: Extended only (before 10 02); not allowed in Programming. */
      if (diag_var_is_extended_session() == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_SNSIAS);
        return;
      }
      if (u32Length != 3u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      diag_routine_pos(psProcessor, u16RoutineId, diag_routine_prog_cond_check());
      break;

#if BL_IS_BOOT()
    case BL_DIAG_ROUTINE_STAY_IN_BOOT:
      /* Default session, no security. Host uses this in the post-reset window. */
      if (u32Length != 3u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      s_u8StayInBoot = 1u;
      diag_routine_pos(psProcessor, u16RoutineId, BL_DIAG_ROUTINE_ACK);
      break;
#endif

    case BL_DIAG_ROUTINE_CHECK_DEP:
      if (diag_routine_require_prog_l3_phys(psProcessor) == 0u)
        return;
      if (u32Length != 3u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      /* Post-download deps: require DD02 sign_ok; pre-erase FF01 (no image/crc) unchanged. */
      if ((s_u8SignOk == 0u) &&
          ((diag_download_has_image() != 0u) || (diag_download_is_crc_ok() != 0u)))
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_RSE);
        return;
      }
      {
        uint8_t u8Status = diag_routine_check_dependencies();

        if (u8Status == BL_DIAG_ROUTINE_ACK)
        {
#if BL_IS_BOOT()
          /* F0F3 success count: RAM +1; Flash via diag_did_nvm_task(). */
          diag_did_inc_dep_check_ok();
          /* App Valid: only after sign (DD02) and deps (FF01) both OK. */
          if (s_u8SignOk != 0u)
          {
            if (bl_flash_set_app_valid(1u) != 0u)
              u8Status = BL_DIAG_ROUTINE_NACK;
          }
#endif
        }
        diag_routine_pos(psProcessor, u16RoutineId, u8Status);
      }
      break;

    case BL_DIAG_ROUTINE_ERASE:
      if (diag_routine_require_prog_l3_phys(psProcessor) == 0u)
        return;
      if (iap_is_busy())
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_CNC);
        return;
      }
      /*
       * optionRecord (host / 34-style ALFID):
       *   01 FF 00 44 [addr 4][size 4]  → length 12 after SID
       * No option: 01 FF 00             → length 3
       */
      if (u32Length == 12u)
      {
        if (pu8Data[3] != 0x44u)
        {
          diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_ROOR);
          return;
        }
        u32Addr = ((uint32_t)pu8Data[4] << 24) |
                  ((uint32_t)pu8Data[5] << 16) |
                  ((uint32_t)pu8Data[6] << 8) |
                  (uint32_t)pu8Data[7];
        u32Size = ((uint32_t)pu8Data[8] << 24) |
                  ((uint32_t)pu8Data[9] << 16) |
                  ((uint32_t)pu8Data[10] << 8) |
                  (uint32_t)pu8Data[11];
        if (bl_flash_is_app_addr(u32Addr, u32Size) == 0u)
        {
          diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_ROOR);
          return;
        }
      }
      else if (u32Length != 3u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      /* Always erase full App region (validated range if option present). */
      if (iap_erase_app_begin(psProcessor) != 0u)
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_GPF);
      break;

    case BL_DIAG_ROUTINE_CRC_CHECK:
      if (diag_routine_require_prog_l3_phys(psProcessor) == 0u)
        return;
      if (u32Length != 7u)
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

      if (diag_download_crc_verify(u32ExpectedCrc) != 0u)
        diag_routine_pos(psProcessor, u16RoutineId, BL_DIAG_ROUTINE_ACK);
      else
        diag_routine_pos(psProcessor, u16RoutineId, BL_DIAG_ROUTINE_NACK);
      break;

    case BL_DIAG_ROUTINE_SEC_SIGN:
      if (diag_routine_require_prog_l3_phys(psProcessor) == 0u)
        return;
      if (u32Length != 3u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_IMLOIF);
        return;
      }
      /* Must have completed 37 this cycle (flag sticky across DFFF). */
      if (diag_download_has_image() == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_RSE);
        return;
      }
      if (diag_download_is_crc_ok() == 0u)
      {
        diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_RSE);
        return;
      }
      {
        uint8_t u8Status = diag_routine_sec_sign_check();

        if (u8Status == BL_DIAG_ROUTINE_ACK)
          s_u8SignOk = 1u;
        else
          s_u8SignOk = 0u;
        diag_routine_pos(psProcessor, u16RoutineId, u8Status);
      }
      break;

    default:
      diag_send_nrc(psProcessor, BL_DIAG_SID_ROUTINE_CONTROL, BL_DIAG_NRC_ROOR);
      break;
  }
}
