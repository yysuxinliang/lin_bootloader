#ifndef BL_DBG_3D_H
#define BL_DBG_3D_H

#include "bl_build.h"
#include "bl_system.h"
#include "bl_timer.h"

/*
 * LIN 3C/3D + S3 trace. Enable BL_DEBUG_PRINT + BL_DEBUG_3D_FIFO in bl_build.h.
 *
 * Log legend:
 *   S3:TO   - S3 session timeout snapshot
 *   3C:     - 3C frame processed (8 bytes hex + TP result r=)
 *   TP:SFclr- SF arrived while multi-frame RX was active (PDU reset)
 *   TP:CFdrop- orphan CF (no active PDU; host stale continuation)
 *   10:02   - programming session request / 50 queued
 *   3D:TX   - valid UDS response sent on 3D
 *   3D:REP  - replayed last 3D (IAP busy)
 *   3D:FF   - TX FIFO empty, no replay (host sees all 0xFF)
 */
#if BL_DEBUG_3D_FIFO && BL_DEBUG_PRINT

#define BL_DBG_3D_STR(s)    bl_dbg_print_str(s)
#define BL_DBG_3D_U32(v)    bl_dbg_print_u32(v)
#define BL_DBG_3D_MS()      bl_timer_get_ms()
#define BL_DBG_3D_HEX8(p)   bl_dbg_print_hex((p), 8u)
#define BL_DBG_3D_NL()      bl_dbg_print_str("\r\n")

#else

#define BL_DBG_3D_STR(s)    ((void)0)
#define BL_DBG_3D_U32(v)    ((void)(v))
#define BL_DBG_3D_MS()      0u
#define BL_DBG_3D_HEX8(p)   ((void)(p))
#define BL_DBG_3D_NL()      ((void)0)

#endif

#endif /* BL_DBG_3D_H */
