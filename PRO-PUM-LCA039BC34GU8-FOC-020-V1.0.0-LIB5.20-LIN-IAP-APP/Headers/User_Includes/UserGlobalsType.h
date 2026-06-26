/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : MC_GlobalsType.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : Global variables
*******************************************************************************/
#ifndef __MC_TYPE_H
#define __MC_TYPE_H

#include "lcm32f039_lib.h"
#include "UserIncludes.h"

/* Includes ------------------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
typedef enum UGT_E_SS_TASK_
{
	TASK1		= 1,
	TASK2		= 2, 	
	TASK3		= 3,
	TASK4 	= 4, 
	TASK5		= 5,
	TASK6		= 6, 	
	TASK7		=	7, 
	TASK8		=	8,
	TASK9		= 9, 
	TASK10	= 10, 
} UGT_E_SS_TASK;

typedef struct UGT_S_CURRABC_STRU_
{
	s16 s16Idc;
	s16 s16IdcLPF;
	u16 u16AsOffest;
	u16 u16BsOffest;
	u16 u16CsOffest;
	u16 u16IdcOffest;
	u16 u16IdcLPFOffest;
	u16 u16SampleChooseNum;
	u16 u16SampleErr;
	s32 s32IAsBsCsSum;
	s16 s16IAsAbs;
	s16 s16IBsAbs;
	s16 s16ICsAbs;
	s16 s16IAsAbsLPF;
	s16 s16IBsAbsLPF;
	s16 s16ICsAbsLPF;	
	s16 s16IAbsMaxHalf;
} UGT_S_CURRABC_STRU;

typedef struct UGT_S_ABC_STRU_
{
  s16 s16As;
  s16 s16Bs;
	s16 s16Cs;
} UGT_S_ABC_STRU;

typedef struct UGT_S_ALPHABETA_STRU_
{
  s32 s16Alpha;
  s32 s16Beta;
} UGT_S_ALPHABETA_STRU;

typedef struct UGT_S_DQ_STRU_
{
  s32 s16Dr;
  s32 s16Qr;
} UGT_S_DQ_STRU;

typedef struct UGT_S_CURRALBE_RESTART_STRU_
{
  s16 s16Alpha[2];
  s16 s16Beta[2];
} UGT_S_CURRALBE_RESTART_STRU;

typedef struct UGT_S_VOLTABC_STRU_
{
  s16 s16UdcMeas;
	s16 s16UdcSamplePUGain;
	s16 s16UxnSamplePUGain;
	s16 s16UdcFluctuateGain;
	s16 s16UdcFluctuateGainMax;
	s16 s16UdcFluctuateGainMin;	
	s16 s16MfuncV1;  		// Input: Modulation voltage phase A (pu)
	s16 s16MfuncV2;			// Input: Modulation voltage phase B (pu)	
	s16 s16MfuncV3;			// Input: Modulation voltage phase C (pu) 
} UGT_S_VOLTABC_STRU;

typedef struct UGT_S_ADSAMPLEALL_STRU_
{
  s16 s16IAsTem;
  s16 s16IBsTem;
	s16 s16ICsTem;
	s16 s16IdcTem;
	s16 s16IdcLPFTem;
	u16 u16IAsOffest;
	u16 u16IBsOffest;
	u16 u16ICsOffest;
	u16 u16IdcOffest;
	u16 u16IdcLPFOffest;	
	s16 s16UAnTem;
  s16 s16UBnTem;
	s16 s16UCnTem;
	u16 u16UdcTem;
	s16 s16VSPTem;
	s16 s16VSPLPF;
  s16 s16IGBTTemp;
	u16 u16MotorTemp;
	u16 u16PFCUac;
	u16 u16VSPOffest;
  u16 s16IGBTTempOffest;
	u16 u16MotorTempOffest;
	u16 u16PFCUacOffest;
	u16 u16FirstSample;
	u16 u16SecondSample;
} UGT_S_ADSAMPLEALL_STRU;



typedef struct UGT_S_SVGEN_STRU_	
{ 
	s32  s16Ualpha; 	// Input: reference alpha-axis phase voltage 
	s32  s16Ubeta;		// Input: reference beta-axis phase voltage 
	s32  s32Ta;				// Output: reference phase-a switching function		
	s32  s32Tb;				// Output: reference phase-b switching function 
	s32  s32Tc;				// Output: reference phase-c switching function
	s32  s32tmp1;			// Variable: temp variable
	s32  s32tmp2;			// Variable: temp variable
	s32  s32tmp3;			// Variable: temp variable
	u16  u16VecSector;		// Space vector sector
	u8	 u8PWM5Stage;
	u8   u8OverModulation;
	u16  u16VecSectorPre;		// Space vector sector	
} UGT_S_SVGEN_STRU;

typedef struct UGT_S_PWMDUTY_STRU_	
{ 
		u16 u16PeriodMax;   // Parameter: PWM Half-Period in CPU clock cycles (Q0)
		u16 u16HalfPerMax;	// Parameter: Half of PeriodMax (Q0)
		u16 u16Deadband;    // Parameter: PWM deadband in CPU clock cycles (Q0) 
		s32 s32MfuncC1;        // Input: EPWM1 A&B Duty cycle ratio (Q24)
		s32 s32MfuncC2;        // Input: EPWM2 A&B Duty cycle ratio (Q24)
		s32 s32MfuncC3;        // Input: EPWM3 A&B Duty cycle ratio (Q24)
		u16 u16CCR1;
		u16 u16CCR2;
		u16 u16CCR3;
	  u16 u16CCR1U;
		u16 u16CCR2U;
		u16 u16CCR3U;
		u16 u16CCR1UP;
		u16 u16CCR2UP;
		u16 u16CCR3UP;
		s16 u16CCR1D;
		s16 u16CCR2D;
		s16 u16CCR3D;
	  u16 u16CCRMin;
		u16 u16CCRADCConverter;
		u16 u16FirstSample;
		u16 u16SecondSample;
		u16 u16SampleTriggerDelay;
		u16 u16SampleTriggerDelay1;	
	  u8  u8Sector;
		u8  u8SectorPro;
} UGT_S_PWMDUTY_STRU;

typedef struct UGT_S_DEADTIMECOMP_STRU_	
{ 
	s32 s32DTMfunC1;
	s32 s32DTMfunC2;
	s32 s32DTMfunC3;
	s32 s32DTCompC1;
	s32 s32DTCompC2;
	s32 s32DTCompC3;
	u16 u16DTCompBand;          //(0.02); 0x001E //IQ15
	s16 s16DTCompOffset;        //编译时变量改变，上一拍值保存下
	s16 s16IqLPF;
	s16 s16IqLPFGain;
	s16 s16IqAbs;
	s16 s16DTComp;      				//0x216; 
	u16 u16DTCompEn; 
	s16 s16DTCompOnIqAmp;
	s16 s16DTCompOffIqAmp;
} UGT_S_DEADTIMECOMP_STRU;

typedef struct UGT_S_TRIG_STRU_
{
  s16 s16Cos;
  s16 s16Sin;
} UGT_S_TRIG_STRU;


typedef struct UGT_S_PICONTROLLER_STRU_
{  
	s32  s32Ref;   			// Input: reference set-point
	s32  s32Fbk;   			// Input: feedback
	s32  s32Out;   			// Output: controller output 
	s32  s32Kp;				  // Parameter: proportional loop gain
	s32  s32Ki;			    // Parameter: integral gain
	s32  s32Umax;			  // Parameter: upper saturation limit
	s32  s32Umin;			  // Parameter: lower saturation limit
	s32  s32Err;				  // Data: proportional term
	s32  s32ui;			  	// Data: integral term
	s32  s32v1;			  	// Data: pre-saturated controller output
	s32  s32i1;			  	// Data: integrator storage: ui(k-1)
	s32  s32w1;			  	// Data: saturation record: [u(k-1) - v(k-1)]
	u16  u16En;
	u16	 u16LoopIndex;
} UGT_S_PICONTROLLER_STRU;

typedef struct UGT_S_PICONTROLLERIQ12_STRU_
{  
	s16  s16Ref;   			// Input: reference set-point
	s16  s16Fbk;   			// Input: feedback
	s16  s16Out;   			// Output: controller output 
	s16  s16Kp;				  // _IQ8
	s16  s16Ki;			    // _IQ12
	s16  s16Umax;			  // Parameter: upper saturation limit
	s16  s16Umin;			  // Parameter: lower saturation limit
	s16  s16Err;				  // Data: proportional term
	s16  s16ui;			  	// Data: integral term
	s16  s16v1;			  	// Data: pre-saturated controller output
	s16  s16i1;			  	// Data: integrator storage: ui(k-1)
	s16  s16w1;			  	// Data: saturation record: [u(k-1) - v(k-1)]
	u16  u16En;
	u16	 u16LoopIndex;
} UGT_S_PICONTROLLERIQ12_STRU;

typedef struct UGT_S_COMMAND_STRU_
{  
	s32  	s32SpdCommand;
	s32  	s32IdCommand;
	s32  	s32IqCommand;
	s32 	s32SpdUse;
	s32 	s32IdUse;
	s32 	s32IqUse;
} UGT_S_COMMAND_STRU;
									
typedef enum UGT_E_SS_ENUM_
{
	UGT_E_SS_IDLE_A				= 0,
	UGT_E_SS_INIT_B				= 1,
	UGT_E_SS_STOP_C				= 2, 	
	UGT_E_SS_START_D			= 3,
	UGT_E_SS_PRECHARGE_E 	= 4, 
	UGT_E_SS_TRACK_F			= 5,
	UGT_E_SS_IDENTIFY_G		= 6, 	
	UGT_E_SS_ALIGNMENT_H	=	7, 
	UGT_E_SS_OPENLOOP_I		=	8,
	UGT_E_SS_CLOSEDLOOP_J	= 9, 
	UGT_E_SS_BRAKE_K			= 10, 
	UGT_E_SS_FAULT_L			= 11,
	UGT_E_SS_WAIT_M				= 12,
	UGT_E_SS_WRITE_FLASH	= 13
	
} UGT_E_SS_ENUM;

typedef enum UGT_E_IDENTIFY_ENUM_
{
	UGT_E_IDENTIFY_PREPARE				= 0,
	UGT_E_IDENTIFY_RS_IDENTIFY		= 1,
	UGT_E_IDENTIFY_IPD						= 2, 	
	UGT_E_IDENTIFY_END						= 3,	
} UGT_E_IDENTIFY_ENUM;



typedef enum UGT_E_RESTART_ENUM_
{
	UGT_E_RS_FIRST_A			= 0,
	UGT_E_RS_INTERVAL_B		= 1,
	UGT_E_RS_SECOND_C			= 2, 
	UGT_E_RS_INTERVAL_D		= 3,
	UGT_E_RS_END_E				= 4,
} UGT_E_RESTART_ENUM;


typedef enum UGT_E_CONTROL_MODE_ENUM_
{
	UGT_E_CM_VF						= 0,
	UGT_E_CM_IF						= 1,
	UGT_E_CM_TORQUE				= 2, 
	UGT_E_CM_SPEED				= 3,
	UGT_E_CM_POWER				= 4,
	UGT_E_CM_TEST					= 5,
} UGT_E_CONTROL_MODE_ENUM;

typedef enum UGT_E_DEBUG_MODE_ENUM_
{	
	UGT_E_DM_SOFTTOOL		= 0, 
	UGT_E_DM_VSP				= 1,
	UGT_E_DM_PWM				= 2,
	UGT_E_DM_SOFTKEIL		= 3,
} UGT_E_DEBUG_MODE_ENUM;

typedef enum UGT_E_RESTART_METHOD_ENUM_
{
	UGT_E_FLYING_RESTART_SOFTWARE				= 0,
	UGT_E_FLYING_RESTART_HARDWARE				= 1,
} UGT_E_RESTART_METHOD_ENUM;

typedef enum UGT_E_CHIP_ENUM_
{
	UGT_E_037_24PIN				= 0,
	UGT_E_037_32PIN				= 1,
} UGT_E_CHIP_ENUM;

typedef enum UGT_E_SSE_ENUM_
{
	UGT_E_SSE_OK 	= 0, 
	UGT_E_SSE_OC 	= 1,
	UGT_E_SSE_OL 	=	2,
	UGT_E_SSE_OV 	= 3,
	UGT_E_SSE_UV 	= 4,
	UGT_E_SSE_OS 	= 5,
	UGT_E_SSE_US	=	6,
	UGT_E_SSE_OTIPM 	= 7,
	UGT_E_SSE_OTMOTER = 8,
	UGT_E_SSE_SWITCH = 9,
	UGT_E_SSE_OW = 10				/*wind speed is lagre*/
} UGT_E_SSE_ENUM;


typedef enum UGT_E_UART_COMMAND_ENUM_
{
	UGT_E_UC_COMMAND1			= 0,
	UGT_E_UC_COMMAND2			= 1,
} UGT_E_UART_COMMAND_ENUM;

typedef enum UGT_E_BREAK_STATE_ENUM_
{
	UGT_E_BS_IDLE					= 0,
	UGT_E_BS_TRACK				= 1,
	UGT_E_BS_ALIGNMENT		= 2,
	UGT_E_BS_FINISH				= 3,	
} UGT_E_BREAK_STATE_ENUM;

typedef struct UGT_S_SSE_BITS_
{      
   u16 OverVoltage:		1;       	// 过压 
   u16 UnderVoltage:	1;        // 欠压 
	 u16 OverCurrent:		1;   			// 软件过流
	 u16 HardOverCurrent:	1;      // 硬件过流
	 u16 OverTempMotor:	1;        // 电机过温 
	 u16 OverTempIGBT:	1;				// IPM过温
	 u16 StartupFail:		1;				// 启动失败
	 u16 StartupFailContious: 1;	// 连续启动失败
	 u16 OverLoad:			1;       	// 软件过载，降额运行
	 u16 OverWindSpeed:	1;				// 超速
	 u16 LosePhase:			1;
	 u16 OverIAs:				1;
	 u16 OverIBs:				1;
	 u16 OverICs:				1;
	 u16 OverIAsIBsICs: 1;

}UGT_S_SSE_BITS;

typedef struct UGT_S_CR_BITS_
{      
   u16 MotorDirection:						1;   			// 电机转动正方向
   u16 LowOrHighVoltage:					1;       	// 欠压或过压
   u16 LowOrHighSpeed:						1;       	// 低速或高速 
   u16 SevenOrFivePWMSwitchingEn:	1;        // 七五段式切换使能
   u16 PWMFreqSwitchingEn:				1;      	// 频率切换
	 u16 IPDEn:											1;
	 u16 ControlMode:							4;
	 u16 ChipType:								2;
	 u16 FlyingRestartMethod:			1;
	 u16 CommandType:							2;
	 //UGT_E_CONTROL_MODE_ENUM 		ControlMode:							4;
	 //UGT_E_CHIP_ENUM				 		ChipType:									2;
	 //UGT_E_RESTART_METHOD_ENUM 	FlyingRestartMethod:			1;
	 //UGT_E_DEBUG_MODE_ENUM	 		CommandType:							2;
	 u16 TwoSingleShunt:          													1;
}UGT_S_CR_BITS;

typedef struct UGT_S_PWMMODE_BITS_
{      
   u8  PWMMode;
	 u8  PWMModePre;
	 u8  PWMModeFlag;
	 s32 SpeedSwitchLow;
	 s32 SpeedSwitchHigh;
}UGT_S_PWMMODE_BITS;

typedef struct UGT_S_RESRART_
{      
	u8  u8RestartDirect;
	u8  u8ADCResetFinish;
	u8 	u8TrackADCChannelNumberReset;
	u8 	u8TrackADCChannelChooseReset[16];
	u8 	u8TrackADCChannelNumber;
	u8 	u8TrackADCChannelChoose[16];
	UGT_E_RESTART_METHOD_ENUM	eRestartMethod;
	u8  u8ADCSampleMode;
}UGT_S_RESRART;

typedef union UGT_U_SSE_ALL_
{
	u16 						All;
	UGT_S_SSE_BITS 	Bits; 	
}UGT_U_SSE_ALL;

typedef union UGT_U_CR_ALL_
{
	u16 						All;
	UGT_S_CR_BITS 	Bits; 	
}UGT_U_CR_ALL;

typedef struct UGT_S_SSE_TIMECOUNT_
{      
   s32 OCCount;		
   s32 OLCount;
   s32 OVCount;  
   s32 UVCount;	
   s32 OTIPMCount;
	 s32 IPMFaultCount;	
   s32 OTMotorCount;
	 u8  StartupFailCount;
	 s32 StartupSwitchFailCount;
	 s32 StartupStartFailCount;
	 u32 ReStartTime;	
	 s32 OverWindSpeedCount;
	 s32 PrechargeCount;
	 s32 BreakCount;
	 s32 LosePhaseCount;
	 s32 OverIAsCount;
	 s32 OverIBsCount;
	 s32 OverICsCount;
	 s32 RestartingCount;
	 s32 RestartingShortNum;
	 s32 RestartingIntervalNum;
	 s32 RestartingInterval2Num;
	 s32 RestartGain;
	 s32 RestartGainPos;
	 s32 UVFlashWriteCount;
	 s32 BreakAlignmentCount;
	 u32 VoltMeasLockTime;
	 u32 WaitTime;
	 
}UGT_S_SSE_TIMECOUNT;

typedef struct UGT_S_SSE_SOFTCLOSE_
{      
	s16 	s16SystemSwitch;	
	u8 		u8VSP_LOCK;
	u8 		u8SoftCloseEn; 	
}UGT_S_SSE_SOFTCLOSE;
	
typedef enum UGT_E_AlIGNMENT_ENUM_
{
	UGT_E_ALIGNMENT_FIRST_A			= 0,
	UGT_E_ALIGNMENT_SECOND_B		= 1,
} UGT_E_AlIGNMENT_ENUM;

typedef enum UGT_E_IFSTARTUP_ENUM_
{
	UGT_E_IFSTARTUP_ACC_A				= 0,
	UGT_E_IFSTARTUP_CONTIUE_B		= 1,
	UGT_E_IFSTARTUP_SWITCH_C		= 2,
	UGT_E_IFSTARTUP_CLOSED_D		= 4
} UGT_E_IFSTARTUP_ENUM;

typedef enum UGT_E_VSPCHECK_ENUM_
{
	UGT_E_VSP_CLOSED_A			= 0,
	UGT_E_VSP_OPEN_B				= 1
} UGT_E_VSPCHECK_ENUM;

typedef enum UGT_E_DIRECTION_ENUM_
{
	UGT_E_FORWARD 	= 0, 
	UGT_E_BACKWARD 	= 1
} UGT_E_DIRECTION_ENUM;

typedef struct UGT_S_MOTORPARAMETERS_STRU_
{
	UGT_U_CR_ALL sControlWord;
	f32 f32Rs;
	f32 f32Ld;
	f32 f32Lq;
	f32 f32PsiPM;
	u8  PolePairs;
	f32 f32J;
	f32 f32RatedCurrent;
	f32 f32RatedSpeed;

	f32 f32Rsp;
	f32 f32GainRsp;	
	f32 f32GainVdc;
	f32 f32Rsdc;
	f32 f32GainRsdc;	
	f32 f32Udc;
	u16 u16DeadtimeNs;

	u16 u16fB;
	f32 f32AccRate;
	f32 f32StartCurPU;
	u16 u16PWMFre2;
	f32 f32BandWidth;	
	
	f32 f32SpdKp;
	f32 f32SpdKi;
	f32 f32PowerKp;
	f32 f32PowerKi;
	f32 f32SpeedPowerLimit;
	f32 f32FluxWeakenKp;
	f32 f32FluxWeakenKi;
	f32 f32FluxWeakenOutMax;
	f32 f32ObsGainD;
	f32 f32ObsGainQ;
	f32 f32IPDPulseTime;
	f32 f32IPDIntervalTime;
	f32 f32SoftRestartPulse;
	f32 f32SoftRestartInterval;	
	
	f32 f32HardOverCurrent;
	f32 f32SoftOverCurrent;
	f32 f32SoftOCJudgeTime;
	f32 f32OverVoltage;
	f32 f32OVJudgeTime;
	f32 f32UnderVoltage;
	f32 f32UVJudgeTime;
	s16 s16OverMotorTemp;
	u16 u16MotorOTJudgeTime;
	s16 s16IPMOverTemp;
	u16 u16IPMOTJudgeTime;
	f32 f32StartUpMinSpeed;
	f32 f32SUMSJudgeTime;
	f32 f32RestartWaitTime;
	u16 u16StartUpTimes;
	

	f32 f32WB;
	f32 f32UB;
	f32 f32IB;
	f32 f32RB;
	f32 f32LB;
	f32 f32TB;
	f32 f32PsiB;	
	f32 f32TsCurrentPI1;
	f32 f32TsCurrentPI2;
	f32 f32PowerB;
	
	f32 f32LdP;
  f32 f32LqP;
	f32 f32RsP;
	f32 f32PsiP;
	f32 f32TsP1;
	f32 f32TsP2;
	
	s32 s32LdPU;
  s32 s32LqPU;
	s32 s32RsPU;
	s32 s32PsiPU;
	s32 s32TsPU1;	
	s32 s32TsPU2;
	
	u16 u16PWMPerood1;
	u16 u16PWMPerood2;
	u16 u16Deadtime;
	u16 u16DeadtimeComp1;
	u16 u16DeadtimeComp2;	
	
	u16 u16PWMFre1;
	
	s32 s32KpDAxis;
	s32 s32KpQAxis;
	s32 s32KiDAxis1;
	s32 s32KiQAxis1;
	s32 s32KiDAxis2;
	s32 s32KiQAxis2;
	s32 s32StartCurPU;
		
	s16 s16KpDAxis;
	s16 s16KpQAxis;
	s16 s16KiDAxis1;
	s16 s16KiQAxis1;
	s16 s16KiDAxis2;
	s16 s16KiQAxis2;
	
	s32 s32GainQErr1;
  s32 s32GainDErr1;
	s32 s32PLLInputGain1;
	s32 s32TsDivLq1;
	s32 s32TsRDivLq1;
	s32 s32TsLdDivLq1;
	s32 s32TsPsiDivLq1;
	s32 s32TsDivLd1;
	s32 s32TsRDivLd1;
	s32 s32TsLqDivLd1;
	s32 s32CompTime1;	
	
	s32 s32GainQErr2;
  s32 s32GainDErr2;
	s32 s32PLLInputGain2;
	s32 s32TsDivLq2;
	s32 s32TsRDivLq2;
	s32 s32TsLdDivLq2;
	s32 s32TsPsiDivLq2;
	s32 s32TsDivLd2;
	s32 s32TsRDivLd2;
	s32 s32TsLqDivLd2;
	s32 s32CompTime2;	
	
	s32 s32RestartShortTime;
  s32 s32SpdPIOutMax;
	s32 s32SpdPIOutMin;

	
	s16 s16OverCurrent;
	s16 s16OverVoltage;
	s16 s16UnderVoltage;
	s16 s16UnderVoltageFlashWrite;
	s32 s32OCJudgeTimeTotal;
	s32 s32OVJudgeTimeTotal;
	s32 s32UVJudgeTimeTotal;
	s32 s32MotorOTJudgeTimeTotal;
	s32 s32IPMOTJudgeTimeTotal;
	s32 s32SUMSJudgeTimeTotal;
	s32 s32RestartWaitTimeTotal;
	s32 s32StartUpMinSpeed;
	
	u8 u8IPDPulseCountTotal;
	u8 u8IPDIntervalCountTotal;	
	u8 u8SoftRestartPulseCountTotal;
	u8 u8SoftRestartIntervalCountTotal;	
	
}UGT_S_MOTORPARAMETERS_STRU;

typedef struct UGT_S_MOTORPARAMETERSEST_STRU_
{
	f32 f32RsEst;
	s32 s32RsEst;
	s32 s32IdRef;
	s16 s16IdFbk1;
	s16 s16IdFbk2; 
	s16 s16UdCalc1;
  s16 s16UdCalc2;
  u16 u16TimeLength;
	u8  u8En;
	s32 s32RsEstGain;
	s32 s32RsSetPUInv;
} UGT_S_MOTORPARAMETERSEST_STRU;

typedef struct UGT_S_CURRENTALL_STRU_
{
  UGT_S_CURRABC_STRU 		sCurrentAbc;
	UGT_S_ABC_STRU			 	sCurrentAbcMeas;		
	UGT_S_ALPHABETA_STRU 	sCurrentAlphaBeta;
	UGT_S_DQ_STRU					sCurrentDqUse;
	UGT_S_DQ_STRU					sCurrentDqUseLPF;
	UGT_S_DQ_STRU					sCurrentDqSO;
	s32 									s32RestartMinLimit; 
	s16										s16CurMag;
	s32										s32CurMag;
} UGT_S_CURRENTALL_STRU;

typedef struct UGT_S_VOLTAGEALL_STRU_
{
  UGT_S_VOLTABC_STRU 			sVoltageAbc;
	UGT_S_ABC_STRU					sVoltageAbcMeas;
	UGT_S_ABC_STRU					sVoltageAbcCalc;
	UGT_S_ALPHABETA_STRU 		sVoltageAlphaBetaMeas;
	UGT_S_ALPHABETA_STRU 		sVoltageAlphaBetaCalc;
	UGT_S_ALPHABETA_STRU 		sVoltageAlphaBetaUse;
	UGT_S_ALPHABETA_STRU 		sVoltageAlphaBetaUseI;	
	UGT_S_ALPHABETA_STRU 		sVoltageAlphaBetaUseF;		
	UGT_S_DQ_STRU						sVoltageDqMeas;
	UGT_S_DQ_STRU						sVoltageDqCalc;
	UGT_S_DQ_STRU						sVoltageDqUse;
	UGT_S_DQ_STRU						sVoltageDqSO;	
	UGT_S_SVGEN_STRU    		sSvgen;
	UGT_S_SVGEN_STRU    		sSvgenI;	
	UGT_S_SVGEN_STRU    		sSvgenF;	
	UGT_S_DEADTIMECOMP_STRU sDeadTimeComp;
	UGT_S_PWMDUTY_STRU  		sPwmDuty;
	UGT_S_PWMDUTY_STRU  		sPwmDutyI;
	UGT_S_PWMDUTY_STRU  		sPwmDutyF;	
} UGT_S_VOLTAGEALL_STRU;

typedef struct UGT_S_POWER_STRU_
{
	s32 s32Power;
	s32 s32CurrentMag;
	s32 s32CurrentAngle;
	s32 s32VoltageMag;	
	s32 s32VoltageAngle;	
	s32 s32Torque;
	u8  u8En;
} UGT_S_POWER_STRU;

typedef struct UGT_S_SYSTEMSTATE_STRU_ 
{
  UGT_E_SS_ENUM 				sSystemState;
	UGT_E_SS_ENUM 				sSystemStatePre;
	UGT_U_SSE_ALL					uSystemError;
	UGT_E_RESTART_ENUM 		eRestart;
	UGT_E_IFSTARTUP_ENUM 	sIFStartUp;
	UGT_E_AlIGNMENT_ENUM 	eAlignment;
	UGT_E_VSPCHECK_ENUM  	sVSPCheck;
	UGT_S_SSE_TIMECOUNT  	sSysTime;
	UGT_S_SSE_SOFTCLOSE  	sSoftClose;
	UGT_S_PWMMODE_BITS	 	sPWMMode;
	UGT_S_RESRART				 	sRestart;
	UGT_U_CR_ALL					uControlReg;
	u8                    u8IdentifySwitch;
	UGT_E_IDENTIFY_ENUM   eIdentify;
	UGT_E_BREAK_STATE_ENUM eBreak;
	UGT_S_POWER_STRU			sPower;
	
} UGT_S_SYSTEMSTATE_STRU; 

typedef struct UGT_S_CURRENT_LIMIT_STRU_
{
	s32 s32SpdFbkWL;
	s32 s32SpdFbkWH;
	s32 s32CurLimitMin;
	s32 s32CurLimitSlope;
	s32 s32CurLimitGain;
	u8  u8CurLimitEn;
	u8  u8CurLimitOutEn;
} UGT_S_CURRENT_LIMIT_STRU;

typedef struct UGT_S_SYSTEMCONTROLLERs_STRU_
{
	UGT_S_PICONTROLLERIQ12_STRU 		sID12;
	UGT_S_PICONTROLLERIQ12_STRU 		sIQ12;
	UGT_S_PICONTROLLER_STRU 				sSPD;
	UGT_S_COMMAND_STRU 							sCommandAll;
	UGT_S_MOTORPARAMETERS_STRU 			sMotorPara;
	#if(UPDS_RS_IDENTIFY_SEL == UPDS_RS_IDENTIFY_ENABLE)
	UGT_S_MOTORPARAMETERSEST_STRU 	sMotorParaEst;	
	#endif
	s32 														s32StartUpSpdMax;
	s32 														s32Command;
	UGT_S_CURRENT_LIMIT_STRU				sCurLimit;
	u8  														u8ExtraStart;
}UGT_S_SYSTEMCONTROLLERs_STRU;

typedef struct UGT_S_POSITIONSPEED_STRU_
{
	UGT_S_TRIG_STRU sSinCosSO;
	UGT_S_TRIG_STRU sSinCosOL;
	UGT_S_TRIG_STRU sSinCosVM;
	UGT_S_TRIG_STRU sSinCosUse;
	UGT_S_TRIG_STRU sSinCosUseComp;
	UGT_S_TRIG_STRU sSinCosUseCompI;
	UGT_S_TRIG_STRU sSinCosUseCompF;	
	u16 						PosStateObserver;
	s32 						SpdStateObserver;
	u16 						PosOpenLoop;
	s32 						SpdOpenLoop;
	u16 						PosVoltMeas;
	s32 						SpdVoltMeas;
	u16 						u16PosUse;
	u16 						u16PosUseComp;
	s32 						SpdUse;
	s32 						SpdUseLargeLPF;
	u16 						PosRsstart[2];
	s32 						SpdRestart;	
	u16 						PosCount[2];
	u16 						PosCountIndex;	
}UGT_S_POSITIONSPEED_STRU;


typedef struct UGT_S_USARTSTATE_STRU_
{
	 u16 NoEvevt:				1;        // 2:0    Character length control        
   u16 SendFinish:		1;   			// 3      ADDR/IDLE Mode control
   u16 ReceiceFinish:	1;       	// 4      Loop Back enable
	 u16 WriteFlash:    1;
	 u16 WriteFlashing: 1;
	 u16 UpdateSetPara:	1;
	 u16 Reserved:			10;
}UGT_S_USARTSTATE_STRU;

typedef union UGT_S_USARTSTATE_ALL_
{
	u16 										All;
	UGT_S_USARTSTATE_STRU 	Bits; 	
}UGT_S_USARTSTATE_ALL;

typedef struct UGT_S_DATATRANSFORM_STRU_
{
	s16 s16SpdRpm;
	u16 u16DCBusVoltage;
	s16 s16Temperature;
	u16 u16PhaseCurrentMag;
	s16 s16PowerIn;
	s32 s32SpdGain;
	s32 s32DCBusGain;
	s32 s32TempGain;
	s32 s32PhaseCurGain;
	s32 s32PowerGain;
}UGT_S_DATATRANSFORM_STRU;

typedef struct UGT_S_USARTDATA_STRU_
{
	u16 u16ReceiveLength;
	u8 u8SendData1[UPDS_UART_SIZE];
	u8 u8SendData2[UPDS_UART_SIZE];
	u8 u8ReceiveData[UPDS_UART_REC_COMMAND1_LENGTH];
	u16 u16FlashReadData[UPDS_UART_REC_COMMAND1_HALFWOED_LENGTH];
	s16 s16Scope[4];
	u8  u8ScopeSelect[4];
	UGT_S_DATATRANSFORM_STRU	sFlashReadDataUpdata;
	u8 u8UartMode;
	UGT_E_UART_COMMAND_ENUM	eCommand;
	FLASH_Status sFlashWriteStatus;
	u8  u8UartRecIndex;
	u8  u8UartRecCountNum;
	s16 s16UartTargetValue;
	UGT_S_USARTSTATE_ALL sUsartEvent;
}UGT_S_USARTDATA_STRU;



typedef enum UGT_E_IPD_ENUM_
{
	UGT_E_PULSE_FIRST 					= 0,    //	
	UGT_E_PULSE_SECOND  				= 1,	 	//
	UGT_E_PULSE_THIRD       		= 2,    //
	UGT_E_PULSE_FOURTH        	= 3,    //
	UGT_E_PULSE_FIVTH       		= 4,    //
	UGT_E_PULSE_SIXTH						= 5, 		//
	UGT_E_PULSE_INTERVAL				= 6,		//
  UGT_E_PULSE_END							= 7,		//
	UGT_E_PULSE_ZERO						= 8,	
}UGT_E_IPD_ENUM;

typedef struct UGT_S_IPD_STRU_
{  
	UGT_E_IPD_ENUM  eState;   	// Input: Stationary alfa-axis stator voltage
	UGT_E_IPD_ENUM  eStatePre; 
	s16  s16Idc[6];   	// Variable: Stationary alfa-axis back EMF 
	s16  s16IdcMax;
	u8   u8IdcMaxNum;
	u16  u16Index;      // Output: Stationary alfa-axis sliding control 
	s32  s32InitPos;
	u8   u8PulseNum;
	u8   u8IntervalNum;
	u8   u8En;
	u8   u8IPDFinish;
	u8   u8MotorDirection;
} UGT_S_IPD_STRU;

typedef struct UGT_S_PLL_STRU_
{  
	s32  s32Ref;   			// Input: reference set-point
	s32  s32Fbk;   			// Input: feedback
	s32  s32Out;   			// Output: controller output 
	s32  s32Kp;				  // Parameter: proportional loop gain
	s32  s32Ki;			    // Parameter: integral gain
	s32  s32Umax;			  // Parameter: upper saturation limit
	s32  s32Umin;			  // Parameter: lower saturation limit
	s32  s32Err;				  // Data: proportional term
	s32  s32ui;			  	// Data: integral term
	s32  s32v1;			  	// Data: pre-saturated controller output
	s32  s32i1;			  	// Data: integrator storage: ui(k-1)
	s32  s32w1;			  	// Data: saturation record: [u(k-1) - v(k-1)]
	s32	 s32PLLOut;
	s32  s32PLLInputGain;
	u16  u16En;
} UGT_S_PLL_STRU;


typedef struct MDS_S_POS_OBSERVER_STRU_
{ 
	s32	 s32Ialphabeta[2];	
	s32	 s32Ualphabeta[2];	
	s32	 s32Idq[2];	
	s32	 s32IdqPre[2];		
	s32	 s32Udq[2];	
	s32	 s32UdqPre[2];		
	s32  s32ThetaEst;
	s32  s32ThetaEstComp;	
  s32  s32SpeedEst;
	s32  s32SpeedInst;
  s32  s32GainQErr;
  s32  s32GainDErr;
	s32  s32SpeedFirst;
	s32  s32SpeedFirstPre;
	s32  s32PLLInputGain;
	s32  s32TsDivLq;
	s32	 s32TsRDivLq;
	s32	 s32TsLdDivLq;
	s32  s32TsPsiDivLq;
	s32  s32TsDivLd;
	s32  s32TsRDivLd;
	s32  s32TsLqDivLd;
	s32  s32CompTime;	
	s32  s32RestartShortTime;
	s32  s32SpeedMin;
	s32	 s32LdPU;
  s32  s32LqPU;	
	UGT_S_PLL_STRU sPLL;
} MDS_S_POS_OBSERVER_STRU;

typedef struct MDS_S_POS_OBSERVER_STRU_SHORT_
{ 
	s16	 s16Ialphabeta[2];	
	s16	 s16Ualphabeta[2];	
	s16	 s16Idq[2];	
	s16	 s16IdqPre[2];		
	s16	 s16Udq[2];	
	s16	 s16UdqPre[2];	
	s32  s16ThetaEst;
	s32  s16ThetaEstComp;	
  s32  s16SpeedEst;
	s32  s16SpeedInst;
  s32  s16GainQErr;
  s32  s16GainDErr;
	s32  s16SpeedFirst;
	s32  s16SpeedFirstPre;
	s32  s16PLLInputGain;
	s32  s16TsDivLq;
	s32	 s16TsRDivLq;
	s32	 s16TsLdDivLq;
	s32  s16TsPsiDivLq;
	s32  s16TsDivLd;
	s32  s16TsRDivLd;
	s32  s16TsLqDivLd;
	s16  s16CompTime;	
	s16  s16SpeedMin;
	s32  s32RestartShortTime;
	s32	 s16LdPU;
  s32  s16LqPU;	
	UGT_S_PLL_STRU sPLL;
} MDS_S_POS_OBSERVER_A_STRU;

typedef struct MDS_S_FW_STRU_
{ 
	s32 s32Vmax;
	s32 s32VFbk;
	s32 s32IMaxSquare;
	s32 s32IqRefMax;
	UGT_S_PICONTROLLER_STRU PI_FW;
	u32 u32Count;
} MDS_S_FW_STRU;	

//观测器SHORT模式下参数定义
#define OB_THETAB						(UPDS_PI)
#define OB_SHORT_SHIFT			(14)
#define OB_SHORT_BASE				(s16)(16384)

//Math define
#define SIGN_FUN(x)	(s32)(x>0?1:-1)

#define U8_MAX     	((u8)255)
#define S8_MAX     	((s8)127)
#define S8_MIN     	((s8)-128)
#define U16_MAX    	((u16)65535u)
#define S16_MAX    	((s16)32767)
#define S16_MIN    	((s16)-32768)
#define U32_MAX    	((u32)4294967295uL)
#define S32_MAX    	((s32)2147483647)
#define S32_MIN   	((s32)-2147483648)
#define U64_MAX    	((u64)18446744073709551615)
#define S64_MAX    	((s64)9223372036854775807)
#define S64_MIN    	((s64)-9223372036854775808)

#define ONE_THIRD  	(u16)(0.3333*0xFFFF) //IQ16
#define TWO_THIRD  	(u16)(0.6666*0xFFFF)
#define INV_SQRT3  	(u16)(0.5773*0xFFFF)
#define ONE_SIXTH  	(u16)(0.1666*0xFFFF)

#define IQ15_DIV_SQRT_3				((s16)0x49E6)     // 1/sqrt(3) in q1.15 format=0.5773315
#define IQ14_SQRT_3_DIV_2			((s16)0x376D)			// sqrt(3)/2 = 0.8660254

#define SIN_MASK 		(0x0300)
#define U0_90     	(0x0200)
#define U90_180   	(0x0300)
#define U180_270  	(0x0000)
#define U270_360  	(0x0100)

#define UGT_SIN_COS_TABLE {\
0x0000,0x00C9,0x0192,0x025B,0x0324,0x03ED,0x04B6,0x057F,\
0x0648,0x0711,0x07D9,0x08A2,0x096A,0x0A33,0x0AFB,0x0BC4,\
0x0C8C,0x0D54,0x0E1C,0x0EE3,0x0FAB,0x1072,0x113A,0x1201,\
0x12C8,0x138F,0x1455,0x151C,0x15E2,0x16A8,0x176E,0x1833,\
0x18F9,0x19BE,0x1A82,0x1B47,0x1C0B,0x1CCF,0x1D93,0x1E57,\
0x1F1A,0x1FDD,0x209F,0x2161,0x2223,0x22E5,0x23A6,0x2467,\
0x2528,0x25E8,0x26A8,0x2767,0x2826,0x28E5,0x29A3,0x2A61,\
0x2B1F,0x2BDC,0x2C99,0x2D55,0x2E11,0x2ECC,0x2F87,0x3041,\
0x30FB,0x31B5,0x326E,0x3326,0x33DF,0x3496,0x354D,0x3604,\
0x36BA,0x376F,0x3824,0x38D9,0x398C,0x3A40,0x3AF2,0x3BA5,\
0x3C56,0x3D07,0x3DB8,0x3E68,0x3F17,0x3FC5,0x4073,0x4121,\
0x41CE,0x427A,0x4325,0x43D0,0x447A,0x4524,0x45CD,0x4675,\
0x471C,0x47C3,0x4869,0x490F,0x49B4,0x4A58,0x4AFB,0x4B9D,\
0x4C3F,0x4CE0,0x4D81,0x4E20,0x4EBF,0x4F5D,0x4FFB,0x5097,\
0x5133,0x51CE,0x5268,0x5302,0x539B,0x5432,0x54C9,0x5560,\
0x55F5,0x568A,0x571D,0x57B0,0x5842,0x58D3,0x5964,0x59F3,\
0x5A82,0x5B0F,0x5B9C,0x5C28,0x5CB3,0x5D3E,0x5DC7,0x5E4F,\
0x5ED7,0x5F5D,0x5FE3,0x6068,0x60EB,0x616E,0x61F0,0x6271,\
0x62F1,0x6370,0x63EE,0x646C,0x64E8,0x6563,0x65DD,0x6656,\
0x66CF,0x6746,0x67BC,0x6832,0x68A6,0x6919,0x698B,0x69FD,\
0x6A6D,0x6ADC,0x6B4A,0x6BB7,0x6C23,0x6C8E,0x6CF8,0x6D61,\
0x6DC9,0x6E30,0x6E96,0x6EFB,0x6F5E,0x6FC1,0x7022,0x7083,\
0x70E2,0x7140,0x719D,0x71F9,0x7254,0x72AE,0x7307,0x735E,\
0x73B5,0x740A,0x745F,0x74B2,0x7504,0x7555,0x75A5,0x75F3,\
0x7641,0x768D,0x76D8,0x7722,0x776B,0x77B3,0x77FA,0x783F,\
0x7884,0x78C7,0x7909,0x794A,0x7989,0x79C8,0x7A05,0x7A41,\
0x7A7C,0x7AB6,0x7AEE,0x7B26,0x7B5C,0x7B91,0x7BC5,0x7BF8,\
0x7C29,0x7C59,0x7C88,0x7CB6,0x7CE3,0x7D0E,0x7D39,0x7D62,\
0x7D89,0x7DB0,0x7DD5,0x7DFA,0x7E1D,0x7E3E,0x7E5F,0x7E7E,\
0x7E9C,0x7EB9,0x7ED5,0x7EEF,0x7F09,0x7F21,0x7F37,0x7F4D,\
0x7F61,0x7F74,0x7F86,0x7F97,0x7FA6,0x7FB4,0x7FC1,0x7FCD,\
0x7FD8,0x7FE1,0x7FE9,0x7FF0,0x7FF5,0x7FF9,0x7FFD,0x7FFE};


#define UGT_SQRT_TABLE {\
0 ,\
1448 ,\
2048 ,\
2508 ,\
2896 ,\
3238 ,\
3547 ,\
3831 ,\
4096 ,\
4344 ,\
4579 ,\
4803 ,\
5017 ,\
5221 ,\
5418 ,\
5609 ,\
5793 ,\
5971 ,\
6144 ,\
6312 ,\
6476 ,\
6636 ,\
6792 ,\
6945 ,\
7094 ,\
7241 ,\
7384 ,\
7525 ,\
7663 ,\
7799 ,\
7932 ,\
8063 ,\
8192 ,\
8319 ,\
8444 ,\
8567 ,\
8689 ,\
8809 ,\
8927 ,\
9044 ,\
9159 ,\
9273 ,\
9385 ,\
9496 ,\
9606 ,\
9715 ,\
9822 ,\
9928 ,\
10033 ,\
10137 ,\
10240 ,\
10342 ,\
10443 ,\
10543 ,\
10642 ,\
10740 ,\
10837 ,\
10933 ,\
11029 ,\
11123 ,\
11217 ,\
11310 ,\
11403 ,\
11494 ,\
11585 ,\
11675 ,\
11765 ,\
11854 ,\
11942 ,\
12029 ,\
12116 ,\
12202 ,\
12288 ,\
12373 ,\
12457 ,\
12541 ,\
12625 ,\
12708 ,\
12790 ,\
12871 ,\
12953 ,\
13033 ,\
13114 ,\
13193 ,\
13273 ,\
13351 ,\
13430 ,\
13507 ,\
13585 ,\
13662 ,\
13738 ,\
13815 ,\
13890 ,\
13965 ,\
14040 ,\
14115 ,\
14189 ,\
14263 ,\
14336 ,\
14409 ,\
14482 ,\
14554 ,\
14626 ,\
14697 ,\
14768 ,\
14839 ,\
14910 ,\
14980 ,\
15050 ,\
15119 ,\
15188 ,\
15257 ,\
15326 ,\
15394 ,\
15462 ,\
15530 ,\
15597 ,\
15664 ,\
15731 ,\
15798 ,\
15864 ,\
15930 ,\
15995 ,\
16061 ,\
16126 ,\
16191 ,\
16255 ,\
16320 ,\
16384 ,\
16448 ,\
16512 ,\
16575 ,\
16638 ,\
16701 ,\
16764 ,\
16826 ,\
16888 ,\
16950 ,\
17012 ,\
17073 ,\
17135 ,\
17196 ,\
17257 ,\
17317 ,\
17378 ,\
17438 ,\
17498 ,\
17558 ,\
17618 ,\
17677 ,\
17736 ,\
17795 ,\
17854 ,\
17913 ,\
17971 ,\
18029 ,\
18087 ,\
18145 ,\
18203 ,\
18261 ,\
18318 ,\
18375 ,\
18432 ,\
18489 ,\
18545 ,\
18602 ,\
18658 ,\
18714 ,\
18770 ,\
18826 ,\
18882 ,\
18937 ,\
18992 ,\
19048 ,\
19102 ,\
19157 ,\
19212 ,\
19266 ,\
19321 ,\
19375 ,\
19429 ,\
19483 ,\
19537 ,\
19590 ,\
19644 ,\
19697 ,\
19750 ,\
19803 ,\
19856 ,\
19909 ,\
19961 ,\
20014 ,\
20066 ,\
20118 ,\
20170 ,\
20222 ,\
20274 ,\
20326 ,\
20377 ,\
20429 ,\
20480 ,\
20531 ,\
20582 ,\
20633 ,\
20684 ,\
20734 ,\
20785 ,\
20835 ,\
20886 ,\
20936 ,\
20986 ,\
21036 ,\
21085 ,\
21135 ,\
21185 ,\
21234 ,\
21283 ,\
21333 ,\
21382 ,\
21431 ,\
21480 ,\
21528 ,\
21577 ,\
21626 ,\
21674 ,\
21722 ,\
21771 ,\
21819 ,\
21867 ,\
21915 ,\
21962 ,\
22010 ,\
22058 ,\
22105 ,\
22153 ,\
22200 ,\
22247 ,\
22294 ,\
22341 ,\
22388 ,\
22435 ,\
22481 ,\
22528 ,\
22574 ,\
22621 ,\
22667 ,\
22713 ,\
22760 ,\
22806 ,\
22851 ,\
22897 ,\
22943 ,\
22989 ,\
23034 ,\
23080 ,\
23125 ,\
23170 ,\
23216 ,\
23261 ,\
23306 ,\
23351 ,\
23396 ,\
23440 ,\
23485 ,\
23530 ,\
23574 ,\
23619 ,\
23663 ,\
23707 ,\
23752 ,\
23796 ,\
23840 ,\
23884 ,\
23927 ,\
23971 ,\
24015 ,\
24059 ,\
24102 ,\
24146 ,\
24189 ,\
24232 ,\
24275 ,\
24319 ,\
24362 ,\
24405 ,\
24448 ,\
24491 ,\
24533 ,\
24576 ,\
24619 ,\
24661 ,\
24704 ,\
24746 ,\
24788 ,\
24831 ,\
24873 ,\
24915 ,\
24957 ,\
24999 ,\
25041 ,\
25083 ,\
25125 ,\
25166 ,\
25208 ,\
25249 ,\
25291 ,\
25332 ,\
25374 ,\
25415 ,\
25456 ,\
25497 ,\
25538 ,\
25580 ,\
25620 ,\
25661 ,\
25702 ,\
25743 ,\
25784 ,\
25824 ,\
25865 ,\
25905 ,\
25946 ,\
25986 ,\
26027 ,\
26067 ,\
26107 ,\
26147 ,\
26187 ,\
26227 ,\
26267 ,\
26307 ,\
26347 ,\
26387 ,\
26426 ,\
26466 ,\
26506 ,\
26545 ,\
26585 ,\
26624 ,\
26663 ,\
26703 ,\
26742 ,\
26781 ,\
26820 ,\
26859 ,\
26898 ,\
26937 ,\
26976 ,\
27015 ,\
27054 ,\
27092 ,\
27131 ,\
27170 ,\
27208 ,\
27247 ,\
27285 ,\
27324 ,\
27362 ,\
27400 ,\
27439 ,\
27477 ,\
27515 ,\
27553 ,\
27591 ,\
27629 ,\
27667 ,\
27705 ,\
27743 ,\
27780 ,\
27818 ,\
27856 ,\
27893 ,\
27931 ,\
27969 ,\
28006 ,\
28043 ,\
28081 ,\
28118 ,\
28155 ,\
28193 ,\
28230 ,\
28267 ,\
28304 ,\
28341 ,\
28378 ,\
28415 ,\
28452 ,\
28489 ,\
28525 ,\
28562 ,\
28599 ,\
28635 ,\
28672 ,\
28709 ,\
28745 ,\
28782 ,\
28818 ,\
28854 ,\
28891 ,\
28927 ,\
28963 ,\
28999 ,\
29035 ,\
29072 ,\
29108 ,\
29144 ,\
29180 ,\
29215 ,\
29251 ,\
29287 ,\
29323 ,\
29359 ,\
29394 ,\
29430 ,\
29466 ,\
29501 ,\
29537 ,\
29572 ,\
29608 ,\
29643 ,\
29678 ,\
29714 ,\
29749 ,\
29784 ,\
29819 ,\
29854 ,\
29890 ,\
29925 ,\
29960 ,\
29995 ,\
30030 ,\
30064 ,\
30099 ,\
30134 ,\
30169 ,\
30204 ,\
30238 ,\
30273 ,\
30308 ,\
30342 ,\
30377 ,\
30411 ,\
30446 ,\
30480 ,\
30515 ,\
30549 ,\
30583 ,\
30617 ,\
30652 ,\
30686 ,\
30720 ,\
30754 ,\
30788 ,\
30822 ,\
30856 ,\
30890 ,\
30924 ,\
30958 ,\
30992 ,\
31026 ,\
31059 ,\
31093 ,\
31127 ,\
31161 ,\
31194 ,\
31228 ,\
31261 ,\
31295 ,\
31328 ,\
31362 ,\
31395 ,\
31429 ,\
31462 ,\
31495 ,\
31529 ,\
31562 ,\
31595 ,\
31628 ,\
31661 ,\
31694 ,\
31727 ,\
31761 ,\
31794 ,\
31826 ,\
31859 ,\
31892 ,\
31925 ,\
31958 ,\
31991 ,\
32024 ,\
32056 ,\
32089 ,\
32122 ,\
32154 ,\
32187 ,\
32219 ,\
32252 ,\
32284 ,\
32317 ,\
32349 ,\
32382 ,\
32414 ,\
32446 ,\
32479 ,\
32511 ,\
32543 ,\
32575 ,\
32608 ,\
32640 ,\
32672 ,\
32704 ,\
32736 ,\
32768 ,\
32800 ,\
32832 ,\
32864 ,\
32896 ,\
32928 ,\
32959 ,\
32991 ,\
33023 ,\
33055 ,\
33086 ,\
33118 ,\
33150 ,\
33181 ,\
33213 ,\
33245 ,\
33276 ,\
33308 ,\
33339 ,\
33370 ,\
33402 ,\
33433 ,\
33465 ,\
33496 ,\
33527 ,\
33558 ,\
33590 ,\
33621 ,\
33652 ,\
33683 ,\
33714 ,\
33745 ,\
33776 ,\
33808 ,\
33839 ,\
33869 ,\
33900 ,\
33931 ,\
33962 ,\
33993 ,\
34024 ,\
34055 ,\
34086 ,\
34116 ,\
34147 ,\
34178 ,\
34208 ,\
34239 ,\
34270 ,\
34300 ,\
34331 ,\
34361 ,\
34392 ,\
34422 ,\
34453 ,\
34483 ,\
34514 ,\
34544 ,\
34574 ,\
34605 ,\
34635 ,\
34665 ,\
34695 ,\
34726 ,\
34756 ,\
34786 ,\
34816 ,\
34846 ,\
34876 ,\
34906 ,\
34936 ,\
34966 ,\
34996 ,\
35026 ,\
35056 ,\
35086 ,\
35116 ,\
35146 ,\
35176 ,\
35205 ,\
35235 ,\
35265 ,\
35295 ,\
35324 ,\
35354 ,\
35384 ,\
35413 ,\
35443 ,\
35472 ,\
35502 ,\
35531 ,\
35561 ,\
35590 ,\
35620 ,\
35649 ,\
35679 ,\
35708 ,\
35737 ,\
35767 ,\
35796 ,\
35825 ,\
35855 ,\
35884 ,\
35913 ,\
35942 ,\
35971 ,\
36001 ,\
36030 ,\
36059 ,\
36088 ,\
36117 ,\
36146 ,\
36175 ,\
36204 ,\
36233 ,\
36262 ,\
36291 ,\
36320 ,\
36348 ,\
36377 ,\
36406 ,\
36435 ,\
36464 ,\
36492 ,\
36521 ,\
36550 ,\
36578 ,\
36607 ,\
36636 ,\
36664 ,\
36693 ,\
36722 ,\
36750 ,\
36779 ,\
36807 ,\
36836 ,\
36864 ,\
36892 ,\
36921 ,\
36949 ,\
36978 ,\
37006 ,\
37034 ,\
37063 ,\
37091 ,\
37119 ,\
37147 ,\
37176 ,\
37204 ,\
37232 ,\
37260 ,\
37288 ,\
37316 ,\
37344 ,\
37372 ,\
37401 ,\
37429 ,\
37457 ,\
37485 ,\
37513 ,\
37540 ,\
37568 ,\
37596 ,\
37624 ,\
37652 ,\
37680 ,\
37708 ,\
37735 ,\
};

#endif /* __MC_TYPE_H */


