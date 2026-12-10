/*
 * 提供全局均衡器的参数名称、范围、默认值和显示格式。
 * Provides parameter names, ranges, defaults and display formats for the global equalizer.
 */

#include "global_eq_parameters.h"

const uint8_t * const Global_EQ_Name[] = {
	(uint8_t*)"lowFreq",(uint8_t*)"lowDbgain",(uint8_t*)"peakingFreq",
	(uint8_t*)"peakingQ",(uint8_t*)"peakingDbgain",(uint8_t*)"hiFreq",
	(uint8_t*)"hiDbgain",(uint8_t*)"volume"
};

const uint8_t *const *const Global_EQ_AlgorParaName[GLOBAL_EQ_AMOUNT] = {
	Global_EQ_Name,
};

#define GLOBAL_EQ_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))
const uint8_t GLOBAL_EQ_AlgorParaNum[GLOBAL_EQ_AMOUNT] = {
	GLOBAL_EQ_PARA_NUM(Global_EQ_Name),
};

const uint16_t Global_EQ_Min_Value[] = {20+100,0+100,20+100,0+100,0+100,20+100,0+100,0+100};
const uint16_t Global_EQ_Max_Value[] = {1190+100,24+100,1190+100,99+100,24+100,1190+100,24+100,100+100};
const uint16_t Global_EQ_Def_Value[] = {100+100,12+100,1000+100,6+100,12+100,1040+100,12+100,50+100};

const uint8_t *GetParaNameGlobalEQ(uint8_t ParaNum)
{
	return Global_EQ_AlgorParaName[0][ParaNum];
}

uint8_t GetPareNumGlobalEQ(void)
{
	return GLOBAL_EQ_AlgorParaNum[0];
}

uint8_t paraNameGlobalEQ[32];

uint8_t *GetParaValDisplayGlobalEQ(uint8_t ParaNum, uint32_t val)
{
  val = val - 100;
	uint16_t Flag = ((((uint16_t)0)<<8) | ((uint16_t)ParaNum));
	switch(Flag)
	{
		case ((((uint16_t)(0))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(6-1))):
			ValtoStr18(val, paraNameGlobalEQ);
			break;

		case ((((uint16_t)(0))<<8) | ((uint16_t)(4-1))):
			ValtoStr11(val, paraNameGlobalEQ);
			break;

		case ((((uint16_t)(0))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(7-1))):
			ValtoStr12(val, paraNameGlobalEQ);
			break;

		case ((((uint16_t)(0))<<8) | ((uint16_t)(8-1))):
			ValToStr6(val, paraNameGlobalEQ);
			break;

		default:;break;
	}
	return paraNameGlobalEQ;
}

uint16_t GetParaMinValGlobalEQ(uint8_t ParaNum)
{
	return Global_EQ_Min_Value[ParaNum];
}

uint16_t GetParaMaxValGlobalEQ(uint8_t ParaNum)
{
	return Global_EQ_Max_Value[ParaNum];
}

uint16_t GetParaDefaultValGlobalEQ(uint8_t ParaNum)
{
	return Global_EQ_Def_Value[ParaNum];
}
