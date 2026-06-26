#ifndef SOURCE_USER_PERIPHERALINIT_H_
#define SOURCE_USER_PERIPHERALINIT_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"

#if defined(EXPORT_USER_PERIPHERALINIT_H_)
  #define EXTERN
#else
  #define EXTERN extern
#endif
	
/****	 Pattern type is center aligned  ****/
#define UP_PWM_PRSC ((u8)0)
			/* Resolution: 1Hz */                            
#define UP_PWM_PERIOD 	((u16) (UPDS_CKTIM_APB01 / (u32)(2 * UPDS_PWM_FREQ *(UP_PWM_PRSC+1)))) 	
#define UP_PWM_PERIOD2 	((u16) (UPDS_CKTIM_APB01 / (u32)(2 * UPDS_PWM_FREQ2 *(UP_PWM_PRSC+1)))) 	
////////////////////////////// Deadtime Value /////////////////////////////////
#define UP_DEADTIME  (u16)((unsigned long long)UPDS_CKTIM_APB01/2 \
				*(unsigned long long)UPDS_DEADTIME_NS/1000000000uL) 

#define UP_DA_PWM_PERIOD ((u16) (UPDS_CKTIM_APB01 / (u32)(2 * UPDS_DA_PWM_FREQ *(UP_PWM_PRSC+1)))) 				
				/*********************** CURRENT REGULATION PARAMETERS ************************/

/****	ADC IRQ-HANDLER frequency, related to PWM  ****/

#define UP_REP_RATE (1)  

				
#define PULSE 0x030
#define PULSE_NUM (UPDS_ADC_SAMPLE_NUM_SINGLE-3)				
	
EXTERN 	vu32  ADCConvertedRawData[ADC_SIZE];
EXTERN	TIM_TimeBaseInitTypeDef  	TIM_TimeBaseStructure;
EXTERN	TIM_OCInitTypeDef  				TIM_OCInitStructure;
EXTERN	TIM_BDTRInitTypeDef				TIM_BDTRInitStructure;	


EXTERN void UP_vDeviceInit(void);
EXTERN void UP_vGPIOConfiguration(void);
EXTERN void UP_vADCConfiguration(void);
EXTERN void UP_vOpa0_config(void);
EXTERN void UP_vOpa1_config(void);
EXTERN void UP_vOpa2_config(void);
EXTERN void	UP_vOPA012Config(void);
EXTERN void UP_vTimerConfiguration(void);
EXTERN void UP_vUART_Config(void);
EXTERN void UP_vDAC1_5_Config(void);
EXTERN void UP_vACMPconfiguration(void);
EXTERN void UP_vPeriphClockCmdInit(void);
EXTERN void UP_vBreakEnable(void);
EXTERN void UP_vBreakDisable(void);
EXTERN void UP_vADCChannelConfigure(uint8_t *ADIN_addr, u8 u8ADCNum);
EXTERN u16 UP_ADdelayCal(u16 delaynum);

// LIN
EXTERN void UP_vLinGpioInit(void);
EXTERN void UP_vLinUartInit(u32 u32BaudRate);
EXTERN void UP_vLinDmaRxInit(void);
EXTERN void UP_vLinDmaTxInit(void);
	

	
	
#undef EXTERN
#endif
