#include "bl_system.h"
#include "bl_cfg.h"
#include "lcm32f039.h"
#include "lcm32f039_gpio.h"
#include "lcm32f039_rcc.h"
#include "lcm32f039_uart.h"

#if BL_DEBUG_DFU_MAGIC

#define BL_DBG_UART_BAUD  256000u

static uint8_t s_u8DbgReady;

static void bl_dbg_wait_tx_idle(void)
{
  /* Wait until TX FIFO empty and UART not busy (flush before jump-to-app). */
  while ((UART1->FR & UARTFR_TXFE) == 0u)
  {
  }
  while ((UART1->FR & UARTFR_BUSY_Msk) != 0u)
  {
  }
}

void bl_dbg_init(void)
{
  GPIO_InitTypeDef gpio;
  UART_InitTypeDef uart;

  /*
   * Match App MCAL_USART_Init (PA2/PA3 UART1 @ 256000):
   * clock source must be RCH — APB1 early in Boot often yields wrong baud.
   */
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART1, ENABLE);

  GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_1);
  GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_1);
  gpio.GPIO_Pin   = GPIO_Pin_2 | GPIO_Pin_3;
  gpio.GPIO_Mode  = GPIO_Mode_AF;
  gpio.GPIO_Speed = GPIO_Speed_Level_2;
  gpio.GPIO_OType = GPIO_OType_PP;
  gpio.GPIO_PuPd  = GPIO_PuPd_NOPULL;
  GPIO_Init(GPIOA, &gpio);

  RCC_UART1CLKConfig(RCC_UART1CLK_RCH);

  UART_StructInit(&uart);
  uart.UART_BaudRate            = BL_DBG_UART_BAUD;
  uart.UART_WordLength          = UART_WordLength_8b;
  uart.UART_StopBits            = UART_StopBits_1;
  uart.UART_Parity              = UART_Parity_No;
  uart.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
  uart.UART_Mode                = UART_Mode_Rx | UART_Mode_Tx;
  UART_Init(UART1, &uart);
  UART_Cmd(UART1, ENABLE);

  s_u8DbgReady = 1u;
  bl_dbg_wait_tx_idle();
}

void bl_dbg_putc(char c)
{
  if (s_u8DbgReady == 0u)
    return;

  while ((UART1->FR & UARTFR_TXFF) != 0u)
  {
  }
  UART1->DR = (uint32_t)(uint8_t)c;
}

void bl_dbg_print_str(const char *ps)
{
  if (ps == 0)
    return;

  while (*ps != '\0')
  {
    bl_dbg_putc(*ps);
    ps++;
  }
  bl_dbg_wait_tx_idle();
}

void bl_dbg_print_u32_hex(uint32_t u32Val)
{
  static const char s_acHex[] = "0123456789ABCDEF";
  uint8_t u8I;

  bl_dbg_print_str("0x");
  for (u8I = 0u; u8I < 8u; u8I++)
  {
    uint8_t u8Nibble = (uint8_t)((u32Val >> (28u - (uint8_t)(u8I * 4u))) & 0xFu);
    bl_dbg_putc(s_acHex[u8Nibble]);
  }
  bl_dbg_wait_tx_idle();
}

#else /* !BL_DEBUG_DFU_MAGIC */

void bl_dbg_init(void) { }
void bl_dbg_putc(char c) { (void)c; }
void bl_dbg_print_str(const char *ps) { (void)ps; }
void bl_dbg_print_u32_hex(uint32_t u32Val) { (void)u32Val; }

#endif /* BL_DEBUG_DFU_MAGIC */
