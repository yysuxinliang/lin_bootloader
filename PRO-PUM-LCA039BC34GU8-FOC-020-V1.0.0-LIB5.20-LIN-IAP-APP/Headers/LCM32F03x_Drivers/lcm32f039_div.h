/*****************************************************
**  @brief div moudle driver
**	@author zhang
**	@data 2020-10-13
**	@function  A/B = Q......Rem
*******************************************************/

#ifndef LCM32F039_DIV_H
#define LCM32F039_DIV_H
#include "lcm32f039.h"
#include <stdint.h>
#include <core_cm0.h>
typedef union
{
	struct
	{
		uint32_t LOW32;
		uint32_t HIGH32;
	} D;
	uint64_t Dividend64;
} D_Typedef;

typedef struct
{
	D_Typedef result64;	  //商
	uint32_t remainder64; //余数
} DIV_Result;

typedef struct
{
	uint32_t result32;	  //商
	uint32_t remainder32; //余数
} result_t;


#define LCM_SET_DIV  DIV0->DIV64_CTRL = 0x00000100;
#define LCM_DIV(A, B) 		{DIV0->DIV64_ALO = (s32)A;	DIV0->DIV64_B 	= (s32)B;}
#define LCM_DIV_RESULT 		(DIV0->DIV64_QUOTLO)

#define LCM_SET_DIV0  DIV0->DIV64_CTRL = 0x00000100; //被除数32位，执行周期32个周期
#define LCM_DIV0(A, B) 		{DIV0->DIV64_ALO = (s32)A;	DIV0->DIV64_B 	= (s32)B;while (DIV0->DIV64_CTRL_b.PROCCEED == RESET);DIV0->DIV64_CTRL_b.PROCCEED = SET;}
#define LCM_DIV0_RESULT 		(DIV0->DIV64_QUOTLO)

#define LCM_SET_DIV1  DIV1->DIV32_CTRL = 0x00000000; //被除数32位默认，执行周期8个周期
#define LCM_DIV1(A, B) 		{DIV1->DIV32_ALO = (s32)A;	DIV1->DIV32_B 	= (s32)B; while (DIV1->DIV32_CTRL_b.PROCCEED == RESET);DIV1->DIV32_CTRL_b.PROCCEED = SET; }
#define LCM_DIV1_RESULT 		(DIV1->DIV32_QUOTLO)

long long Fun_32_DIV_32(int dividend, int divisor, DIV_Result *result);
long long Fun_64_DIV_32(long long dividend, int divisor, DIV_Result *result);

int Fun_32_DIV_16(int dividend, int divisor, result_t *result);
int Fun_16_DIV_16(int dividend, int divisor, result_t *result);
#endif
