/**
 * @file diag_runtime.c
 * @brief Diag runtime: session + S3 + init + response helpers
 */

#include "diag_runtime.h"
#include "diag_security.h"
#include "diag_did.h"
#include "diag_cfg.h"
#include "bl_cfg.h"
#include "bl_timer.h"
#include "tp_core.h"
#if BL_IS_BOOT()
#include "diag_download.h"
#include "iap_core.h"
#include "tp_var.h"
#include "lin_var.h"
#include "bl_boot.h"
#endif

static uint8_t  s_u8DiagSession = DIAG_SESSION_DEFAULT;
static uint32_t s_u32S3DeadlineMs;
static uint8_t  s_u8S3Active;

/* ---- session ---- */

void diag_var_init(void)
{
  s_u8DiagSession = DIAG_SESSION_DEFAULT;
}

uint8_t diag_var_get_session(void)
{
  return s_u8DiagSession;
}

void diag_var_set_session(uint8_t u8Session)
{
  s_u8DiagSession = u8Session;
}

uint8_t diag_var_is_programming_session(void)
{
  return (s_u8DiagSession == DIAG_SESSION_PROGRAMMING) ? 1u : 0u;
}

uint8_t diag_var_is_default_session(void)
{
  return (s_u8DiagSession == DIAG_SESSION_DEFAULT) ? 1u : 0u;
}

uint8_t diag_var_is_extended_session(void)
{
  return (s_u8DiagSession == DIAG_SESSION_EXTENDED) ? 1u : 0u;
}

/* ---- S3 ---- */

#if BL_IS_BOOT()
static void diag_runtime_on_s3_timeout(void)
{
  /* Stop LIN before flush so 3D ISR cannot race on TX FIFO. */
  (void)LIN_u8SlaveStop(lin_var_get_slave_handle());
  tp_var_flush_tx();
  diag_download_reset();
  iap_reset_if_idle();
  lin_var_on_s3_timeout();
  /* Spec: S3 → default; if App valid, Boot→App jump. */
  bl_boot_try_jump_if_app_valid();
}
#endif

void diag_timer_init(void)
{
  s_u32S3DeadlineMs = 0u;
  s_u8S3Active      = 0u;
}

void diag_timer_refresh_s3(void)
{
  if (!diag_var_is_default_session())
  {
    s_u32S3DeadlineMs = bl_timer_get_ms() + BL_DIAG_S3_TIMEOUT_MS;
    s_u8S3Active      = 1u;
  }
}

void diag_timer_task(void)
{
  if ((s_u8S3Active == 0u) || diag_var_is_default_session())
    return;

  if (bl_timer_get_ms() >= s_u32S3DeadlineMs)
  {
    s_u8S3Active = 0u;
    diag_var_set_session(DIAG_SESSION_DEFAULT);
    diag_security_lock();
#if BL_IS_BOOT()
    diag_runtime_on_s3_timeout();
#endif
  }
}

/* ---- init / TX helpers ---- */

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
