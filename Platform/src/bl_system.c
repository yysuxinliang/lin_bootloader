#include "bl_system.h"
#include "bl_build.h"
#include "lcm32f039.h"
#include "lcm32f039_gpio.h"
#include "lcm32f039_rcc.h"
#include "lcm32f039_uart.h"

void bl_dbg_uart_init(void)
{
  GPIO_InitTypeDef gpio;
  UART_InitTypeDef uart;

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
  uart.UART_BaudRate            = 256000u;
  uart.UART_WordLength          = UART_WordLength_8b;
  uart.UART_StopBits            = UART_StopBits_1;
  uart.UART_Parity              = UART_Parity_No;
  uart.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
  uart.UART_Mode                = UART_Mode_Rx | UART_Mode_Tx;
  UART_Init(UART1, &uart);
  UART_Cmd(UART1, ENABLE);
}

void bl_dbg_putc(char c)
{
#if BL_DEBUG_PRINT
  while ((UART1->FR & UARTFR_TXFF) != 0u)
  {
  }
  UART1->DR = (uint32_t)(uint8_t)c;
#else
  (void)c;
#endif
}

void bl_dbg_print_str(const char *str)
{
  while ((str != 0) && (*str != '\0'))
  {
    bl_dbg_putc(*str++);
  }
}

static void bl_dbg_print_hex_nibble(uint8_t n)
{
  if (n < 10u)
    bl_dbg_putc((char)('0' + n));
  else
    bl_dbg_putc((char)('A' + (n - 10u)));
}

void bl_dbg_print_hex(const uint8_t *data, uint8_t len)
{
  uint8_t i;

  if (data == 0)
    return;

  for (i = 0u; i < len; i++)
  {
    bl_dbg_print_hex_nibble((uint8_t)(data[i] >> 4));
    bl_dbg_print_hex_nibble((uint8_t)(data[i] & 0x0Fu));
    if (i + 1u < len)
      bl_dbg_putc(' ');
  }
}

void bl_dbg_print_hex32(uint32_t val)
{
  uint8_t u8Buf[4];

  u8Buf[0] = (uint8_t)((val >> 24) & 0xFFu);
  u8Buf[1] = (uint8_t)((val >> 16) & 0xFFu);
  u8Buf[2] = (uint8_t)((val >> 8) & 0xFFu);
  u8Buf[3] = (uint8_t)(val & 0xFFu);
  bl_dbg_print_hex(u8Buf, 4u);
}

void bl_dbg_print_u32(uint32_t val)
{
  char buf[11];
  int8_t i = 0;
  int8_t j;

  if (val == 0u)
  {
    bl_dbg_putc('0');
    return;
  }

  while (val > 0u)
  {
    buf[i++] = (char)('0' + (val % 10u));
    val /= 10u;
  }

  for (j = i - 1; j >= 0; j--)
    bl_dbg_putc(buf[j]);
}
