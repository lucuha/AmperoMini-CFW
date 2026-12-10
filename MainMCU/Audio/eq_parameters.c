/*
 * 提供均衡效果的参数名称、取值范围和显示格式。
 * Provides parameter names, ranges and display formats for equalizer effects.
 */

#include "eq_parameters.h"

const uint8_t * EQ_GuitarEQ1_ParaName[] = {
(uint8_t *)"125Hz",(uint8_t *)"400Hz",(uint8_t *)"800Hz",(uint8_t *)"1.6kHz",(uint8_t *)"4kHz",(uint8_t *)"Volume"
};
const uint8_t * EQ_GuitarEQ2_ParaName[] = {
(uint8_t *)"100Hz",(uint8_t *)"500Hz",(uint8_t *)"1kHz",(uint8_t *)"3kHz",(uint8_t *)"6kHz",(uint8_t *)"Volume"
};
const uint8_t * EQ_BassEQ1_ParaName[] = {
(uint8_t *)"33Hz",(uint8_t *)"150Hz",(uint8_t *)"600Hz",(uint8_t *)"2kHz",(uint8_t *)"8kHz",(uint8_t *)"Volume"
};
const uint8_t * EQ_BassEQ2_ParaName[] = {
(uint8_t *)"50Hz",(uint8_t *)"120Hz",(uint8_t *)"400Hz",(uint8_t *)"800Hz",(uint8_t *)"4.5kHz",(uint8_t *)"Volume"
};
const uint8_t * EQ_ParaEQ_ParaName[] = {
(uint8_t *)"Band 1",(uint8_t *)"Q 1",(uint8_t *)"Gain 1",(uint8_t *)"Band 2",(uint8_t *)"Q 2",(uint8_t *)"Gain 2",(uint8_t *)"Band 3",(uint8_t *)"Q 3",(uint8_t *)"Gain 3",(uint8_t *)"Band 4",(uint8_t *)"Q 4",(uint8_t *)"Gain 4",(uint8_t *)"Lo Shelf",(uint8_t *)"Hi Shelf",(uint8_t *)"Volume"
};
const uint8_t * EQ_GraphicEQ_ParaName[] = {
(uint8_t *)"31Hz",(uint8_t *)"63Hz",(uint8_t *)"125Hz",(uint8_t *)"250Hz",(uint8_t *)"500Hz",(uint8_t *)"1kHz",(uint8_t *)"2kHz",(uint8_t *)"4kHz",(uint8_t *)"8kHz",(uint8_t *)"16kHz",(uint8_t *)"Volume"
};
const uint8_t * EQ_V_EQ_ParaName[] = {
(uint8_t *)"80Hz",(uint8_t *)"240Hz",(uint8_t *)"750Hz",(uint8_t *)"2.2kHz",(uint8_t *)"6.6kHz"
};

const uint8_t **EQ_AlgorParaName[EQ_ALGOR_AMOUNT] = {
EQ_GuitarEQ1_ParaName,
EQ_GuitarEQ2_ParaName,
EQ_BassEQ1_ParaName,
EQ_BassEQ2_ParaName,
EQ_ParaEQ_ParaName,
EQ_GraphicEQ_ParaName,
EQ_V_EQ_ParaName,
};

#define EQ_GET_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))

const uint8_t EQ_AlgorParaNum[EQ_ALGOR_AMOUNT] = {
EQ_GET_PARA_NUM(EQ_GuitarEQ1_ParaName),
EQ_GET_PARA_NUM(EQ_GuitarEQ2_ParaName),
EQ_GET_PARA_NUM(EQ_BassEQ1_ParaName),
EQ_GET_PARA_NUM(EQ_BassEQ2_ParaName),
EQ_GET_PARA_NUM(EQ_ParaEQ_ParaName),
EQ_GET_PARA_NUM(EQ_GraphicEQ_ParaName),
EQ_GET_PARA_NUM(EQ_V_EQ_ParaName),
};

const uint8_t *GetParaNameEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if(algorType == EQ_ALGOR_NUM)
		return EQ_AlgorParaName[algor][ParaNum];
	else
		return NULL;
}

uint8_t GetPareNumEQ(uint16_t algorType, uint16_t algor)
{
	if(algorType == EQ_ALGOR_NUM)
		return EQ_AlgorParaNum[algor];
	else
		return 0xff;
}

uint8_t paraNameEQ[32];

uint8_t *GetParaValDisplayEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val)
{
	uint16_t Flag = ((((uint16_t)algor)<<8) | ((uint16_t)ParaNum));
	switch(Flag)
	{
		case ((((uint16_t)(0))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(5-1))):
			ValToStr3(val, paraNameEQ);
			break;
		case ((((uint16_t)(0))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(15-1))):
		case ((((uint16_t)(5))<<8) | ((uint16_t)(11-1))):
			ValToStr6(val, paraNameEQ);
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(1-1))):
			ValtoStr7(val, paraNameEQ);
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(4-1))):
			ValtoStr8(val, paraNameEQ);
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(7-1))):
			ValtoStr9(val, paraNameEQ);
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(10-1))):
			ValtoStr10(val, paraNameEQ);
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(8-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(11-1))):
			ValtoStr11(val, paraNameEQ);
			break;
		default:
			ValtoStr12(val, paraNameEQ);
	}

	return paraNameEQ;
}

uint32_t GetParaMainValEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	return 0;
}

uint32_t GetParaMaxValEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	uint32_t MaxVal=0;
	uint16_t Flag = ((((uint16_t)algor)<<8) | ((uint16_t)ParaNum));
	switch(Flag)
	{
		case ((((uint16_t)(0))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(0))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(1-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(3-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(4-1))):
		case ((((uint16_t)(6))<<8) | ((uint16_t)(5-1))):
			MaxVal = 100;
			break;
		case ((((uint16_t)(0))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(1))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(2))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(3))<<8) | ((uint16_t)(6-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(15-1))):
		case ((((uint16_t)(5))<<8) | ((uint16_t)(11-1))):
			MaxVal = 100;
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(1-1))):
			MaxVal = 35;
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(4-1))):
			MaxVal = 90;
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(7-1))):
			MaxVal = 90;
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(10-1))):
			MaxVal = 110;
			break;
		case ((((uint16_t)(4))<<8) | ((uint16_t)(2-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(5-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(8-1))):
		case ((((uint16_t)(4))<<8) | ((uint16_t)(11-1))):
			MaxVal = 99;
			break;
		default:
			MaxVal = 24;
	}
	return MaxVal;
}

const uint8_t *EQ_AlgorName[EQ_ALGOR_AMOUNT] = {
	(uint8_t *)"Guitar EQ 1",
	(uint8_t *)"Guitar EQ 2",
	(uint8_t *)"Bass EQ 1",
	(uint8_t *)"Bass EQ 2",
	(uint8_t *)"Para EQ",
	(uint8_t *)"Graphic EQ",
	(uint8_t *)"V-EQ",
};

const uint8_t *GetAlgorNameEQ(uint16_t algorType, uint16_t algor)
{
	if(algorType == EQ_ALGOR_NUM)
	{
		if(algor < EQ_ALGOR_AMOUNT)
			return EQ_AlgorName[algor];
		else
			return (uint8_t *)"NULL";
	}
	else
		return (uint8_t *)"NULL";
}
