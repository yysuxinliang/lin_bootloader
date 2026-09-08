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
 * App Programming session: no UDS served (dispatch SNSIAS). 10 02 only sets
 * Programming then DFU-resets into Boot; host must not stay in App Prog.
 *
 * | SID  | Name              | App gates                         | Boot gates                        | Where              |
 * |------|-------------------|-----------------------------------|-----------------------------------|--------------------|
 * | 0x10 | SessionControl    | Def/Ext (10 02 Ext+Phys→Boot)     | — (handler)                       | diag_session       |
 * | 0x11 | ECUReset          | Def/Ext (handler)                 | — (handler)                       | diag_reset         |
 * | 0x14 | ClearDTC          | Def/Ext                           | Def/Ext                           | diag_services_app  |
 * | 0x19 | ReadDTCInfo       | Def/Ext; App only                 | SNS                               | diag_services_app  |
 * | 0x22 | ReadDataById      | Def/Ext, no sec                   | all sess, no sec                  | diag_did_uds       |
 * | 0x27 | SecurityAccess    | Extended                          | Programming                       | dispatch app/boot  |
 * | 0x28 | CommControl       | Ext                               | Ext|Prog (00/03)                      | diag_services_app  |
 * | 0x2E | WriteDataById     | Ext + Phys + Level1               | Phys+L3; F184 Ext|Prog, else Prog | did_uds / boot     |
 * | 0x2F | IOControlById     | Ext + Phys, DID 0200/03, no sec  | SNS                               | diag_services_app  |
 * | 0x31 | RoutineControl    | 0203 Ext only                     | 0203 Ext; flash RIDs Ext|Prog+L3  | diag_routine       |
 * | 0x34 | RequestDownload   | SNS                               | Prog + Phys + Level3              | boot only          |
 * | 0x36 | TransferData      | SNS                               | Prog + Phys                       | boot only          |
 * | 0x37 | TransferExit      | SNS                               | Prog + Phys                       | boot only          |
 * | 0x3E | TesterPresent     | Def/Ext                           | —                                 | diag_services_app  |
 * | 0x85 | ControlDTCSetting | Ext                               | Ext                               | diag_services_app  |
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
