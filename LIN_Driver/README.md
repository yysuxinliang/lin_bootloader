# Shared LIN_Driver（Boot + App 共用）

路径：`Source_Code/LIN_Driver`

同源：LCM 扁平结构 + 当前 Boot OEM 协议（会话矩阵 / L3 `11/12` / RID / Phys-Func）。

## 目录

```text
LIN_Driver/
  AppIf/     bl_lin_stack, lin_app_if
  Config/    bl_cfg, bl_diag_cfg, bl_memory, bl_did_nvm_cfg
  Diag/
    diag_runtime.*       会话/S3/init/NRC（原 var+timer+gen）
    diag_services_app.*  14/19/28/3E/85（原多个小服务文件）
    diag_did_uds.*       22/2E（原 rdbi+wdbi）
    diag_did.*           DID NVM
    diag_session / reset / security / profile_app / core …
  Lin/       物理层 + 信号帧注册
  Tp/        tp_core / tp_var
  Platform/  board/timer/flash/boot/crc
  Sec/       AES-CMAC
  Iap/       iap_core（Boot）
```

旧头文件名已删除，请改用：
- `diag_runtime.h` / `diag_services_app.h` / `diag_did_uds.h`
- Config：`bl_cfg.h`（原 `bl_role` / `bl_build` / `bl_protocol` / `bl_dbg_lite` 已合并）

## Boot 工程怎么用

1. Keil Include 指向本目录各子路径（或统一加 `..\..\Source_Code\LIN_Driver\Config` 等）。
2. **不要**定义 `BL_BUILD_ROLE`（默认 `BL_ROLE_BOOT`），或显式 `BL_BUILD_ROLE=BL_ROLE_BOOT`。
3. 编译：Diag/Lin/Tp/Platform/Sec/Iap + `AppIf/lin_app_if.c`（弱桩即可）。
4. 可不链 `diag_profile_app.c`（Boot 走 `diag_core_sid_process`）。

## App 工程怎么用

1. Define：`BL_BUILD_ROLE=BL_ROLE_APP`（建议再加 `BL_TIMER_NO_SYSTICK_HANDLER`）。
2. 入口：`bl_lin_stack_init()` / `bl_lin_stack_task()`。
3. 实现自己的 `lin_app_impl.c`，覆盖 `lin_app_if.h` 中回调（强符号覆盖弱桩）。
4. 在 `lin_app_signal_init()` 里 `lin_app_register_signal_frame(...)` 绑定 0x28/0x2E 等。
5. **不要**链 Boot 专用：`iap_core` / `diag_download` / `diag_routine`（可选省略以减小体积）。

## 角色分流

| 角色 | UDS 入口 |
|------|----------|
| Boot | `diag_core_sid_process`（31/34/36/37/27 L3…） |
| App  | `diag_profile_app_process`（10/11/14/19/22/27/28/2E/3E/85） |

## 参考 App 回调

见 `Code/LCM_DC_V1.0/SRC/lin_app_impl.c`，复制到你的 App 后改电机/DTC 逻辑即可。
