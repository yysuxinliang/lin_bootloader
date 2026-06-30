#include "diag_reset.h"
#include "diag_gen.h"
#include "diag_timer.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_boot.h"
#include "bl_system.h"

void diag_ecu_reset(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_IMLOIF);
    return;
  }

  if ((pu8Data[0] & 0x7Fu) != BL_DIAG_SUBFUNC_HARD_RESET)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_ECU_RESET, BL_DIAG_NRC_SFNS);
    return;
  }

  if ((pu8Data[0] & 0x80u) != 0u)
    return;

  diag_timer_refresh_s3();

  u8Resp = BL_DIAG_SUBFUNC_HARD_RESET;
  tp_response_process(psProcessor, 0x51u, &u8Resp, 1u);

#if BL_DEBUG_PRINT
  bl_dbg_print_str("UDS: ECU reset\r\n");
#endif

#if !BL_STAY_IN_BOOT
  bl_boot_reset_system();
#endif
}

