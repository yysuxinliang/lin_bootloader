#ifndef BL_DBG_LITE_H
#define BL_DBG_LITE_H

#include "bl_build.h"
#include "bl_system.h"
#include "bl_timer.h"

#if BL_DEBUG_IAP_LITE && BL_DEBUG_PRINT

#define BL_DBG_LITE_STR(s)        bl_dbg_print_str(s)
#define BL_DBG_LITE_U32(v)        bl_dbg_print_u32(v)
#define BL_DBG_LITE_MS()          bl_timer_get_ms()

#else

#define BL_DBG_LITE_STR(s)        ((void)0)
#define BL_DBG_LITE_U32(v)        ((void)(v))
#define BL_DBG_LITE_MS()          0u

#endif

#endif /* BL_DBG_LITE_H */
