# LIN Bootloader 代码框架说明

> **工程路径：** `lin_bootloader/`  
> **Keil 工程：** `Projects/demo.uvprojx`  
> **目标 MCU：** LCM32F039  
> **功能：** LIN 诊断帧（0x3C/0x3D）承载 UDS，完成 App 擦除、下载、CRC 校验与跳转

---

## 1. 分层架构

```
诊断仪 (LIN Master)
    │  0x3C 请求 / 0x3D 响应
    ▼
┌─────────────────────────────────────────┐
│  App        入口、调度、中断向量绑定        │
├─────────────────────────────────────────┤
│  Lin        LIN 从机协议栈、帧收发 glue    │
├─────────────────────────────────────────┤
│  Tp         ISO-TP 单帧/多帧组包与解析     │
├─────────────────────────────────────────┤
│  Diag       UDS 服务分发与响应             │
├─────────────────────────────────────────┤
│  Iap        擦写流程与 Flash 异步任务衔接   │
├─────────────────────────────────────────┤
│  Platform   板级、定时、Flash、跳转、CRC   │
├─────────────────────────────────────────┤
│  Config     内存布局、协议参数、编译开关    │
├─────────────────────────────────────────┤
│  Device     启动文件、芯片头文件            │
├─────────────────────────────────────────┤
│  Driver     厂商外设驱动库（HAL/SPL）      │
└─────────────────────────────────────────┘
```

**主循环数据流：**

```
lin_var_poll() → tp_request_process() → diag_core_sid_process()
                                              ↓
                                    iap_* / bl_flash_*（异步擦写）
```

---

## 2. 目录与文件说明

### 2.1 `App/` — 应用入口与调度

| 文件 | 作用 |
|------|------|
| `src/main.c` | 程序入口。初始化调试口 → `bl_startup_init()` → 尝试 `bl_boot_try_run_app()` 跳转 App；否则进入 `bl_run_forever()` 主循环。定义 `UART0_Handler`、`DMAC_CH0_Handler` 中断入口。 |
| `src/bl_startup.c` | 上电初始化编排：依次调用板级、定时器、Flash、IAP、诊断、LIN 各模块 init。 |
| `src/bl_scheduler.c` | Boot 主循环 `bl_run_forever()`：轮询 LIN 收帧、Flash 状态机、IAP 异步任务、诊断 S3 超时。 |
| `inc/bl_main.h` | `main` 相关声明（如有）。 |
| `inc/bl_startup.h` | `bl_startup_init()` 声明。 |
| `inc/bl_scheduler.h` | `bl_run_forever()` 声明。 |

---

### 2.2 `Config/` — 全局配置（仅头文件）

| 文件 | 作用 |
|------|------|
| `bl_memory.h` | Flash/RAM 地址布局：Boot 区 `0x08000000`（16KB）、App 起始 `0x08004000`、有效标志页 `0x0800FE00`、DFU 魔数 RAM 地址等。 |
| `bl_build.h` | 编译开关：`BL_STAY_IN_BOOT`、`BL_DEBUG_PRINT`、`BL_CPU_CLK_HZ` 等。 |
| `bl_protocol.h` | LIN 通信参数：波特率 19200、NAD `0x02`。 |
| `bl_diag_cfg.h` | UDS 服务 ID、Routine ID、NRC 码、P2/S3 超时、下载块长度等诊断协议常量。 |

---

### 2.3 `Platform/` — 平台服务层

| 文件 | 作用 |
|------|------|
| `src/bl_board.c` | 板级外设初始化：LIN 用 UART0（PF6/PF7）、DMA RX、GPIO、NVIC；LIN 收发硬件抽象回调供 `lin_driver` 调用。 |
| `src/bl_system.c` | 调试 UART1（PA2/PA3，256000）初始化与 `bl_dbg_print_*` 打印函数；受 `BL_DEBUG_PRINT` 控制。 |
| `src/bl_timer.c` | 1ms SysTick 定时器；提供 `bl_timer_get_ms()`；`SysTick_Handler` 在此实现。 |
| `src/bl_flash.c` | App 区 Flash 擦除/编程状态机（非阻塞 `bl_flash_poll()`）；有效标志读写；保护 Boot 区不被擦写。 |
| `src/bl_crc.c` | 软件 CRC-32（标准多项式 `0x04C11DB7`），用于下载完成后整镜像校验。 |
| `src/bl_boot.c` | Boot/App 切换：检查 App 有效性与 DFU 魔数、向量重定向到 RAM、关闭 SysTick/NVIC 后跳转 App `Reset_Handler`；系统复位 `bl_boot_reset_system()`。 |
| `inc/bl_board.h` | 板级初始化接口声明。 |
| `inc/bl_system.h` | 调试打印接口声明。 |
| `inc/bl_timer.h` | 毫秒计时接口声明。 |
| `inc/bl_flash.h` | Flash 状态机与擦写接口声明。 |
| `inc/bl_crc.h` | CRC 计算接口声明。 |
| `inc/bl_boot.h` | 跳转 App、检查有效性、系统复位接口声明。 |
| `inc/bl_types.h` | 平台层公共类型定义。 |

---

### 2.4 `Lin/` — LIN 通信层

| 文件 | 作用 |
|------|------|
| `src/lin_driver.c` | LIN 从机核心：帧槽注册、Break/Sync/PID 状态机、UART+DMA 收发、校验和；源自灵犀 LIN 从机栈。 |
| `src/lin_var.c` | Boot 侧 LIN 实例 glue：注册 0x3C/0x3D 诊断帧，ISR 收帧后入队，主循环中调用 `tp_request_process()` 处理 UDS 请求。 |
| `src/lin_phy.c` | LIN 物理层工具：PID 计算、Classic/Enhanced 校验和计算。 |
| `src/lin_fifo.c` | 环形缓冲区（Ring Buffer），供 TP 发送队列使用。 |
| `inc/lin_driver.h` | LIN 从机 API、帧槽/句柄结构体定义。 |
| `inc/lin_var.h` | `lin_var_init()`、`lin_var_poll()`、从机句柄获取接口。 |
| `inc/lin_phy.h` | PID、校验和函数声明。 |
| `inc/lin_fifo.h` | 环形缓冲区 API 声明。 |

---

### 2.5 `Tp/` — 传输层（ISO-TP on LIN）

| 文件 | 作用 |
|------|------|
| `src/tp_core.c` | TP 核心：SF/FF/CF 解析与组包、NAD 校验、请求处理 `tp_request_process()`、响应入发送 FIFO `tp_response_process()`。 |
| `src/tp_var.c` | TP 全局实例：分配 RX/TX/Pdu 缓冲区，以 NAD `BL_NAD` 初始化 `LIN_S_TL_PROCESSOR_STRU`。 |
| `inc/tp_core.h` | TP 处理函数与 PCI 相关类型声明。 |
| `inc/tp_var.h` | `tp_var_init()`、`tp_var_get_processor()` 声明。 |
| `src/tp_timer.c` | 预留：TP 超时定时（当前未实现，未加入 Keil 工程）。 |
| `src/tp_lin.c` | 预留：LIN 与 TP 桥接（当前未实现，未加入 Keil 工程）。 |
| `inc/tp_timer.h` | TP 定时接口声明（预留）。 |
| `inc/tp_lin.h` | LIN-TP 桥接接口声明（预留）。 |

---

### 2.6 `Diag/` — UDS 诊断层

| 文件 | 作用 |
|------|------|
| `src/diag_core.c` | UDS SID 分发中心：根据服务 ID 路由到各子模块；对外提供 `tp_service_id_process()` 供 TP 层回调。 |
| `src/diag_session.c` | `0x10` 诊断会话控制：默认会话 / 编程会话切换。 |
| `src/diag_tester.c` | `0x3E` TesterPresent：维持非默认会话。 |
| `src/diag_routine.c` | `0x31` 例程控制：`FF00` 擦除 App、`FF01` 检查 App 有效、`0202` CRC 校验并写有效标志。 |
| `src/diag_download.c` | `0x34/0x36/0x37` 请求下载、传输数据、传输退出；管理下载地址/块序号/CRC 累加。 |
| `src/diag_reset.c` | `0x11` ECU 复位：回复正响应后调用 `bl_boot_reset_system()`。 |
| `src/diag_gen.c` | 诊断公共工具：初始化、发送 NRC、`0x78` 挂起响应、会话正响应组包。 |
| `src/diag_var.c` | 诊断会话状态变量（默认/编程会话）。 |
| `src/diag_timer.c` | S3 会话超时（5s 无 TesterPresent 退回默认会话）。 |
| `inc/diag_core.h` | SID 处理入口声明。 |
| `inc/diag_session.h` | 会话控制声明。 |
| `inc/diag_tester.h` | TesterPresent 声明。 |
| `inc/diag_routine.h` | 例程控制声明。 |
| `inc/diag_download.h` | 下载服务声明。 |
| `inc/diag_reset.h` | ECU 复位声明。 |
| `inc/diag_gen.h` | 公共响应/初始化声明。 |
| `inc/diag_var.h` | 会话状态读写声明。 |
| `inc/diag_timer.h` | S3 定时声明。 |
| `src/diag_security.c` | 预留：`0x27` SecurityAccess（未实现，未加入 Keil 工程）。 |
| `src/diag_rdbi.c` | 预留：`0x22` ReadDataByIdentifier（未实现，未加入 Keil 工程）。 |
| `src/diag_config.c` | 预留：UDS 服务表配置（未实现，未加入 Keil 工程）。 |
| `src/diag_srv_cfg.c` | 预留：Routine/DID 表配置（未实现，未加入 Keil 工程）。 |
| `inc/diag_security.h` | SecurityAccess 声明（预留）。 |
| `inc/diag_rdbi.h` | RDBI 声明（预留）。 |
| `inc/diag_config.h` | 服务表配置声明（预留）。 |
| `inc/diag_srv_cfg.h` | Routine/DID 表声明（预留）。 |

---

### 2.7 `Iap/` — 在线编程应用层

| 文件 | 作用 |
|------|------|
| `src/iap_core.c` | IAP 异步任务核心：擦除/编程请求入口，主循环 `iap_task()` 轮询 Flash 完成后回 UDS 正响应。 |
| `inc/iap_core.h` | IAP 初始化、忙状态查询、擦写开始、`iap_task()` 声明。 |
| `src/iap_appl.c` | 预留：IAP 应用回调（未实现，未加入 Keil 工程）。 |
| `inc/iap_appl.h` | IAP 回调接口声明（预留）。 |

---

### 2.8 `Device/` — 芯片底层

| 文件 | 作用 |
|------|------|
| `Source/ARM/lcm32f039_startup.s` | 复位向量表、`Reset_Handler`、默认中断弱符号；链接在 Flash `0x08000000`。 |
| `Include/lcm32f039.h` | 芯片寄存器定义、外设基地址。 |
| `Include/core_cm0plus.h` 等 | ARM CMSIS 内核头文件（NVIC、SysTick、SCB 等）。 |
| `Include/system_lcm32f039.c` | 系统时钟初始化 `SystemInit()`（如工程包含）。 |

---

### 2.9 `Driver/` — 厂商外设驱动库

Boot 实际主要使用 **UART、DMA、GPIO、RCC、Flash**；其余驱动随 SDK 一并编入工程，供后续扩展。

| 文件 | 作用 |
|------|------|
| `src/lcm32f039_uart.c` / `inc/lcm32f039_uart.h` | UART 驱动（LIN 通信用 UART0）。 |
| `src/lcm32f039_dma.c` / `inc/lcm32f039_dma.h` | DMA 驱动（LIN RX DMA）。 |
| `src/lcm32f039_gpio.c` / `inc/lcm32f039_gpio.h` | GPIO 驱动（引脚复用与电平）。 |
| `src/lcm32f039_rcc.c` / `inc/lcm32f039_rcc.h` | 时钟树配置与外设时钟使能。 |
| `src/lcm32f039_flash.c` / `inc/lcm32f039_flash.h` | 片上 Flash 底层擦写 API（被 `bl_flash.c` 封装）。 |
| `src/lcm32f039_tim.c` / `inc/lcm32f039_tim.h` | 定时器驱动。 |
| `src/lcm32f039_adc.c` / `inc/lcm32f039_adc.h` | ADC 驱动。 |
| `src/lcm32f039_crc.c` / `inc/lcm32f039_crc.h` | 硬件 CRC 驱动（Boot 校验用软件 CRC）。 |
| `src/lcm32f039_i2c.c` / `inc/lcm32f039_i2c.h` | I2C 驱动。 |
| `src/lcm32f039_I2cEmulation.c` | I2C 模拟实现。 |
| `src/lcm32f039_exti.c` / `inc/lcm32f039_exti.h` | 外部中断驱动。 |
| `src/lcm32f039_pwr.c` / `inc/lcm32f039_pwr.h` | 电源管理驱动。 |
| `src/lcm32f039_iwdg.c` / `inc/lcm32f039_iwdg.h` | 独立看门狗驱动。 |
| `src/lcm32f039_dac.c` / `inc/lcm32f039_dac.h` | DAC 驱动。 |
| `src/lcm32f039_eeprom.c` / `inc/lcm32f039_eeprom.h` | EEPROM 驱动。 |
| `src/lcm32f039_acmp.c` / `inc/lcm32f039_acmp.h` | 模拟比较器驱动。 |
| `src/lcm32f039_opa.c` / `inc/lcm32f039_opa.h` | 运放驱动。 |
| `src/lcm32f039_div.c` / `inc/lcm32f039_div.h` | 硬件除法器驱动。 |
| `src/lcm32f039_dbgmcu.c` / `inc/lcm32f039_dbgmcu.h` | 调试 MCU 接口。 |
| `src/lcm32f039_lcd.c` / `inc/lcm32f039_lcd.h` | LCD 驱动。 |
| `src/lcm32f039_ssp.c` / `inc/lcm32f039_ssp.h` | SSP 驱动。 |
| `src/lcm32f039_wt.c` / `inc/lcm32f039_wt.h` | 唤醒定时器驱动。 |
| `inc/define.h` | 驱动层公共宏与类型。 |
| `inc/lcm32f039_type.h` | 基础类型定义。 |
| `inc/lcm32f039_lib.h` | 驱动库汇总头文件。 |

---

### 2.10 `Projects/` — 工程与构建产物

| 文件/目录 | 作用 |
|-----------|------|
| `demo.uvprojx` | Keil 工程文件，定义源文件列表、IROM/IRAM 地址、编译选项。 |
| `demo.uvoptx` | Keil 调试器/断点等用户选项。 |
| `Objects/` | 编译输出（`.hex`、`.o` 等）。 |
| `Listings/` | 链接 map、反汇编列表。 |

---

## 3. 上电执行顺序（简要）

```
startup.s Reset_Handler
    → main()
        → bl_dbg_uart_init()
        → bl_startup_init()
            → bl_board_init / bl_timer_init / bl_flash_init
            → iap_init / diag_init / lin_var_init
        → bl_boot_try_run_app()          // 有效 App → 跳转
        → bl_run_forever()               // 否则留在 Boot
            → lin_var_poll()             // LIN → TP → UDS
            → bl_flash_poll()            // Flash 擦写推进
            → iap_task()                 // 异步 IAP 完成回调
            → diag_timer_task()          // S3 超时
```

---

## 4. 已实现 UDS 服务一览

| SID | 服务 | 实现文件 |
|-----|------|----------|
| `0x10` | DiagnosticSessionControl | `diag_session.c` |
| `0x11` | ECUReset | `diag_reset.c` |
| `0x31` | RoutineControl | `diag_routine.c` |
| `0x34` | RequestDownload | `diag_download.c` |
| `0x36` | TransferData | `diag_download.c` |
| `0x37` | RequestTransferExit | `diag_download.c` |
| `0x3E` | TesterPresent | `diag_tester.c` |

---

## 5. 内存布局（`bl_memory.h`）

| 区域 | 地址 | 大小 |
|------|------|------|
| Boot | `0x08000000` | 16 KB (`0x4000`) |
| App | `0x08004000` | 至有效标志页前 |
| App 有效标志 | `0x0800FE00` | 1 页（512 B），魔数 `0xAC32DA98` |
| 向量重定向 RAM | `0x20000000` | 前 `0xC0` 字节 |
| DFU 魔数 RAM | `0x20001FFC` | `0xFE32CABE` |
