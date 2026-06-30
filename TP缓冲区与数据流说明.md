# TP 缓冲区结构与数据流说明

> **工程：** `lin_bootloader/`  
> **核心文件：** `Tp/inc/tp_core.h`、`Tp/src/tp_var.c`、`Tp/src/tp_core.c`、`Lin/src/lin_var.c`

---

## 1. 结构体字段详解

### 1.1 `LIN_S_TL_BUFFER_STRU` — TP 层缓冲区描述

该结构体**不直接持有大块内存**，而是描述「指向哪块内存、长度多少、用哪个环形队列管理」。

| 字段 | 类型 | 本工程实际值/用法 | 含义 |
|------|------|-------------------|------|
| `u16TLFifoLength` | `uint16_t` | `512` | TX 环形队列底层池 `pu8TLTxFifoBuffer` 的总字节数。必须为 2 的幂。 |
| `psTLRxFifo` | `RB_S_RING_BUFFER_STRU *` | **`NULL`（未使用）** | 原版灵犀栈支持 RX 多帧排队；Boot 简化为**单槽接收**，不用 RX 环形队列。 |
| `psTLTxFifo` | `RB_S_RING_BUFFER_STRU *` | `&s_sTpTxFifo` | TX 环形队列控制块指针，管理待发送的 0x3D 诊断响应帧。 |
| `pu8TLRxFifoBuffer` | `uint8_t *` | `s_u8TpRxBuffer[8]` | **名称为 Fifo，实为单帧槽**：存放最近一帧 0x3C 的 8 字节 LIN 数据（NAD+PCI+数据）。 |
| `pu8TLTxFifoBuffer` | `uint8_t *` | `s_u8TpTxFifoPool[512]` | TX 环形队列数据池。每帧固定写 8 字节，最多可缓存 64 帧响应。 |
| `u16PDUBufferLength` | `uint16_t` | `550` | 多帧（FF+CF）重组时，PDU 缓冲区的最大容量。 |
| `pu8PDUDataBuffer` | `uint8_t *` | `s_u8TpPduBuffer[550]` | 多帧 UDS 请求重组缓冲区。内容格式：`[SID][payload...]`。 |

**内存实例（`tp_var.c`）：**

```c
static uint8_t s_u8TpRxBuffer[8];        // pu8TLRxFifoBuffer
static uint8_t s_u8TpTxFifoPool[512];    // pu8TLTxFifoBuffer
static uint8_t s_u8TpPduBuffer[550];     // pu8PDUDataBuffer
static RB_S_RING_BUFFER_STRU s_sTpTxFifo; // psTLTxFifo 指向
```

---

### 1.2 `LIN_S_TL_PROCESSOR_STRU` — TP 处理器运行时状态

该结构体是 TP 层的**状态机 + 配置**，与 `LIN_S_TL_BUFFER_STRU` 配合工作。

| 字段 | 类型 | 含义 |
|------|------|------|
| `psBuffer` | `LIN_S_TL_BUFFER_STRU *` | 指向上述缓冲区描述结构，所有缓冲访问通过它进行。 |
| `u8Nad` | `uint8_t` | 本节点 NAD，Boot 中为 `0x02`（`BL_NAD`）。用于校验请求 NAD、填充响应 NAD。 |
| `u16RxFrameNum` | `uint16_t` | 接收帧序号（原版灵犀栈用于多帧排队）。**Boot 中初始化后未使用。** |
| `u8IsPDUPacket` | `uint8_t` | 多帧接收标志：`0`=空闲；`1`=已收到 FF，正在等待后续 CF。 |
| `u8PDUFrameIndex` | `uint8_t` | 期望的下一个 CF 序号（1→2→3…，低 4 位，0x0~0xF 循环）。 |
| `u16PDUDataLength` | `uint16_t` | 多帧 PDU 中 **UDS 载荷总长度**（不含 SID，即 FF 里声明长度 − 1）。 |
| `u16PDUDataIndex` | `uint16_t` | 当前已写入 `pu8PDUDataBuffer` 的字节数（含 SID）。 |
| `u32ErrorCount` | `uint32_t` | TP 解析错误累计计数（NAD/PCI/长度/序号错误时递增）。 |

**多帧相关字段协作关系：**

```
FF 到达 → u8IsPDUPacket=1, u8PDUFrameIndex=1
         → u16PDUDataLength = 总载荷长度
         → u16PDUDataIndex = 已拷贝字节数（首帧 5 字节：SID+4 数据）

CF 到达 → 校验 u8PDUFrameIndex 与 PCI 序号
         → 追加 6 字节到 pu8PDUDataBuffer
         → u16PDUDataIndex += 6
         → u8PDUFrameIndex++

收齐   → u16PDUDataIndex > u16PDUDataLength
         → 调用 diag，tp_pdu_reset() 清零多帧状态
```

---

### 1.3 关联结构：`RB_S_RING_BUFFER_STRU`（环形队列）

仅 **TX 方向**使用，定义在 `Lin/inc/lin_fifo.h`。

| 字段 | 含义 |
|------|------|
| `u32Read` | 读指针（逻辑序号，非直接下标） |
| `u32Write` | 写指针 |
| `u32Mask` | `池大小 - 1`，用于取模 |
| `pvPool` | 指向 `pu8TLTxFifoBuffer`（512 字节池） |

**操作：**

- 写：`tp_queue_tx_frame()` → `RB_u32Write(..., 8字节, force=1)`
- 读：`tp_xmit_tx_data()` → `RB_u32Read(..., 8字节)`（LIN 发 0x3D 时取出）

---

## 2. 全工程缓冲区一览

除 TP 结构体内的缓冲外，Boot 工程中还有以下缓冲区参与数据路径：

| 缓冲区 | 位置 | 大小 | 作用 |
|--------|------|------|------|
| `s_u8RxFrameBuffer` | `lin_var.c` | 9 B | LIN 帧槽 0x3C 的 DMA/ISR 接收区 |
| `s_u8TxFrameBuffer` | `lin_var.c` | 9 B | LIN 帧槽 0x3D 的发送区（+1 为校验和位） |
| `s_u8RxPendingFrame` | `lin_var.c` | 9 B | ISR → 主循环的 RX 暂存（避免 ISR 与 poll 竞争） |
| `u8Frame`（栈） | `lin_var.c` | 9 B | 主循环从 pending 拷贝出的本地帧 |
| `u8FrameBuffer`（栈） | `tp_core.c` | 8 B | TP 解析/组帧时的临时 LIN 帧 |
| `u8ReadBackBuffer` | `lin_driver.c` 句柄内 | 9 B | 从机发送时 UART 回读校验 |
| `s_u8XferBuffer` | `diag_download.c` | 128 B | `0x36` 下载块暂存（`BL_DIAG_DOWNLOAD_BLOCK_STRIDE`） |
| `u8Chunk`（栈） | `bl_flash.c` | 16 B | Flash 编程时分块写入 |
| `u8Resp` 等（栈） | 各 `diag_*.c` | 若干 | UDS 正响应载荷，传入 `tp_response_process` |
| `s_pu8ProgData`（指针） | `bl_flash.c` | — | 指向 `s_u8XferBuffer`，异步写 Flash 期间**不得覆盖**该缓冲 |

---

## 3. 接收路径（诊断仪 → UDS 处理）

### 3.1 单帧（SF）请求 — 例如 `10 02`

```
诊断仪发 LIN 0x3C（8 字节）
    │
    ▼ ① 硬件层
UART0 + DMA1_CH0 → 写入帧槽数据区
    s_u8RxFrameBuffer[0..7]     （lin_var.c，绑定 0x3C 帧槽）
    │
    ▼ ② ISR 完成回调（中断上下文）
lin_var_xfer_complete()
    memcpy → s_u8RxPendingFrame[8]
    s_u8RxPending = 1
    │
    ▼ ③ 主循环（bl_run_forever → lin_var_poll）
lin_var_process_rx()
    关中断拷贝 → 栈上 u8Frame[8]
    │
    ▼ ④ 送入 TP 单槽
tp_recv_rx_data()
    memcpy → s_u8TpRxBuffer (= pu8TLRxFifoBuffer)
    │
    ▼ ⑤ TP 解析
tp_request_process()
    再拷贝到栈 u8FrameBuffer[8]
    → tp_request_sf()
    → tp_service_id_process(SID, psSF->u8Data, len)
         │  SF 载荷指针指向 u8FrameBuffer 内部，不再拷贝
         ▼
    diag_core_sid_process() → diag_session_control() 等
```

**SF 路径不经过 `pu8PDUDataBuffer`，也不经过 RX 环形队列。**

---

### 3.2 多帧（FF + CF）请求 — 长 UDS 请求

每一帧 0x3C 仍走 ①→④ 相同路径；在 ⑤ 根据 PCI 类型分支：

```
第一帧 FF：
    tp_request_ff()
        → tp_pdu_reset() 清空旧状态
        → 解析总长度 → u16PDUDataLength
        → memcpy(SID+前4字节) → pu8PDUDataBuffer[0..4]
        → u16PDUDataIndex = 5
        → u8IsPDUPacket = 1, u8PDUFrameIndex = 1
        → 返回 TP_REQ_PENDING（等 CF）

后续帧 CF（可能多帧）：
    tp_request_cf()
        → 校验 CF 序号 == u8PDUFrameIndex
        → memcpy(6字节) → pu8PDUDataBuffer[u16PDUDataIndex]
        → u16PDUDataIndex += 6, u8PDUFrameIndex++
        → 若未收齐：返回 TP_REQ_PENDING
        → 若收齐：tp_service_id_process(
                        pu8PDUDataBuffer[0],           // SID
                        &pu8PDUDataBuffer[1],          // 载荷
                        u16PDUDataLength)
           → tp_pdu_reset()
```

**多帧时 `pu8PDUDataBuffer` 是唯一承载完整 UDS 请求的缓冲区。**

---

## 4. 发送路径（UDS 响应 → 诊断仪）

```
diag_xxx() 组好响应字节（栈上 u8Resp[]）
    │
    ▼
tp_response_process(RSid, data, len)
    组 LIN 帧到栈 u8FrameBuffer[8]
    ├─ len ≤ 5：组 SF（PCI=0）
    └─ len > 5：组 FF + 多个 CF
    │
    ▼
tp_queue_tx_frame()
    RB_u32Write → s_u8TpTxFifoPool（TX 环形队列，每帧 8 字节）
    │
    ▼  等待主机发 0x3D 头
lin_var_xfer_start()（ISR，主机请求响应帧时）
    tp_xmit_tx_data()
        RB_u32Read ← 从环形队列取 8 字节
        → 写入 s_u8TxFrameBuffer
    │
    ▼
lin_driver 通过 UART 发出 0x3D 帧
```

**注意：** 响应先进入 TX 环形队列，**不会立即上总线**；必须等主机下一次调度 0x3D 帧槽，从机在中断里 `xfer_start` 才取出并发送。若队列空，会填 `0xFF` 并计 `s_u32IsrTxEmptyCount`。

---

## 5. 下载路径（`0x36 TransferData` 专用缓冲链）

以编程会话下载 App 为例，在 TP/UDS 之后还有一条 **Flash 写入链**：

```
tp_service_id_process → diag_transfer_data(pu8Data, len)
    │  pu8Data 来自：
    │    SF：指向 tp 栈帧内数据
    │    MF：指向 pu8PDUDataBuffer[1]
    │
    ▼
memcpy(载荷) → s_u8XferBuffer[128]     （diag_download.c）
    │
    ▼
iap_program_block_begin(addr, s_u8XferBuffer, len, blockSeq)
    → 先回 0x78 pending（在 begin 里）
    → bl_flash_program_start() 保存指针 s_pu8ProgData = s_u8XferBuffer
    │
    ▼ 主循环异步
bl_flash_poll()
    每次从 s_pu8ProgData 拷 16 字节 → 栈 u8Chunk[16]
    → bl_flash_program() 写入 Flash
    │
    ▼ 完成后
iap_task()
    diag_download_crc_feed() 从 Flash 读数据累加 CRC
    tp_response_process(0x76, blockSeq) → 进入 TX 环形队列
```

**关键约束：** `s_u8XferBuffer` 在 `bl_flash_poll()` 完成前不能被下一次 `0x36` 覆盖；因此 `iap_is_busy()` 会拒绝并发下载。

---

## 6. 缓冲区使用时序总览

### 6.1 正常 UDS 问答（单帧）

| 顺序 | 缓冲区 | 读/写 | 时机 |
|------|--------|-------|------|
| 1 | `s_u8RxFrameBuffer` | 写 | DMA/UART 收 0x3C |
| 2 | `s_u8RxPendingFrame` | 写 | RX 完成 ISR |
| 3 | `u8Frame`（lin_var 栈） | 读/写 | 主循环 poll |
| 4 | `s_u8TpRxBuffer` | 写 | `tp_recv_rx_data` |
| 5 | `u8FrameBuffer`（tp 栈） | 读 | `tp_request_process` |
| 6 | 诊断函数栈参数 | 读 | `diag_*` 处理 |
| 7 | `u8FrameBuffer`（tp 栈） | 写 | `tp_response_process` 组响应 |
| 8 | `s_u8TpTxFifoPool` | 写 | `tp_queue_tx_frame` |
| 9 | `s_u8TxFrameBuffer` | 写 | 主机要 0x3D 时 ISR 读出 |
| 10 | UART 硬件 | 发 | `lin_driver` 发送 |

### 6.2 多帧 UDS 请求

在顺序 4~5 之间，FF/CF 会反复使用：

- **写** `pu8PDUDataBuffer`（`s_u8TpPduBuffer`）
- **读/写** `LIN_S_TL_PROCESSOR_STRU` 多帧状态字段

收齐后才进入诊断层，后续与单帧相同。

### 6.3 异步擦除 / 编程

| 顺序 | 缓冲区/状态 | 说明 |
|------|-------------|------|
| 1 | `pu8PDUDataBuffer` 或 SF 栈 | UDS 请求传入 `diag_routine` / `diag_transfer_data` |
| 2 | `s_u8XferBuffer`（仅 0x36） | 下载块落地 |
| 3 | `s_pu8ProgData` 指针 | 指向 xfer 缓冲，供 poll 读取 |
| 4 | `u8Chunk[16]` | Flash 写入分块 |
| 5 | `s_u8TpTxFifoPool` | 异步完成后 `iap_task` 组 0x71/0x76 响应入队 |

---

## 7. 数据流示意图

### 7.1 接收（RX）

```mermaid
flowchart LR
    A[LIN 总线 0x3C] --> B[s_u8RxFrameBuffer]
    B --> C[s_u8RxPendingFrame]
    C --> D[s_u8TpRxBuffer]
    D --> E{PCI 类型}
    E -->|SF| F[diag 直接处理]
    E -->|FF+CF| G[s_u8TpPduBuffer]
    G --> F
```

### 7.2 发送（TX）

```mermaid
flowchart LR
    A[diag 组 u8Resp] --> B[tp_response_process]
    B --> C[s_u8TpTxFifoPool 环形队列]
    C --> D[s_u8TxFrameBuffer]
    D --> E[LIN 总线 0x3D]
```

### 7.3 下载写 Flash

```mermaid
flowchart LR
    A[UDS 0x36 载荷] --> B[s_u8XferBuffer]
    B --> C[bl_flash s_pu8ProgData]
    C --> D[u8Chunk 16B]
    D --> E[App Flash]
    E --> F[CRC 累加器]
```

---

## 8. 与原版灵犀栈的差异（便于对照）

| 项目 | 原版设计 | 本 Boot 实现 |
|------|----------|--------------|
| `psTLRxFifo` | 可有 RX 环形队列 | **NULL，未用** |
| `pu8TLRxFifoBuffer` | 可能作为 RX 队列池 | **仅 8 字节单槽** |
| `u16RxFrameNum` | 帧序号管理 | **未使用** |
| RX 触发 | 可能 5ms 任务轮询 | **ISR 置 pending + 主循环 poll** |
| TX 触发 | 类似 | **0x3D 帧槽 ISR 取 TX 队列** |

---

## 9. 常见问题

**Q：`pu8TLRxFifoBuffer` 为什么叫 Fifo 但只有 8 字节？**  
A：继承自灵犀 `lin_tl.h` 命名。Boot 简化了 RX 路径，只保留「最新一帧」槽位，未实现 RX 环形队列。

**Q：多帧响应（正响应 > 5 字节）存在哪？**  
A：`tp_response_process` 在栈上组帧后，**逐帧 8 字节**写入 `s_u8TpTxFifoPool`，不占用 `pu8PDUDataBuffer`（PDU 缓冲仅用于 RX 多帧重组）。

**Q：`0x36` 为什么要有 `s_u8XferBuffer`，不直接从 PDU 写 Flash？**  
A：SF 载荷在 TP 栈帧里，MF 在 PDU 缓冲里，生命周期短；拷贝到独立 128B 缓冲后，可安全交给异步 `bl_flash_poll()`，且在同一缓冲上累加 CRC 前数据不会被下一帧覆盖。

**Q：TX 队列满了怎么办？**  
A：`tp_queue_tx_frame` 使用 `RB_u32Write(..., force=1)` 强制写入；池满时行为取决于环形队列实现，应保证响应及时被 0x3D 取走，否则可能覆盖旧帧。
