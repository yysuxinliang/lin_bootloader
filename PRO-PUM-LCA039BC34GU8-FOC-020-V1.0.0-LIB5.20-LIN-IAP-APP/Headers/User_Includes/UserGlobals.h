/******************** (C) COPYRIGHT 2023 LINGXIN Microelectronics***************
* File Name          : MC_Globals.h
* Author             : LCM Motor Lab  
* Date  						 : 2023-4-6
* Description        : Global variables define
*******************************************************************************/

#ifndef __MC_GLOBALS_H
#define __MC_GLOBALS_H


#include "lcm32f039_lib.h"
#include "UserGlobalsType.h"

#ifdef EXPORT_MDS_GLOBALS
#define EXTERN
#else
#define EXTERN extern
#endif


#ifdef EXPORT_MDS_GLOBALS

	EXTERN UGT_S_CURRENTALL_STRU 					UG_sCurrentAll;              /*Stator currents Ia,Ib,Ic*/ 
	EXTERN UGT_S_VOLTAGEALL_STRU 					UG_sVoltageAll;              /*Stator currents Ia,Ib,Ic*/ 
	EXTERN UGT_S_SYSTEMSTATE_STRU 				UG_sSysStateErr;
	EXTERN UGT_S_SYSTEMCONTROLLERs_STRU 	UG_sSystemControllers;
	EXTERN UGT_S_ADSAMPLEALL_STRU					UG_sADSampleAll;
	EXTERN UGT_S_POSITIONSPEED_STRU				UG_sPositionAll;
	EXTERN UGT_S_IPD_STRU                 UG_sIPDAll;
	EXTERN UGT_S_USARTDATA_STRU						UG_sUsartData;
	EXTERN MDS_S_POS_OBSERVER_A_STRU 			MDS_sPosObserverA;
	EXTERN MDS_S_FW_STRU 									MDS_sFW;
	EXTERN const s16 UGT_cSinCosTable[256] = UGT_SIN_COS_TABLE;
  EXTERN const s32 UGT_cSqrtTable[680]   = UGT_SQRT_TABLE;
#else

	EXTERN UGT_S_CURRENTALL_STRU 					UG_sCurrentAll;              /*Stator currents Ia,Ib,Ic*/ 
	EXTERN UGT_S_VOLTAGEALL_STRU 					UG_sVoltageAll;              /*Stator currents Ia,Ib,Ic*/ 
	EXTERN UGT_S_SYSTEMSTATE_STRU 				UG_sSysStateErr;
	EXTERN UGT_S_SYSTEMCONTROLLERs_STRU 	UG_sSystemControllers;
	EXTERN UGT_S_ADSAMPLEALL_STRU					UG_sADSampleAll;
	EXTERN UGT_S_POSITIONSPEED_STRU				UG_sPositionAll;
	EXTERN UGT_S_IPD_STRU                 UG_sIPDAll;
	EXTERN UGT_S_USARTDATA_STRU						UG_sUsartData;
	EXTERN MDS_S_POS_OBSERVER_A_STRU 			MDS_sPosObserverA;
	EXTERN MDS_S_FW_STRU 									MDS_sFW;
	EXTERN const s16 											UGT_cSinCosTable[256];
	EXTERN const s32 											UGT_cSqrtTable[680];
#endif


#undef EXTERN
#endif /* __MC_GLOBALS_H */


