#include "bl_board.h"
#include "bl_cfg.h"
#include "lcm32f039.h"
#include "lcm32f039_gpio.h"
#include "lcm32f039_rcc.h"
#include "lcm32f039_uart.h"
#include "lcm32f039_dma.h"
#include "lcm32f039_tim.h"

void bl_board_lin_gpio_init(void)
{
  GPIO_InitTypeDef gpio;

  GPIO_PinAFConfig(GPIOF, GPIO_PinSource6, GPIO_AF_3);
  GPIO_PinAFConfig(GPIOF, GPIO_PinSource7, GPIO_AF_5);
  gpio.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7;
  gpio.GPIO_Mode  = GPIO_Mode_AF;
  gpio.GPIO_Speed = GPIO_Speed_Level_2;
  gpio.GPIO_OType = GPIO_OType_PP;
  gpio.GPIO_PuPd  = GPIO_PuPd_NOPULL;
  GPIO_Init(GPIOF, &gpio);

  gpio.GPIO_Pin   = GPIO_Pin_11;
  gpio.GPIO_Mode  = GPIO_Mode_OUT;
  gpio.GPIO_Speed = GPIO_Speed_Level_2;
  gpio.GPIO_OType = GPIO_OType_PP;
  gpio.GPIO_PuPd  = GPIO_PuPd_NOPULL;
  GPIO_Init(GPIOA, &gpio);
  GPIO_SetBits(GPIOA, GPIO_Pin_11);
}

#if BL_IS_BOOT()
/** PL011-style baud @ fixed BL_CPU_CLK_HZ — avoids UART_BaudRateConfig/RCC_GetClockFreq. */
static void bl_board_uart_baud_fixed(UART_TypeDef *UARTx, uint32_t u32Baud)
{
  uint32_t u32Div;

  u32Div = (BL_CPU_CLK_HZ * 4u + (u32Baud / 2u)) / u32Baud;
  UARTx->IBRD = (uint16_t)(u32Div >> 6);
  UARTx->FBRD = (uint8_t)(u32Div & 0x3Fu);
}
#endif

void bl_board_lin_uart_init(uint32_t baud)
{
#if !BL_IS_BOOT()
  UART_InitTypeDef uart;
#endif

  UART_DeInit(UART0);
#if BL_IS_BOOT()
  bl_board_uart_baud_fixed(UART0, baud);
  UART0->LCR = UART_WordLength_8b | UART_StopBits_1 | UART_Parity_No;
#else
  UART_StructInit(&uart);
  uart.UART_BaudRate            = baud;
  uart.UART_WordLength          = UART_WordLength_8b;
  uart.UART_StopBits            = UART_StopBits_1;
  uart.UART_Parity              = UART_Parity_No;
  uart.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
  uart.UART_Mode                = UART_Mode_Rx | UART_Mode_Tx;
  UART_Init(UART0, &uart);
#endif
  UART_FIFOLevelConfig(UART0, UART_RXIFLSEL_LEAVEL_1_8, UART_TXIFLSEL_LEAVEL_1_8);
  UART_FIFOEnable(UART0, ENABLE);
  UART_ITConfig(UART0, UART_IT_LINE | UART_IT_RT, ENABLE);
  UART_ClearITPendingBit(UART0, UART_IT_LINE | UART_IT_RT);
  UART_LINCmd(UART0, ENABLE);
  UART_Cmd(UART0, ENABLE);
}

void bl_board_lin_dma_rx_init(void)
{
  DMA_InitTypeDef dma;

  DMA_DeInit(DMA1_Channel0);
  dma.DMA_DIR                = DMA_DIR_PeripheralSRC;
  dma.DMA_MSIZE              = DMA_MSIZE_1;
  dma.DMA_PeripheralInc      = DMA_PeripheralInc_Disable;
  dma.DMA_MemoryInc          = DMA_MemoryInc_Enable;
  dma.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
  dma.DMA_MemoryDataSize     = DMA_MemoryDataSize_Byte;
  dma.DMA_Mode               = DMA_Mode_Normal;
  dma.DMA_Priority           = DMA_Priority_High;
  dma.DMA_M2M                = DMA_M2M_Disable;
  dma.DMA_PeripheralBaseAddr = (uint32_t)&UART0->DR;
  dma.DMA_MemoryBaseAddr     = 0u;
  dma.DMA_BufferSize         = 0u;
  DMA_Init(DMA1_Channel0, &dma);
  DMA_ClearITPendingBit(DMA1_IT_TC0);
  DMA_ITConfig(DMA1_Channel0, DMA1_IT_TC0, ENABLE);
  DMA_RemapConfig(DMA1_Channel0, DMA_ReqNum_0, DMA_REQ_UART0_RX);
}

void bl_board_lin_clk_cmd(uint8_t enable)
{
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART0, (FunctionalState)enable);
}

void bl_board_lin_irq_cmd(uint8_t enable)
{
  if (enable)
    NVIC_EnableIRQ(UART0_IRQn);
  else
    NVIC_DisableIRQ(UART0_IRQn);
}

void bl_board_lin_nvic_init(void)
{
  NVIC_InitTypeDef nvic;

  /* UART above DMA: frame parser must not be preempted by DMA teardown/reset. */
  nvic.NVIC_IRQChannel         = UART0_IRQn;
  nvic.NVIC_IRQChannelPriority = 0;
  nvic.NVIC_IRQChannelCmd      = ENABLE;
  NVIC_Init(&nvic);

  nvic.NVIC_IRQChannel         = DMAC_CH0_IRQn;
  nvic.NVIC_IRQChannelPriority = 1;
  nvic.NVIC_IRQChannelCmd      = ENABLE;
  NVIC_Init(&nvic);
}

void bl_board_init(void)
{
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOF, ENABLE);
  RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA, ENABLE);
}
