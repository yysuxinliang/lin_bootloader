#include "diag_gen.h"
#include "diag_var.h"
#include "diag_timer.h"
#include "diag_security.h"
#include "diag_did_data.h"
#include "bl_diag_cfg.h"

void diag_init(void)
{
  diag_var_init();
  diag_timer_init();
  diag_security_init();
  diag_did_init();
}

void diag_send_nrc(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid, uint8_t u8Nrc)
{
  uint8_t u8NrcBuf[2];

  if (psProcessor == 0)
    return;

  u8NrcBuf[0] = u8Sid;
  u8NrcBuf[1] = u8Nrc;
  tp_response_process(psProcessor, 0x7Fu, u8NrcBuf, 2u);
}

void diag_send_pending(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8Sid)
{
  diag_send_nrc(psProcessor, u8Sid, BL_DIAG_NRC_RCRRP);
}

void diag_send_session_positive(LIN_S_TL_PROCESSOR_STRU *psProcessor, uint8_t u8SubFunc)
{
  uint8_t u8Resp[5];

  u8Resp[0] = u8SubFunc;
  u8Resp[1] = BL_DIAG_P2_ENCODE_HI;
  u8Resp[2] = BL_DIAG_P2_ENCODE_LO;
  u8Resp[3] = BL_DIAG_P2_STAR_ENCODE_HI;
  u8Resp[4] = BL_DIAG_P2_STAR_ENCODE_LO;
  tp_response_process(psProcessor, 0x50u, u8Resp, 5u);
}
