/*
 * 提供混响效果的参数名称、取值范围和显示格式。
 * Provides parameter names, ranges and display formats for reverb effects.
 */

#include "reverb_parameters.h"

const uint8_t * REVB_Room_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_Hall_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_Church_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_Plate_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Decay", (uint8_t *)"High Damp", (uint8_t *)"Trail"
};
const uint8_t * REVB_Spring_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Decay", (uint8_t *)"Tone", (uint8_t *)"Trail"
};
const uint8_t * REVB_Izumi_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_Northstar_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_Oceandeep_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Decay", (uint8_t *)"Trail"
};
const uint8_t * REVB_SweetSpace_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Lo End", (uint8_t *)"Hi End", (uint8_t *)"Trail"
};
const uint8_t * REVB_Shimmer_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Lo End", (uint8_t *)"Hi End", (uint8_t *)"Trail"
};
const uint8_t * REVB_Cloud_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Pre Delay", (uint8_t *)"Decay", (uint8_t *)"Low Damp", (uint8_t *)"Hi Damp", (uint8_t *)"Mod", (uint8_t *)"Trail"
};

const uint8_t **REVB_AlgorParaName[REVB_ALGOR_AMOUNT] = {
	REVB_Room_ParaName,
	REVB_Hall_ParaName,
	REVB_Church_ParaName,
	REVB_Plate_ParaName,
	REVB_Spring_ParaName,
	REVB_Izumi_ParaName,
	REVB_Northstar_ParaName,
	REVB_Oceandeep_ParaName,
	REVB_SweetSpace_ParaName,
	REVB_Shimmer_ParaName,
	REVB_Cloud_ParaName,
};

#define REVB_GET_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))

const uint8_t REVB_AlgorParaNum[REVB_ALGOR_AMOUNT] = {
	REVB_GET_PARA_NUM(REVB_Room_ParaName),
	REVB_GET_PARA_NUM(REVB_Hall_ParaName),
	REVB_GET_PARA_NUM(REVB_Church_ParaName),
	REVB_GET_PARA_NUM(REVB_Plate_ParaName),
	REVB_GET_PARA_NUM(REVB_Spring_ParaName),
	REVB_GET_PARA_NUM(REVB_Izumi_ParaName),
	REVB_GET_PARA_NUM(REVB_Northstar_ParaName),
	REVB_GET_PARA_NUM(REVB_Oceandeep_ParaName),
	REVB_GET_PARA_NUM(REVB_SweetSpace_ParaName),
	REVB_GET_PARA_NUM(REVB_Shimmer_ParaName),
	REVB_GET_PARA_NUM(REVB_Cloud_ParaName),
};

const uint8_t *GetParaNameREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if(algorType == REVB_ALGOR_NUM)
		return REVB_AlgorParaName[algor][ParaNum];
	else
		return NULL;
}

uint8_t GetPareNumREVB(uint16_t algorType, uint16_t algor)
{
	if(algorType == REVB_ALGOR_NUM)
		return REVB_AlgorParaNum[algor];
	else
		return 0xff;
}

uint8_t paraNameREVB[32];

uint8_t *GetParaValDisplayREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val)
{
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(0))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(1))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(2))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(3))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(4))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(5))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(6))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(7))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(10))<<16) | ((uint32_t)(7-1))):
			if(val == 0)
				StrCopy(paraNameREVB, (uint8_t*)"Off");
			else if(val == 1)
				StrCopy(paraNameREVB, (uint8_t*)"On");
			else
				StrCopy(paraNameREVB, (uint8_t*)"NULL");
			break;
		case ((((uint32_t)(0))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(1))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(2))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(10))<<16) | ((uint32_t)(2-1))):
			ValtoStr15(val, paraNameREVB);
			break;
		case ((((uint32_t)(8))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(5-1))):
			ValToStr3(val, paraNameREVB);
			break;
		default:
			ValToStr6(val, paraNameREVB);
	}
	return paraNameREVB;
}

uint32_t GetParaMainValREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	return 0;
}

uint32_t GetParaMaxValREVB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	uint32_t MaxVal=0;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(0))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(1))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(2))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(3))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(4))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(5))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(6))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(7))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(10))<<16) | ((uint32_t)(7-1))):
			MaxVal = 1;
			break;
		case ((((uint32_t)(0))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(1))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(2))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(2-1))):
		case ((((uint32_t)(10))<<16) | ((uint32_t)(2-1))):
			MaxVal = 100;
			break;
		case ((((uint32_t)(8))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(8))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(9))<<16) | ((uint32_t)(4-1))):
			MaxVal = 100;
			break;
		default:
			MaxVal = 100;
	}
	return MaxVal;
}

const uint8_t *REVB_AlgorName[REVB_ALGOR_AMOUNT] = {
	(uint8_t *)"Room",
	(uint8_t *)"Hall",
	(uint8_t *)"Church",
	(uint8_t *)"Plate",
	(uint8_t *)"Spring",
	(uint8_t *)"Izumi",
	(uint8_t *)"Northstar",
	(uint8_t *)"Oceandeep",
	(uint8_t *)"Sweet Space",
	(uint8_t *)"Shimmer",
	(uint8_t *)"Cloud",
};

const uint8_t *GetAlgorNameREVB(uint16_t algorType, uint16_t algor)
{
	if(algorType == REVB_ALGOR_NUM)
	{
		if(algor < REVB_ALGOR_AMOUNT)
			return REVB_AlgorName[algor];
		else
			return (uint8_t *)"NULL";
	}
	else
		return (uint8_t *)"NULL";
}
