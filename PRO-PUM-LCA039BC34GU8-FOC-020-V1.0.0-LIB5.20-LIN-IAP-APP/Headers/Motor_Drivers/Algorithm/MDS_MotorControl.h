#ifndef SOURCE_MDS_MOTORCONTROL_H_
#define SOURCE_MDS_MOTORCONTROL_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"


#if defined(EXPORT_MDS_MOTORCONTROL_H)
  #define EXTERN
#else
  #define EXTERN extern
#endif
	
#define MC_TRACK_TIME_MS 					(1000u)
#define MC_TRACK_TIME 						(u32)(MC_TRACK_TIME_MS * UPDS_CURR_FREQ / 1000)	
#define MC_TRACK_TIME_MS_FROM_IF 	(200u)
#define MC_TRACK_TIME_FROM_IF 		(u32)(MC_TRACK_TIME_MS_FROM_IF * UPDS_CURR_FREQ / 1000)		
	
#define MC_PRECHARGE_PWM 					(u16)((1.0-UPDS_PRECHARGE)*UP_PWM_PERIOD)	
#define MC_PRECHARGE_TIME   			(u32)(UPDS_PRECHARGE_TIME_MS*UPDS_CURR_FREQ/1000)
	
	
EXTERN void MDS_vMotorControlState(void);	
EXTERN u8 MDS_vIdle(void);
EXTERN u8 MDS_vInit(void);
EXTERN u8 MDS_vStop(void);
EXTERN u8 MDS_vStart(void);
EXTERN u8 MDS_vPrecharge(void);
EXTERN u8 MDS_vTrack(void);
EXTERN u8 MDS_vIdentify(void);	
EXTERN u8 MDS_vAlignment(void);
EXTERN u8 MDS_vOpenloop(void);
EXTERN u8 MDS_vClosedloop(void);
EXTERN u8 MDS_vBreak(void);
EXTERN u8 MDS_vFault(void);	
EXTERN u8 MDS_vWait(u32 WaitTime);
EXTERN u8 MDS_vWriteFlash(void);
EXTERN void MDS_vVSPCheck(void);
EXTERN void MDS_vPWMSwitchNextPeriod(void);
EXTERN void MDS_vSpdJudgePWMSwitch(s32 s32Spd);
EXTERN void MDS_vPWMSwitchImmediate(void);
EXTERN void MDS_vMotorAppCommand(void);

#undef EXTERN
#endif
	