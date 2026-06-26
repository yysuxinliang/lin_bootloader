/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : UserParaSetDefine.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : Users set all control parameters in this h file
*******************************************************************************/
#ifndef __USERPARASETDEFINETEMP_H_INCLUDED__
#define __USERPARASETDEFINETEMP_H_INCLUDED__

#include "lcm32f039_lib.h"
#include "UserIncludes.h"

//系统时钟
#define UPDS_CKTIM						((u32)72000000uL)	// 系统主频
#define UPDS_CKTIM_APB01			(UPDS_CKTIM/2)	// 系统主频

//调试模式
#define UPDS_KEIL_DEBUG				(0)						//用Keil调试，参数从UserParaSetDefine读取
#define UPDS_SOFTTOOL_DEBUG		(1)						//用上位机调试，参数从上位机下载写到Flash
#define UPDS_DEBUG_MODE				(UPDS_KEIL_DEBUG)

//功率环反馈选择
#define UPDS_POWER_CONTROL_SOFTWARE 							(0)  //利用内部电流和电压给定   
#define UPDS_POWER_CONTROL_HARDWARE								(1)	 //idc*udc
#define UPDS_POWER_CONTROL_SEL	 									(UPDS_POWER_CONTROL_HARDWARE)

//Systick中断频率（次中断）
#define UPDS_SYS_TICK_HZ			(10000)			// 次中断频率，单位：Hz，fsystick		
#define UPDS_SYS_TASK_HZ  		(u16)(UPDS_SYS_TICK_HZ/UPDS_SPD_LOOP_COUNT)
#define UPDS_SAMPLE_AD_MAX		(4.0f)			// ADC采样量程		

//七五段式SVPWM切换速度滞环
#define UPDS_5STAGE_SPD_H           _IQ(0.5)							// 七段式SVPWM->五段式SVPWM,滞环高速切换点
#define UPDS_7STAGE_SPD_H           _IQ(0.3)							// 五段式SVPWM->七段式SVPWM,滞环低速切换点	

//PWM开关频率切换速度滞环
#define UPDS_PWM_SWITCH_SPEED_LOW 	_IQ(0.2)							// 频率速度,滞环低速切换点，fpwm2->fpwm1
#define UPDS_PWM_SWITCH_SPEED_HIGH 	_IQ(0.3)							// 频率速度,高速切换点，fpwm1->fpwm2	

//定子电阻辨识
#define UPDS_RS_IDENTIFY_DISABLE	(0)
#define UPDS_RS_IDENTIFY_ENABLE		(1)
#define UPDS_RS_IDENTIFY_SEL			(UPDS_RS_IDENTIFY_DISABLE)

//电流环PI参数限幅
#define UPSD_PI_ID_MAX 						(s16)(0.90*16384)		// d轴电压PI正限幅
#define UPSD_PI_ID_MIN 						(s16)(-0.90*16384)		// d轴电压PI负限幅
																														
#define UPSD_PI_IQ_MAX 						(s16)(0.90*16384)		// q轴电压PI正限幅
#define UPSD_PI_IQ_MIN 						(s16)(-0.90*16384)		// q轴电压PI正限幅

//端电压检测
#define UPDS_UABC_MEAS_DISABLE		(0)
#define UPDS_UABC_MEAS_ENABLE			(1)
#define UPDS_UABC_MEAS_SEL				(UPDS_UABC_MEAS_ENABLE)

//VSP开启和关闭电压点（标幺）
#define UPDS_VSP_START 		(0.25f)
#define UPDS_VSP_OFF  		(0.15f)

//VSP最小和最大电压（V）
#define UPDS_VSP_MIN_V 		(1.57f)
#define UPDS_VSP_MAX_V  	(3.54f)

//电流采样窗口宽度（ns）,三电阻时候用
#define UPDS_SAMPLE_WINDOW_TIME_US (3.0f)		//Unit:us

//单电阻是移相时间
#define UPDS_SINGLE_SHUNT_WINDOW_TIME_US (3.0f)		//Unit:us

//带速重启（有电压检测，暂未开放）
#define UPDS_STARTUP_SPD_LIMIT_MIN				(30.0f)     // 最低转速
#define UPDS_STARTUP_SPD_LIMIT_MID				(600.0f)    // 最高转速
#define UPDS_STARTUP_SPD_LIMIT_MAX				(1800.0f)   //Unit: rpm(mechanical)
#define UPDS_SRATRUP_SPD_LIMIT_NEG_MIN		(-20.0f)
#define UPDS_SRATRUP_SPD_LIMIT_NEG_MID		(-600.0f)

//电压调制度
//#define MAX_MODULATION_115_PER_CENT
//#define MAX_MODULATION_110_PER_CENT
//#define MAX_MODULATION_105_PER_CENT
//#define MAX_MODULATION_100_PER_CENT     
//#define MAX_MODULATION_99_PER_CENT   
//#define MAX_MODULATION_98_PER_CENT       
//#define MAX_MODULATION_97_PER_CENT        
//#define MAX_MODULATION_96_PER_CENT       
//#define MAX_MODULATION_95_PER_CENT     
//#define MAX_MODULATION_94_PER_CENT       
//#define MAX_MODULATION_93_PER_CENT     
#define MAX_MODULATION_92_PER_CENT      
//#define MAX_MODULATION_89_PER_CENT      
//#define MAX_MODULATION_85_PER_CENT      
//#define MAX_MODULATION_83_PER_CENT       
//#define MAX_MODULATION_81_PER_CENT      
//#define MAX_MODULATION_79_PER_CENT      
//#define MAX_MODULATION_77_PER_CENT      

//保护后重启时间
#define UPDS_RE_STARTUP_OVERCURR_TIME_S		(20.0f)
#define UPDS_RE_STARTUP_OVERVOLT_TIME_S		(10.0f)
#define UPDS_RE_STARTUP_UNDERVOLT_TIME_S	(10.0f)
#define UPDS_RE_STARTUP_LONG_TIME_S				(120.0f)
#define UPDS_IPM_FAULT_RECOVERY_TIME_S		(10.0f)
#define UPDS_LOSEPHASE_A									(1.0f)			// 电流不平衡保护(缺相)
#define UPDS_LOSEPHASE_TIME_MS						(5000.0f)			// 触发缺相保护所需时间(s) 

//定义基准值
#define UPDS_SQRT3   				(1.7320508f)
#define UPDS_ONE_DIV_SQRT3 	(0.57735027)
#define UPDS_PI							(3.1415926f)
#define UPDS_2PI						(6.2831853f)
#define UPDS_SQRT3_IQ24			_IQ(UPDS_SQRT3)
#define UPDS_2_IQ12					_IQ12(1.5)
#define UPDS_0POINT8_IQ12		_IQ12(0.8)
#define UPDS_S32_ABS(A) 		((A>0)?A:(-A)) 
#define UPDS_IQ15_1DIVSQRT3	  			(s16)(0x49E6)     // 1/sqrt(3) in q1.15 format=0.5773315
#define UPDS_IQ15_2DIV3							(s16)(0x5555)
#define UPDS_IQ15_1DIV3							(s16)(0x2AAB)
#define UPDS_IQ30_1					(1073741824L)


#define UPDS_PWM_TS 			((f32)1000000.0/UPDS_PWM_FREQ) 	// Unit: s
#define UPDS_PWM_TS_S			((f32)1.0/UPDS_PWM_FREQ)
#define UPDS_PWM_TS2 			((f32)1000000.0/UPDS_PWM_FREQ2) // Unit: s
#define UPDS_PWM_TS_S2		((f32)1.0/UPDS_PWM_FREQ2)

#define UPDS_PWM_MODE1		(1)   //七段式
#define UPDS_PWM_MODE2		(2)		//五段式

#define UPDS_UB					(UPDS_UDC_REAL / UPDS_SQRT3)			//Ub = Udc/sqrt(3) = 60/1.73 = 34.641
#if (UPDS_SAMPLING_METHOD == UPDS_TWOSHUNT_SAMPLING)	
	#define UPDS_IB					(UPDS_SAMPLE_AD_MAX / 2.0f / UPDS_SAMPLE_CURR_R_REAL / UPDS_SAMPLE_CURR_OP_REAL)
#elif (UPDS_SAMPLING_METHOD == UPDS_SINGLESHUNT_SAMPLING)
	#define UPDS_IB					(UPDS_SAMPLE_AD_MAX / 2.0f / UPDS_SAMPLE_DCBUS_R_REAL / UPDS_SAMPLE_DCBUS_OP_REAL)
#endif
#define UPDS_FB					(UPDS_RATED_SPEED*UPDS_PAIRS/60.0)
#define UPDS_WB					(UPDS_2PI * UPDS_FB)							//wb = 2*PI*fb = 1256.64
#define	UPDS_RB					(UPDS_UB / UPDS_IB)								//Rb = Zb = Ub/Ib = 3.4641
#define UPDS_LB					(UPDS_RB / UPDS_WB)			  				//Lb = Rb/wb = 0.002757
#define	UPDS_TB					(1.0f / UPDS_WB)						    	//Tsb = 1/(2*PI*fb) = 0.0007958
#define UPDS_PSIB				(UPDS_UB/UPDS_WB)


#define UPDS_SAMPLE_VXN_OP_GAIN						(0.09836f)
#define UPDS_UDC_SAMPLE_MAX 							(UPDS_SAMPLE_AD_MAX / UPDS_SAMPLE_VOLT_OP_GAIN)
#define UPDS_UXN_SAMPLE_MAX 							(UPDS_SAMPLE_AD_MAX / UPDS_SAMPLE_VXN_OP_GAIN)
#define UPDS_IQ8_UDC_SAMPLE_PERUNIT 			(s16)(UPDS_UDC_SAMPLE_MAX / UPDS_UB * 0x0100)//IQ8
#define UPDS_IQ12_UDC_SAMPLE_PERUNIT 			(s16)(UPDS_UDC_SAMPLE_MAX / UPDS_UB * 0x1000)//IQ12
#define UPDS_IQ12_UXN_SAMPLE_PERUNIT 			(s16)(UPDS_UXN_SAMPLE_MAX / UPDS_UB * 0x1000)//IQ12
#define UPDS_UALPHA_MEAS_GAIN_IQ12 				(s16)(UPDS_IQ12_UXN_SAMPLE_PERUNIT*2.0/3.0)    						//2/3*gain
#define UPDS_UBETA_MEAS_GAIN_IQ12 				(s16)(UPDS_IQ12_UXN_SAMPLE_PERUNIT*0.57735026918963)			//2/3*gain*sqrt(3)/2)
#define	UPDS_TP2													(UPDS_PWM_TS_S2 / UPDS_TB)

#define UPDS_CURR_FREQ 						(UPDS_PWM_FREQ)
#define UPDS_CURR_TS							(1.0f / UPDS_CURR_FREQ)
#define UPDS_CURR_FREQ2 					(UPDS_PWM_FREQ2)
#define UPDS_CURR_TS2							(1.0f / UPDS_CURR_FREQ2)
#define UPDS_SYS_TICK_FREQ				((u32)10000)//Hz
#define UPDS_SPD_FREQ 						(UPDS_SYS_TICK_FREQ / UPDS_SPD_LOOP_COUNT)
#define UPDS_SYS_TICK_TASK_HZ			(u32)(UPDS_SYS_TICK_HZ/UPDS_SPD_LOOP_COUNT)
#define UPDS_SYS_TICK_PERIOD			(u32)(UPDS_CKTIM/UPDS_SYS_TICK_HZ)

#define UPDS_SPD_LOOP_COUNT				(u8)(10)			//速度环间隔

//母线电流采样低通滤波（Hz）
#define UPDS_UDC_LPF_BAND_HZ 			(30000.0f)//Hz
//VSP采样滤波（Hz）
#define UPDS_VSP_LPF_BAND_HZ 			(100.0f)
//电流滤波（Hz）
#define UPDS_CURR_LPF_HZ 					(500.0f)//Unit:Hz

#define UPDS_OBSERVER_FREQ 				(UPDS_CURR_FREQ)
#define UPDS_OBSERVER_FREQ2 			(UPDS_CURR_FREQ2)
#define UPDS_SPD_LPF_GAIN2 				_IQ24(UPDS_SPD_LPF_BAND*UPDS_CURR_TS2 /( 1.0f + UPDS_SPD_LPF_BAND*UPDS_CURR_TS2))

#define UPDS_SYSTEM_START 				(s16)(UPDS_VSP_START*0x7FFF)
#define UPDS_SYSTEM_OFF  					(s16)(UPDS_VSP_OFF*0x7FFF)
#define UPDS_VSP_MIN 							(s16)(UPDS_VSP_MIN_V/UPDS_SAMPLE_AD_MAX*0x7FFF)
#define UPDS_VSP_MAX  						(s16)(UPDS_VSP_MAX_V/UPDS_SAMPLE_AD_MAX*0x7FFF)
#define UPDS_VSP_OFFSET  					(s16)(UPDS_VSP_MIN)
#define UPDS_VSP_GAIN							(s16)(0x7FFF/(UPDS_VSP_MAX-UPDS_VSP_MIN)*0x0FFF) //_IQ12

#define UPDS_MEAS_VOLTAGE_LPF_BAND 		(20.0*UPDS_2PI)//Hz
#define UPDS_MEAS_VOLTAGE_LPF_GAIN 		_IQ15(UPDS_MEAS_VOLTAGE_LPF_BAND*UPDS_2PI*UPDS_CURR_TS /( 1.0f + UPDS_IGBTOVERTEMPERATURE_LPF_HZ*UPDS_2PI*UPDS_CURR_TS)) 

#define UPDS_IQ_LPF_BAND_GAIN 	(s16)(UPDS_IQ_LPF_BAND*UPDS_CURR_TS /( 1.0f + UPDS_IQ_LPF_BAND*UPDS_CURR_TS)*0x7FFF)  //IQ15
#define UPDS_TIME_COMP					(s16)((UPDS_DEADTIME_NS+00)/1000.0/UPDS_PWM_TS*0x7FFF)
#define UPDS_TIME_COMP2					(s16)((UPDS_DEADTIME_NS+00)/1000.0/UPDS_PWM_TS2*0x7FFF)

#define UPDS_RAMP_STEP 							(0x0028)				
#define UPDS_ACC_RATE_1kRPM_S_MAX 	(u16)((f32)UPDS_SYS_TICK_TASK_HZ/(1000.0*UPDS_PAIRS/60.0/UPDS_FB/UPDS_ACC_RATE_1kRPM_S*32768/UPDS_RAMP_STEP))

//定位和开环启动
#define UPDS_IQ_ALIGNMENT_AMPL			(0.5f) 		//Unit: A,1.5
#define UPDS_IQ_ALIGNMENT_TIME			(1.5f) 		//Unit: s

#define UPDS_IQ_STARTUP_AMPL				(0.5f) 		//Unit: A,1.75
#define UPDS_IQ_STARTUP_TIME				(4.0f) 		//Unit: s
#define UPDS_SPD_STARTUP_FINA				(400.0f)	//Unit: rpm(mechanical),400
#define UPDS_SPD_FINA_TIME					(5.0f)		//Uint: s
	
#define UPDS_SPD_CLOSEDLOOP_INIT		(200.0f)	//Unit: rpm(mechanical)
#define UPDS_IQ_SWITCH_TIME_MS     	(50.0f)	
#define UPDS_IQ_SWITCH_MIN					(0.05f)		//Unit: A
#define UPDS_THETAERR_SWITCH_MIN		(10.0f)   //Unit: degree
#define UPDS_THETAERR_SWITCH_MAX		(110.0f)  //Unit: degree

#define UPDS_SOFTCLOSE_IQ_DEACC_MS_IQ 			_IQ(1000.0/UPDS_SOFTCLOSE_IQ_DEACC_MS/UPDS_CURR_FREQ)			//1/(UPDS_SOFTCLOSE_IQ_DEACC_MS_IQ*UPDS_CURR_FREQ/1000.0)
#define UPDS_SOFTCLOSE_IQ_LOW_LIMIT_A_IQ		_IQ(UPDS_SOFTCLOSE_IQ_LOW_LIMIT_A/UPDS_IB)  								//Unit:A

#define UPDS_UDC_UPDATA_MAX_IQ12				_IQ12(1.4)
#define UPDS_UDC_UPDATA_MIN_IQ12				_IQ12(0.4)
#define UPDS_UDC_GAIN_UXN_IQ12					_IQ12(UPDS_UDC_SAMPLE_MAX/UPDS_UB*UPDS_ONE_DIV_SQRT3)

#define UPDS_SHORTTIMEIQ 								_IQ(UPDS_WB * 0.000001 * UPDS_SHORTTIME_US/ OB_THETAB)

#define UPDS_INJECT_D_CURRENT_A					(UPDS_INJECT_D_CURRENT_A_PU*UPDS_RATED_CURRENT)
#define UPDS_INJECT_D_CURRENT_IQ				_IQ24(UPDS_INJECT_D_CURRENT_A/UPDS_IB)
#define UPDS_SHORTTIME_US_CNT						(s32)(UPDS_SHORTTIME_US*UPDS_PWM_FREQ*0.000001)
#define UPDS_INTERVAL_US_CNT						(s32)(UPDS_INTERVAL_US*UPDS_PWM_FREQ*0.000001)	
#define UPDS_INTERVAL_FINAL_MS_CNT			(s32)(UPDS_INTERVAL_FINAL_MS*UPDS_PWM_FREQ*0.001)	
#define UPDS_RESTART_DELTA_TIME					((UPDS_SHORTTIME_US_CNT+UPDS_INTERVAL_US_CNT)/UPDS_PWM_FREQ)
#define UPDS_RESTART_POS_GAIN						_IQ(UPDS_INTERVAL_US_CNT*1000.0/UPDS_PWM_FREQ/(UPDS_RESTART_DELTA_TIME*0.001+UPDS_INTERVAL_US_CNT*1000.0/UPDS_PWM_FREQ))

#define UPDS_IPD_PULSE_CNT							(u16)(UPDS_IPD_PULSE_US*UPDS_PWM_FREQ*0.000001)
#define UPDS_IPD_INTERVAL_CNT						(u16)(UPDS_IPD_INTERVAL_US*UPDS_PWM_FREQ*0.000001)	

#define UPDS_SOFTCLOSE_IQ_DEACC_MS 			(500.0f)	//the time is needed from IQ1->IQ(0)
#define UPDS_SOFTCLOSE_IQ_LOW_LIMIT_A		(0.02f)  	//Unit:A

#define UPDS_BREAK_TIME_MS							(100.0f) //unit: ms

#define UPDS_PRECHARGE 									(0.2f)
#define UPDS_PRECHARGE_TIME_MS					(13.0f)

//Usart通信
#define UPDS_USARTBANDRATE 														(256000)//baud rate
#define UPDS_UART_SIZE 																(11u)
#if(UPDS_DEBUG_MODE == (UPDS_SOFTTOOL_DEBUG))
	#define UPDS_UART_REC_COMMAND1_LENGTH 								(117u)//上一版100
#else
	#define UPDS_UART_REC_COMMAND1_LENGTH 								(3u)//不适用上位机发控制数据
#endif

#define UPDS_UART_REC_COMMAND1_HALFWOED_LENGTH       	((UPDS_UART_REC_COMMAND1_LENGTH>>1))//上一版要减1
#define UPDS_UART_REC_COMMAND2_LENGTH 								(8u)
#define UPDS_UART_DR_ADDRESS 													(UART0_BASE)//(0x40014000)
#define UPDS_SYSTICK_DISABLE 													{SysTick->CTRL &= 0xFFFFFFFE;}
#define UPDS_SYSTICK_ENABLE 													{SysTick->CTRL |= 0x00000001;}


//定义IO
#define ENABLE_VDDP 									GPIO_SetBits(GPIOC,GPIO_Pin_13);
#define DISABLE_VDDP 									GPIO_ResetBits(GPIOC,GPIO_Pin_13);

#if (UPDS_SAMPLING_METHOD == UPDS_TWOSHUNT_SAMPLING)
	#if(UPDS_UABC_MEAS_SEL == UPDS_UABC_MEAS_DISABLE)
		#define UPDS_MOS_TEMP_ADC 		(ADCConvertedRawData[0])
		#define UPDS_IB_ADC						(ADCConvertedRawData[2])
		#define UPDS_UDC_ADC					(ADCConvertedRawData[4])
		#define UPDS_EMPTY_ADC				(ADCConvertedRawData[6])

		#define UPDS_VSP_ADC					(ADCConvertedRawData[1])
		#define UPDS_IA_ADC						(ADCConverte-dRawData[3])
		#define UPDS_IDC_ADC					(ADCConvertedRawData[5])
		#define UPDS_IDC_LPF_ADC			(ADCConvertedRawData[7])
		
		#define UPDS_IDC_CHANNEL      (ADCIN_12_B)	
		#define UPDS_IDC_LPF_CHANNEL  (ADCIN_11_B)		
		#define UPDS_UDC_CHANNEL      (ADCIN_8_B)
//		#define UPDS_EMPTY_CHANNEL    (ADC_Channel_3)
		
//		#define UPDS_VSP_CHANNEL      (ADC_Channel_13)
		#define UPDS_IA_CHANNEL       (ADCIN_11_B)
		#define UPDS_IB_CHANNEL       (ADCIN_2_A)
		
		#define UPDS_UAG_CHANNEL      (ADCIN_4_A)
		#define UPDS_UBG_CHANNEL  		(ADCIN_10_B)
		#define UPDS_UCG_CHANNEL  		(ADCIN_5_A)			
		#define UPDS_ADC_CHANNEL_NORMAL	(UPDS_IDC_CHANNEL|UPDS_IDC_LPF_CHANNEL|UPDS_UDC_CHANNEL|UPDS_IA_CHANNEL|UPDS_IB_CHANNEL|UPDS_VSP_CHANNEL|UPDS_EMPTY_CHANNEL)
		#define UPDS_ADC_CHANNEL_RESET	(UPDS_IDC_CHANNEL|UPDS_IDC_LPF_CHANNEL|UPDS_UDC_CHANNEL|UPDS_IA_CHANNEL|UPDS_IB_CHANNEL|UPDS_VSP_CHANNEL|UPDS_EMPTY_CHANNEL)
	#elif(UPDS_UABC_MEAS_SEL == UPDS_UABC_MEAS_ENABLE)	

		#define UPDS_IB_ADC						(ADCConvertedRawData[0])						
									
		#define UPDS_VBN_MEAS_ADC			0//(ADCConvertedRawData[0])
		#define UPDS_VAN_MEAS_ADC			0//(ADCConvertedRawData[2])	
		#define UPDS_MOS_TEMP_ADC			0//(ADCConvertedRawData[4])
		


//		#define UPDS_VSP_ADC					(ADCConvertedRawData[1])
		#define UPDS_IA_ADC						(ADCConvertedRawData[1])
		#define UPDS_IDC_ADC					(ADCConvertedRawData[3])
		#define UPDS_IDC_LPF_ADC		  0//(ADCConvertedRawData[7])
		#define UPDS_VCN_MEAS_ADC			0//(ADCConvertedRawData[9])
		#define UPDS_UDC_ADC					(ADCConvertedRawData[5])	
		
		
		#define UPDS_IDC_CHANNEL      (ADCIN_12_B)	
		#define UPDS_IDC_LPF_CHANNEL  (ADCIN_11_B)		
		#define UPDS_UDC_CHANNEL      (ADCIN_8_B)
//		#define UPDS_EMPTY_CHANNEL    (ADC_Channel_3)
		
//		#define UPDS_VSP_CHANNEL      (ADC_Channel_13)
		#define UPDS_IA_CHANNEL       (ADCIN_11_B)
		#define UPDS_IB_CHANNEL       (ADCIN_2_A)
		
		#define UPDS_UAG_CHANNEL      (ADCIN_4_A)
		#define UPDS_UBG_CHANNEL  		(ADCIN_10_B)
		#define UPDS_UCG_CHANNEL  		(ADCIN_5_A)	
	#endif

#elif (UPDS_SAMPLING_METHOD == UPDS_SINGLESHUNT_SAMPLING)
		#define UPDS_VSP_ADC					4095//(ADCConvertedRawData[0])

		#define UPDS_NTCF_ADC					(ADCConvertedRawData[0])
		#define UPDS_UDCF_ADC					(ADCConvertedRawData[1])
		#define UPDS_VAN_MEAS_ADC			(ADCConvertedRawData[2])	
		#define UPDS_VBN_MEAS_ADC			(ADCConvertedRawData[4])		
		#define UPDS_VCN_MEAS_ADC			(ADCConvertedRawData[3])	
		#define UPDS_IDC_LPFF_ADC			(ADCConvertedRawData[5])		
		#define UPDS_IDCF_ADC					(ADCConvertedRawData[6])

		#define UPDS_NTC_ADC					(ADCConvertedRawData[0])
		#define UPDS_UDC_ADC					(ADCConvertedRawData[1])
		#define UPDS_IDC_LPF_ADC			(ADCConvertedRawData[2])
		#define UPDS_IDC1_ADC					(ADCConvertedRawData[3])
		#define UPDS_IDC2_ADC					(ADCConvertedRawData[4])

		#define UPDS_IDC_CHANNEL      (ADCIN_3_A)
		#define UPDS_IDC_LPF_CHANNEL  (ADCIN_2_A)
		#define UPDS_UAG_CHANNEL      (ADCIN_4_A)
		#define UPDS_UBG_CHANNEL  		(ADCIN_6_A)
		#define UPDS_UCG_CHANNEL  		(ADCIN_7_A)
		#define UPDS_UDC_CHANNEL      (ADCIN_1_A)
		#define UPDS_NTC_CHANNEL      (ADCIN_0_A)
#endif

#define UPDS_CUR_LIMLT_DISABLE			(0)
#define UPDS_CUR_LIMLT_ENABLE				(1)
#define UPDS_CUR_LIMLT_EN_SEL				(UPDS_CUR_LIMLT_ENABLE)
#define UPDS_CUR_LIMLT_MIN					_IQ(0.3)//低速限流电流，标幺值，相对IB
#define UPDS_CUR_LIMLT_SPD_WL				_IQ(0.05)//限流曲线低速度点
#define UPDS_CUR_LIMLT_SPD_WH				_IQ(0.3)//限流曲线高速度点

#define UPDS_UV_FLASHWRITE_10MS			(u16)(UPDS_PWM_FREQ/100)

#define UPDS_ERROR_EMERGENCY				(UPDS_SYS_TICK_FREQ)
#define UPDS_ERROR_NOT_EMERGENCY		(UPDS_SYS_TICK_FREQ) 

//死区补偿
#define UPDS_DEADTIME_COMP_DISABLE			(0)
#define UPDS_DEADTIME_COMP_ENABLE				(1)
#define UPDS_DEADTIME_COMP_SEL					(UPDS_DEADTIME_COMP_DISABLE)
#define UPDS_IQ_LPF_BAND 								(100.0*UPDS_2PI)
#define UPDS_IQ_ON_AMP									(s16)(0.15*0x7FFF)
#define UPDS_IQ_OFF_AMP									(s16)(0.025*0x7FFF)

#define UPDS_PLL_KP  						_IQ(10.0)		
#define UPDS_PLL_KI  						_IQ(0.5)	
#define	UPDS_PLL_UMAX 					_IQ(2.0)
#define	UPDS_PLL_UMIN 					_IQ(-2.0)	
#define UPDS_SPD_LPF_BAND 			(100.0*UPDS_2PI)

//OVER MODULATION
#define UPDS_OM_MAX							(s32)(32768)
#define UPDS_OM_MIN							(s32)(-32768)

//SSDU
#define UPDS_SSDU_PWMUPDATA_DISABLE			(0)
#define UPDS_SSDU_PWMUPDATA_ENABLE			(1)//算两遍FOC
#define UPDS_SSDU_PWMUPDATA_SEL					(UPDS_SSDU_PWMUPDATA_DISABLE)
#define UPDS_COMPTIME_I         (s32)(1.25*UPDS_WB*0x7FFF/OB_THETAB/UPDS_PWM_FREQ2)
#define UPDS_COMPTIME_F         (s32)(1.75*UPDS_WB*0x7FFF/OB_THETAB/UPDS_PWM_FREQ2)
#define UPDS_COMPTIME_X         (s32)(0.25*UPDS_WB*0x7FFF/OB_THETAB/UPDS_PWM_FREQ2)

//Trapezoidal discretization
#define UPDS_ATZ_DISABLE     (0)
#define UPDS_ATZ_ENABLE      (1) //增加计算量
#define UPDS_ATZ_SEL         (UPDS_ATZ_DISABLE)

#endif
