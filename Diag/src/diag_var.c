#include "diag_var.h"
#include "bl_diag_cfg.h"

static uint8_t s_u8DiagSession = DIAG_SESSION_DEFAULT;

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
