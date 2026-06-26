/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : MDS_Observer.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : Adaptive position observer
*******************************************************************************/

#ifndef SOURCE_LX_MOTORLIBSOFT_H_
#define SOURCE_LX_MOTORLIBSOFT_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"
#include "math.h"

#if defined(SOURCE_LX_MOTORLIBSOFT_H)
  #define EXTERN
#else
  #define EXTERN extern
#endif
		



	
EXTERN void MDS_vOBRestarting(s16 s16alpha, s16 s16beta);
EXTERN u8 	MDS_vInitPosDeter(UGT_S_IPD_STRU *v, s16 s16Idc);
EXTERN void MDS_vCurLimit(s32 v);
EXTERN u8 	MDS_u8ResistanceIdentify(UGT_S_MOTORPARAMETERSEST_STRU *v, s16 id, s16 ud);
EXTERN void MDS_vVoltageMeasTrack(UGT_S_PLL_STRU *v, UGT_S_ABC_STRU *VoltMeas);
EXTERN void MDS_vPLL(UGT_S_PLL_STRU *v);
EXTERN void MDS_vFilter1Init();
EXTERN s32  MDS_vFilter1(s32 x);




#undef EXTERN	
#endif
