#ifndef DIAG_VAR_H
#define DIAG_VAR_H

#include <stdint.h>

typedef enum DIAG_E_SESSION_ENUM_
{
  DIAG_SESSION_DEFAULT     = 0x01u,
  DIAG_SESSION_PROGRAMMING = 0x02u,
  DIAG_SESSION_EXTENDED    = 0x03u,
} DIAG_E_SESSION_ENUM;

void     diag_var_init(void);
uint8_t  diag_var_get_session(void);
void     diag_var_set_session(uint8_t u8Session);
uint8_t  diag_var_is_programming_session(void);
uint8_t  diag_var_is_default_session(void);
uint8_t  diag_var_is_extended_session(void);

#endif /* DIAG_VAR_H */
