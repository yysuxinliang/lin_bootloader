#include "diag_timer.h"
#include "diag_var.h"
#include "diag_security.h"
#include "diag_download.h"
#include "bl_diag_cfg.h"
#include "bl_timer.h"
#include "bl_build.h"
#include "bl_dbg_3d.h"
#include "iap_core.h"
#include "bl_flash.h"
#include "tp_var.h"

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

#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT
    BL_DBG_3D_STR("S3:TO dl=");
    BL_DBG_3D_U32((uint32_t)diag_download_is_active());
    BL_DBG_3D_STR(" xc=");
    BL_DBG_3D_U32((uint32_t)diag_download_is_xfer_complete());
    BL_DBG_3D_STR(" iap=");
    BL_DBG_3D_U32((uint32_t)iap_is_busy());
    BL_DBG_3D_STR(" fl=");
    BL_DBG_3D_U32((uint32_t)bl_flash_get_state());
    BL_DBG_3D_STR(" tp=");
    BL_DBG_3D_U32((uint32_t)tp_var_debug_pdu_active());
    BL_DBG_3D_STR(" txq=");
    BL_DBG_3D_U32((uint32_t)(tp_var_tx_fifo_empty() ? 0u : 1u));
    BL_DBG_3D_STR(" t=");
    BL_DBG_3D_U32(BL_DBG_3D_MS());
    BL_DBG_3D_NL();
#endif
  }
}
