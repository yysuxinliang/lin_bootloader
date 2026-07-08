# App 诊断帧移植流程（Phase1：只跑通 3C/3D 回复）

本文档说明如何把 `lin_bootloader` 里的 **诊断 LIN 栈**（仅 3C/3D）移植到 App 工程，先实现：

| 主机请求 | 期望 3D 正响应 |
|----------|----------------|
| `10 03` | `50 03 00 32 01 F4` |
| `14 FF FF FF` | `54` |
| `85 02` | `C5 02` |
| `28 03 01` | `68 03` |
| `3E 00`（可选） | `7E 00` |

**Phase1 不执行**清 DTC、停通信、停 DTC 记录、进 Boot，只回标准 UDS 正响应。

---

## 0. 前提与范围

- Boot 已验证刷写流程 OK。
- App 与 Boot 共用：`BL_NAD=0x02`、`BL_LIN_BAUDRATE=19200`、`BL_DFU_MODE_MAGIC` 等（见 `Config/bl_memory.h`、`bl_protocol.h`）。
- **本阶段只管诊断帧**，不替换 LDF 应用帧；旧 `lin_init` 若仍处理应用帧，需避免 **UART0 双占**（见第 6 步）。

---

## 1. 拷贝/引用源码目录

在 App Keil 工程中加入 `lin_bootloader` 路径（推荐相对路径或 SVN 外链，不要复制多份）。

需要包含的文件夹：

```text
lin_bootloader/
  Config/
  Lin/
  Tp/
  Diag/
  Platform/        (bl_board.c, bl_timer.c, bl_system.c)
  AppIf/           (bl_lin_stack.c — App 入口)
  Sec/             (sec_algo.c, aes.c — diag_security 链接需要)
  Driver/          (芯片驱动，若 App 未已有)
  Device/
```

**不要加入 Boot 专用：**

```text
Iap/
Platform/bl_boot.c, bl_flash.c, bl_crc.c
Diag/diag_download.c, diag_routine.c, diag_reset.c
Diag/diag_rdbi.c, diag_wdbi.c
App/bl_scheduler.c, App/main.c (Boot 的 main)
```

---

## 2. Keil 预处理器宏（C/C++ → Define）

App 工程 **必须** 增加：

```text
BL_BUILD_ROLE=BL_ROLE_APP
BL_TIMER_NO_SYSTICK_HANDLER
```

说明：

- `BL_BUILD_ROLE=BL_ROLE_APP` → UDS 走 `diag_profile_app.c`（10 03/14/28/85）。
- `BL_TIMER_NO_SYSTICK_HANDLER` → 不在 `bl_timer.c` 里定义 `SysTick_Handler`，由 App 现有 1ms 任务调用 `bl_timer_1ms_isr()`。

Boot 工程 **不要** 定义 `BL_BUILD_ROLE`（默认 `BL_ROLE_BOOT`）。

---

## 3. Keil Include 路径

在 App 工程 C/C++ → Include Paths 添加（按实际目录调整）：

```text
..\lin_bootloader\Config
..\lin_bootloader\Lin\inc
..\lin_bootloader\Tp\inc
..\lin_bootloader\Diag\inc
..\lin_bootloader\Platform\inc
..\lin_bootloader\AppIf
..\lin_bootloader\Sec\inc
..\lin_bootloader\Driver\inc
..\lin_bootloader\Device\Include
```

---

## 4. 加入的 .c 源文件清单

| 分组 | 文件 |
|------|------|
| App 入口 | `AppIf/bl_lin_stack.c` |
| LIN 驱动 | `Lin/lin_driver.c`, `lin_phy.c`, `lin_fifo.c`, `lin_var.c` |
| 传输层 | `Tp/tp_core.c`, `tp_var.c` |
| 诊断 App | `Diag/diag_core.c`, `diag_gen.c`, `diag_var.c`, `diag_session.c`, `diag_tester.c`, `diag_timer.c`, `diag_security.c`, `diag_config.c`, `diag_srv_cfg.c`, `diag_did_data.c`, **`diag_profile_app.c`**, **`diag_clear_dtc.c`**, **`diag_comm_control.c`**, **`diag_dtc_setting.c`** |
| 平台 | `Platform/bl_board.c`, `bl_timer.c`, `bl_system.c` |
| 安全算法 | `Sec/sec_algo.c`, `Sec/aes.c` |

---

## 5. App 代码接入（3 处）

### 5.1 初始化（main 或现有 init 末尾）

```c
#include "bl_lin_stack.h"

void App_Init(void)
{
    /* ... 原有外设 init ... */
    bl_lin_stack_init();
}
```

`bl_lin_stack_init()` 内部顺序：`bl_board_init` → `bl_timer_init` → `diag_init` → `lin_var_init`（注册 3C/3D）。

### 5.2 周期任务（SVC 1ms / 10ms / 主循环）

```c
#include "bl_lin_stack.h"
#include "bl_timer.h"

/* 若定义了 BL_TIMER_NO_SYSTICK_HANDLER，在 App 原有 1ms 里加： */
void App_1ms_Task(void)
{
    bl_timer_1ms_isr();
}

/* 10ms 或 100Hz 任务里： */
void App_LinDiag_Task(void)
{
    bl_lin_stack_task();   /* lin_var_poll + diag_timer_task(S3) */
}
```

### 5.3 中断（**只能有一套**）

在 App 的 `UART0_Handler` / `DMAC_CH0_Handler` 中：

```c
#include "bl_lin_stack.h"
#include "lin_driver.h"
#include "lcm32f039_dma.h"

void UART0_Handler(void)
{
    LIN_vSlaveFrameProcessor(lin_var_get_slave_handle());
}

void DMAC_CH0_Handler(void)
{
    if (DMA_GetFlagStatus(DMA1_IT_TC0))
    {
        DMA_ClearITPendingBit(DMA1_IT_TC0);
        LIN_vSlaveDmaRxIrq(lin_var_get_slave_handle());
    }
}
```

---

## 6. 与旧 LIN 代码的关系（重要）

当前 `lin_var` **只注册 3C、3D 两个帧槽**。两种做法：

### 做法 A（推荐 Phase1）：诊断专用，暂不管应用帧

1. **注释/禁用** App 里旧的 `lin_init` 对 **UART0** 的初始化和 `UART0_Handler`。
2. 仅新栈 `bl_lin_stack_init()` 初始化 LIN。
3. 应用帧暂时不通信 — 先验证诊断流程。

### 做法 B（并行过渡）：保留应用帧 + 新诊断

1. 增大 `LIN_SLAVE_FRAME_SLOTS_NUMBER`（应用帧数 + 2）。
2. 把 LDF 应用帧注册进同一 `lin_var`（后续 Phase2 再做）。

**Phase1 建议用做法 A**，避免 IRQ 冲突。

---

## 7. 上位机验证步骤（TCANLINPro）

NAD = `0x02`，诊断请求 PID `0x3C`，按顺序发送：

```text
1. 10 03
   期望 3D: 02 06 50 03 00 32 01 F4

2. 14 FF FF FF
   期望 3D: 02 01 54 FF FF FF FF FF

3. 85 02
   期望 3D: 02 02 C5 02 FF FF FF FF

4. 28 03 01
   期望 3D: 02 02 68 03 FF FF FF FF

5. 3E 00（可选，保持扩展会话）
   期望 3D: 02 02 7E 00 FF FF FF FF
```

若某步无响应，检查：

- `UART0_Handler` 是否调到 `LIN_vSlaveFrameProcessor`
- `bl_lin_stack_task()` 是否周期调用
- `BL_BUILD_ROLE=BL_ROLE_APP` 是否生效
- NAD 是否为 `0x02`

---

## 8. 数据流（便于对照）

```text
主机 3C
  → UART0 ISR → lin_driver
  → lin_var (3C 槽) → tp_request_process
  → tp_service_id_process
  → diag_profile_app_process   [BL_ROLE_APP]
       10 → diag_session_control → 50 03 ...
       14 → diag_clear_dtc       → 54
       85 → diag_control_dtc_setting → C5 02
       28 → diag_communication_control → 68 03
  → tp_response_process 组 3D → 下一调度周期发出
```

---

## 9. Phase2 接功能（后续）

在 stub 文件中取消注释并接 `bl_app_port` 回调：

| 文件 | 接功能 |
|------|--------|
| `diag_clear_dtc.c` | `DTC_Erase()` |
| `diag_dtc_setting.c` | 停/启 DTC 记录 |
| `diag_comm_control.c` | `LIN_Disable()` 等 |
| `diag_session.c` `10 02` | `bl_app_enter_bootloader()` 写魔数+复位 |

---

## 10. 常见问题

| 现象 | 原因 | 处理 |
|------|------|------|
| 全部 `7F xx 11` | 未定义 `BL_ROLE_APP` | 检查 Keil Define |
| `10 03` 回 `7F 10 12` | 未更新 `diag_session.c` | 拉最新 lin_bootloader |
| 完全无 3D | IRQ 未接 / 旧 LIN 占 UART | 做法 A 禁用旧 LIN |
| 链接错误 `iap_` | App 误链 Iap | 移除 iap_core.c |
| 重复 `SysTick_Handler` | 与 App 冲突 | 加 `BL_TIMER_NO_SYSTICK_HANDLER` |
| S3 超时回默认会话 | 5s 无诊断活动 | 正常；发 `3E 00` 刷新 |

---

## 11. 最小改动检查表

- [ ] Keil Define: `BL_BUILD_ROLE=BL_ROLE_APP`, `BL_TIMER_NO_SYSTICK_HANDLER`
- [ ] Include 路径已加 Config/Lin/Tp/Diag/Platform/AppIf/Sec
- [ ] 源文件按第 4 节加入，Boot/Iap 未加入
- [ ] `bl_lin_stack_init()` 已调用
- [ ] `bl_timer_1ms_isr()` + `bl_lin_stack_task()` 周期调用
- [ ] `UART0_Handler` / `DMAC_CH0_Handler` 已改
- [ ] 旧 LIN UART0 初始化已禁用（Phase1）
- [ ] TCANLINPro 验证 10 03 / 14 / 85 / 28

完成以上即可进入 Phase2 接业务回调。

---

## 12 block: App→Boot DFU handoff (11 01 / 51 01)

App (`diag_reset.c`):

```text
10 03 → 14 → 85 → 28 → 11 01 → 51 01 → magic @ 0x20001FFC → reset
```

Boot (`bl_boot.c`):

| Step | Action |
|------|--------|
| `bl_boot_should_jump` | Magic present → stay in Boot |
| `bl_boot_on_stay` | Auto **programming session 02**, lock 27, start S3, **clear magic** |
| Host | Wait for App **`51 01`**, then after reset continue with **`27 01`** |

Normal power-on (no magic): jump to App if valid; else Boot **default session 01**.
