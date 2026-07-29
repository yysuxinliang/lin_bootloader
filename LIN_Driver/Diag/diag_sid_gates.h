/**
 * @file diag_sid_gates.h
 * @brief App vs Boot UDS SID gate reference (documentation header).
 *
 * Dispatch:
 *   tp_service_id_process()   [diag_dispatch_boot.c]
 *     App  -> diag_dispatch_app_process()    [diag_dispatch_app.c]
 *     Boot -> diag_dispatch_boot_process()   [diag_dispatch_boot.c]
 *
 * Extra gates may live inside the service file (noted in "Where").
 *
 * Legend:
 *   Sess = session required | Phys = physical addressing only
 *   Sec  = security level   | — = no extra gate at this layer
 *
 * | SID  | Name              | App gates                         | Boot gates                        | Where              |
 * |------|-------------------|-----------------------------------|-----------------------------------|--------------------|
 * | 0x10 | SessionControl    | — (handler)                       | — (handler)                       | diag_session       |
 * | 0x11 | ECUReset          | — (handler; App 11 01)            | — (handler)                       | diag_reset         |
 * | 0x14 | ClearDTC          | — -> lin_app_on_14_*              | — -> callback/stub                | diag_services_app  |
 * | 0x19 | ReadDTCInfo       | App only; — -> lin_app_on_19_*    | SNS (not in Boot profile)         | diag_services_app  |
 * | 0x22 | ReadDataById      | all sess, no sec                  | all sess, no sec                  | diag_did_uds       |
 * | 0x27 | SecurityAccess    | Extended sess                     | Programming sess                  | dispatch app/boot  |
 * | 0x28 | CommControl       | Ext (in handler)                  | (handler)                         | diag_services_app  |
 * | 0x2E | WriteDataById     | Ext + Phys + Level1               | Prog + Phys + Level3              | did_uds / boot     |
 * | 0x31 | RoutineControl    | SNS                               | per-RID in diag_routine           | boot only          |
 * | 0x34 | RequestDownload   | SNS                               | Prog + Phys + Level3              | boot only          |
 * | 0x36 | TransferData      | SNS                               | Prog + Phys                       | boot only          |
 * | 0x37 | TransferExit      | SNS                               | Prog + Phys                       | boot only          |
 * | 0x3E | TesterPresent     | —                                 | —                                 | diag_session       |
 * | 0x85 | ControlDTCSetting | — -> lin_app_on_85_*              | —                                 | diag_services_app  |
 *
 * DID F201 (App calib): Diag calls lin_app_on_22_f201_* / lin_app_on_2e_f201_*;
 * NVM on/off is App policy (APP_CALIB_USE_NVM), not in this table.
 *
 * Rename note (scheme A / phase 1):
 *   diag_dispatch_boot.c / diag_dispatch_app.c
 *   ecu_memory.h / lin_diag_stack.* / diag_cfg.h
 * Compatibility shims (bl_memory.h, bl_lin_stack.h, …) removed — include new names only.
 */

#ifndef DIAG_SID_GATES_H
#define DIAG_SID_GATES_H

/* Documentation-only header: no declarations required. */

#endif /* DIAG_SID_GATES_H */
