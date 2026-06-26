/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : MDS_PIDRegulators.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : PID
*******************************************************************************/
 
#ifndef SOURCE_MDS_PIDREGULATORS_H_
#define SOURCE_MDS_PIDREGULATORS_H_


#include "lcm32f039_lib.h"
#include "UserParaSetDefine.h"


#if defined(EXPORT_MDS_PIDREGULATOR_H)
  #define EXTERN
#else
  #define EXTERN extern
#endif

EXTERN void MDS_vCurPIRegulatorIQ12Init(UGT_S_PICONTROLLERIQ12_STRU *PI_Id, UGT_S_PICONTROLLERIQ12_STRU *PI_Iq);
EXTERN void MDS_vSpdPIRegulatorIQ24Init(UGT_S_PICONTROLLER_STRU *PI_Speed);



#undef EXTERN
#endif 

