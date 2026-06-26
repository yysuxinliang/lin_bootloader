/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : MDS_Observer.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : Adaptive position observer
*******************************************************************************/

#ifndef SOURCE_LX_MOTORLIB_H_
#define SOURCE_LX_MOTORLIB_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"
#include "math.h"

#if defined(SOURCE_LX_MOTORLIB_H)
  #define EXTERN
#else
  #define EXTERN extern
#endif
		


	
EXTERN void MDS_vPIRegulator(UGT_S_PICONTROLLER_STRU *PI_Struct);
EXTERN void MDS_vPIRegulatorShort(UGT_S_PICONTROLLERIQ12_STRU *PI_Struct);
EXTERN void MDS_vVoltageFeedForwardComp(UGT_S_VOLTABC_STRU *Volt, UGT_S_DQ_STRU *w, u32 u32UdcsetDivUdc);
EXTERN void MDS_vVoltageCircleLimit(UGT_S_DQ_STRU *Udq, u32 u32MaxMouleSquare,u32 StartIndex);
EXTERN void MDS_vClarke(UGT_S_ABC_STRU *Curr_Input, UGT_S_ALPHABETA_STRU *Curr_Output);
EXTERN void MDS_vIClarke(UGT_S_ALPHABETA_STRU *Curr_Input, UGT_S_ABC_STRU *Curr_Output);
EXTERN void MDS_vPark(UGT_S_ALPHABETA_STRU *Curr_Input, UGT_S_TRIG_STRU Trig_SinCos , UGT_S_DQ_STRU *Curr_Output);
EXTERN void MDS_vIPark(UGT_S_DQ_STRU *Curr_Input, UGT_S_TRIG_STRU Trig_SinCos , UGT_S_ALPHABETA_STRU *Curr_Output);
EXTERN void MDS_vDeadTimeComp(UGT_S_DEADTIMECOMP_STRU *DT_Input, UGT_S_ABC_STRU *Curr_Input, s16 Iq);	
EXTERN void MDS_vSVPWM(UGT_S_SVGEN_STRU *Svgen_Input);
EXTERN void MDS_vPWMUpdate(UGT_S_PWMDUTY_STRU *PWM_Duty_Input, vu16 *CurrSampleMode);
EXTERN void MDS_vSingleShuntPWMUpdate(UGT_S_PWMDUTY_STRU *v,UGT_S_SVGEN_STRU *u);
EXTERN void MDS_vOneShuntCurrentReconstruction(u8 u8Sector, s16 s16First, s16 s16Second, UGT_S_ADSAMPLEALL_STRU *v);
EXTERN void MDS_vPosObserverA(MDS_S_POS_OBSERVER_A_STRU *v);
EXTERN void MDS_vVoltageCalc(s16 s16udc,UGT_S_PWMDUTY_STRU *dabc,UGT_S_ABC_STRU *vabc);
EXTERN void MDS_vTrigFunctions(UGT_S_TRIG_STRU *v, s16 hAngle);
EXTERN void MDS_vCurrentControllerCalc(UGT_S_MOTORPARAMETERS_STRU *v);
EXTERN void MDS_vPosObserverAInit(MDS_S_POS_OBSERVER_A_STRU *v);
EXTERN void MDS_vPowerClc(UGT_S_POWER_STRU *v,s16 s16ud, s16 s16id, s16 s16uq, s16 s16iq);
EXTERN void MDS_vFluxWeakening(MDS_S_FW_STRU *v, s32 Ud, s32 Uq);






#undef EXTERN	
#endif
