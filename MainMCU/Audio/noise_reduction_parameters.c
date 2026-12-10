/*
 * 提供降噪效果的参数名称、取值范围和显示格式。
 * Provides parameter names, ranges and display formats for noise reduction effects.
 */

#include "noise_reduction_parameters.h"

const uint8_t * NR_SmartGate_Name[] = {
(uint8_t *)"Threshold"
};
const uint8_t * NR_FastGate_Name[] = {
(uint8_t *)"Threshold", (uint8_t *)"Mode"
};

const uint8_t **NR_AlgorParaName[NR_ALGOR_AMOUNT] = {
NR_SmartGate_Name,
NR_FastGate_Name,
};

#define NR_GET_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))

const uint8_t NR_AlgorParaNum[NR_ALGOR_AMOUNT] = {
NR_GET_PARA_NUM(NR_SmartGate_Name),
NR_GET_PARA_NUM(NR_FastGate_Name),
};

const uint8_t *GetParaNameNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if(algorType == NR_ALGOR_NUM)
		return NR_AlgorParaName[algor][ParaNum];
	else
		return NULL;
}

uint8_t GetPareNumNR(uint16_t algorType, uint16_t algor)
{
	if(algorType == NR_ALGOR_NUM)
		return NR_AlgorParaNum[algor];
	else
		return 0xff;
}

uint8_t paraNameNR[32];

uint8_t *GetParaValDisplayNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val)
{
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(NG_TYPE_Fast_Gate))<<16) | ((uint32_t)(2-1))):
			if(val == 0)
				StrCopy(paraNameNR, (uint8_t*)"I");
			else if(val == 1)
				StrCopy(paraNameNR, (uint8_t*)"II");
			else
				StrCopy(paraNameNR, (uint8_t*)"NULL");
			break;
		default:
			ValToStr6(val, paraNameNR);
	}

	return paraNameNR;
}

uint32_t GetParaMainValNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	return 0;
}

uint32_t GetParaMaxValNR(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	uint32_t MaxVal=0;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(NG_TYPE_Fast_Gate))<<16) | ((uint32_t)(2-1))):
			MaxVal = 1;
			break;
		default:
			MaxVal = 100;
	}
	return MaxVal;
}

const uint8_t *NR_AlgorName[NR_ALGOR_AMOUNT] = {
	(uint8_t *)"Smart Gate",
	(uint8_t *)"Fast Gate",
};

const uint8_t *GetAlgorNameNR(uint16_t algorType, uint16_t algor)
{
	if(algorType == NR_ALGOR_NUM)
	{
		if(algor < NR_ALGOR_AMOUNT)
			return NR_AlgorName[algor];
		else
			return (uint8_t *)"NULL";
	}
	else
		return (uint8_t *)"NULL";
}
