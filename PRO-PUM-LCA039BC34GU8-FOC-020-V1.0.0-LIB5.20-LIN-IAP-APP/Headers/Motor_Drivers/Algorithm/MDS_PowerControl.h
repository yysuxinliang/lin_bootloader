/* =================================================================================
File name:        RMP_CNTL.H  
===================================================================================*/
#ifndef SOURCE_MDS_POWERCONTROL_H_
#define SOURCE_MDS_POWERCONTROL_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"


#if defined(EXPORT_MDS_POWERCONTROL_H)
  #define EXTERN
#else
  #define EXTERN extern
#endif

	
 

typedef struct MDS_S_CP_STRU_
{ 
	s32 s32PowerMax;
	s32 s32PowerFbk;
	UGT_S_PICONTROLLER_STRU PI_CP;

} MDS_S_CP_STRU;	
	

EXTERN MDS_S_CP_STRU MDS_sCP;


EXTERN void MDS_vConstantPowerInit(MDS_S_CP_STRU *v);
EXTERN void MDS_vConstantPower(MDS_S_CP_STRU *v, s32 Id, s16 Udc);
EXTERN void MDS_vConstantPowerDQ(MDS_S_CP_STRU *v, s32 Ud, s32 Id, s32 Uq, s32 Iq);

#undef EXTERN	
#endif
