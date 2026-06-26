#include "diag_tester.h"
#include "diag_timer.h"
#include "diag_tester.h"
#include "diag_gen.h"
#include "bl_diag_cfg.h"
#include "bl_build.h"
#include "bl_system.h"

void diag_tester_present(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t *pu8Data, uint32_t u32Length)
{
  uint8_t u8SubFunc;
  uint8_t u8Resp;

  if ((psProcessor == 0) || (pu8Data == 0) || (u32Length < 1u))
  {
    if (psProcessor != 0)
      diag_send_nrc(psProcessor, BL_DIAG_SID_TESTER_PRESENT, BL_DIAG_NRC_IMLOIF);
    return;
  }

  u8SubFunc = pu8Data[0];

  if ((u8SubFunc & 0x7Fu) != 0x00u)
  {
    diag_send_nrc(psProcessor, BL_DIAG_SID_TESTER_PRESENT, BL_DIAG_NRC_SFNS);
    return;
  }

  diag_timer_refresh_s3();

  if ((u8SubFunc & 0x80u) != 0u)
    return;

  u8Resp = 0x00u;
  tp_response_process(psProcessor, 0x7Eu, &u8Resp, 1u);

#if BL_DEBUG_UDS_TRACE
  bl_dbg_print_str("UDS TX: 7E 00\r\n");
#endif
}
