#include "tp_var.h"
#include "diag_cfg.h"
#include "bl_timer.h"
#include "bl_cfg.h"
#include "lin_fifo.h"
#include "lcm32f039.h"

static uint8_t s_u8TpRxBuffer[LIN_TL_FRAME_DATA_LENGTH];
static uint8_t s_u8TpTxFifoPool[512];
static uint8_t s_u8TpPduBuffer[550];

static RB_S_RING_BUFFER_STRU s_sTpTxFifo;

static LIN_S_TL_BUFFER_STRU s_sTpBuffer = {
  .u16TLFifoLength    = sizeof(s_u8TpTxFifoPool),
  .psTLRxFifo         = 0,
  .psTLTxFifo         = &s_sTpTxFifo,
  .pu8TLRxFifoBuffer  = s_u8TpRxBuffer,
  .pu8TLTxFifoBuffer  = s_u8TpTxFifoPool,
  .u16PDUBufferLength = sizeof(s_u8TpPduBuffer),
  .pu8PDUDataBuffer   = s_u8TpPduBuffer
};

static LIN_S_TL_PROCESSOR_STRU s_sTpProcessor;

/* P2_ECU_max: age of pending TX until first 3D consumes it. */
static volatile uint8_t  s_u8TxAgeArmed;
static volatile uint32_t s_u32TxReadyMs;

/* Save/restore PRIMASK — safe from ISR (plain __enable_irq() would reopen nesting). */
#define TP_VAR_ENTER_CRITICAL(u32Primask)  do { (u32Primask) = __get_PRIMASK(); __disable_irq(); } while (0)
#define TP_VAR_EXIT_CRITICAL(u32Primask)   __set_PRIMASK(u32Primask)

void tp_var_init(void)
{
  s_u8TxAgeArmed = 0u;
  s_u32TxReadyMs = 0u;
  tp_init(&s_sTpProcessor, BL_NAD, &s_sTpBuffer);
}

LIN_S_TL_PROCESSOR_STRU *tp_var_get_processor(void)
{
  return &s_sTpProcessor;
}

void tp_var_flush_tx(void)
{
  uint32_t u32Primask;

  TP_VAR_ENTER_CRITICAL(u32Primask);
  s_sTpTxFifo.u32Read  = 0u;
  s_sTpTxFifo.u32Write = 0u;
  s_u8TxAgeArmed       = 0u;
  tp_transport_reset(&s_sTpProcessor);
  TP_VAR_EXIT_CRITICAL(u32Primask);
}

uint32_t tp_var_tx_write(const void *pvData, uint32_t u32Size, uint8_t u8Force)
{
  uint32_t u32Primask;
  uint32_t u32Written;

  TP_VAR_ENTER_CRITICAL(u32Primask);
  u32Written = RB_u32Write(&s_sTpTxFifo, pvData, u32Size, u8Force);
  TP_VAR_EXIT_CRITICAL(u32Primask);
  return u32Written;
}

uint32_t tp_var_tx_read(void *pvData, uint32_t u32Size)
{
  uint32_t u32Primask;
  uint32_t u32Read;

  TP_VAR_ENTER_CRITICAL(u32Primask);
  u32Read = RB_u32Read(&s_sTpTxFifo, pvData, u32Size, 0u);
  TP_VAR_EXIT_CRITICAL(u32Primask);
  return u32Read;
}

uint32_t tp_var_tx_peek(void *pvData, uint32_t u32Size)
{
  uint32_t u32Primask;
  uint32_t u32Read;

  TP_VAR_ENTER_CRITICAL(u32Primask);
  u32Read = RB_u32Read(&s_sTpTxFifo, pvData, u32Size, 1u);
  TP_VAR_EXIT_CRITICAL(u32Primask);
  return u32Read;
}

uint8_t tp_var_tx_fifo_empty(void)
{
  uint32_t u32Primask;
  uint8_t  u8Empty;

  TP_VAR_ENTER_CRITICAL(u32Primask);
  u8Empty = (s_sTpTxFifo.u32Read == s_sTpTxFifo.u32Write) ? 1u : 0u;
  TP_VAR_EXIT_CRITICAL(u32Primask);
  return u8Empty;
}

void tp_var_on_response_queued(void)
{
  /* Stamp once per pending response (keep first ready time for MF). */
  if (s_u8TxAgeArmed == 0u)
  {
    s_u8TxAgeArmed = 1u;
    s_u32TxReadyMs = bl_timer_get_ms();
  }
}

void tp_var_clear_tx_age(void)
{
  s_u8TxAgeArmed = 0u;
}

uint8_t tp_var_tx_age_expired(void)
{
  if (s_u8TxAgeArmed == 0u)
    return 0u;

  if (tp_var_tx_fifo_empty() != 0u)
  {
    s_u8TxAgeArmed = 0u;
    return 0u;
  }

  return ((bl_timer_get_ms() - s_u32TxReadyMs) >= BL_DIAG_P2_ECU_MAX_MS) ? 1u : 0u;
}
