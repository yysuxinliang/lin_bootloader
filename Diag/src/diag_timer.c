#include "diag_timer.h"
#include "diag_var.h"
#include "diag_security.h"
#include "bl_diag_cfg.h"
#include "bl_timer.h"
#include "bl_build.h"
#include "bl_system.h"

static uint32_t s_u32S3DeadlineMs;
static uint8_t  s_u8S3Active;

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

#if BL_DEBUG_UDS_TRACE
    bl_dbg_print_str("S3 timeout -> default session\r\n");
#endif
  }
}
