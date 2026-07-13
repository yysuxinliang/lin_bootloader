#include "diag_timer.h"
#include "diag_var.h"
#include "diag_security.h"
#include "diag_download.h"
#include "bl_diag_cfg.h"
#include "bl_timer.h"
#include "iap_core.h"
#include "tp_var.h"
#include "tp_core.h"
#include "lin_var.h"

static uint32_t s_u32S3DeadlineMs;
static uint8_t  s_u8S3Active;

static void bl_diag_on_s3_timeout(void)
{
  tp_var_flush_tx();
  tp_transport_reset(tp_var_get_processor());
  diag_download_reset();
  iap_reset_if_idle();
  lin_var_on_s3_timeout();
}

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
    bl_diag_on_s3_timeout();
  }
}
