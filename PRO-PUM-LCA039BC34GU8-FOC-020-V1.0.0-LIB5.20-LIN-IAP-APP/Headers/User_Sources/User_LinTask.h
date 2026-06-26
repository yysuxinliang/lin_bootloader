#ifndef SOURCE_USER_LINTASK_H_
#define SOURCE_USER_LINTASK_H_

#include "lcm32f039_lib.h"
#include "UserIncludes.h"
#include "lin_slave.h"
#include "lin_bl_uds.h"
#include "lin_bootloader.h"
#include "lin_uds.h"
#include "ring_buffer.h"

#if defined(EXPORT_USER_LINTASK_H_)
  #define EXTERN
#else
  #define EXTERN extern
#endif

#define LIN_COMMUNICATION_FAILURE_CHECK_TIME_MS    4000
#define LIN_COMMUNICATION_FAILURE_CHECK_TIME_COUNT (LIN_COMMUNICATION_FAILURE_CHECK_TIME_MS / (1000 / UPDS_SYS_TASK_HZ))
  
typedef struct
{
    u16 u16Speed;
    union
    {
        u16 HalfWord;
        struct
        {
            u16 Status : 1;
            u16 Reversed1 : 15;
        } bit;
    } u16Data;
    u16 u16Reversed2[2];
} UL_S_LIN_PROTOCOL_STRU;

EXTERN UL_S_LIN_PROTOCOL_STRU  UL_sLinCommand;    // master->slave
EXTERN UL_S_LIN_PROTOCOL_STRU  UL_sLinStatus;     // slave->master
EXTERN LIN_S_SLAVE_HANDLE_STRU UL_sLinHandler;
EXTERN LIN_S_TL_PROCESSOR_STRU UL_sLinTLProcessor;

EXTERN void UL_vLinTaskInit(void);
EXTERN void UL_vLinPhyInit(void);
EXTERN void UL_vLinPhySleep(void);
EXTERN void UL_vLinPhyStandby(void);

EXTERN void UL_vLinTask(void);
EXTERN void UL_vLinTimeoutDetect(void);

#endif
