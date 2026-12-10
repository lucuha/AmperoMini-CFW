/*
 * 提供IR 箱体模型的参数名称、取值范围和显示格式。
 * Provides parameter names, ranges and display formats for IR cabinet models.
 */

#include "ir_cab_parameters.h"

const uint8_t * IR_CAB_ParaName[] = {
(uint8_t *)"Mic Type",	(uint8_t *)"Volume",	(uint8_t *)"Position X",	(uint8_t *)"Position Y",	(uint8_t *)"Position Z",	(uint8_t *)"Low Cut",	(uint8_t *)"Hi Cut",
};

const uint8_t **IR_CAB_AlgorParaName[IR_CAB_ALGOR_AMOUNT] = {
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,	IR_CAB_ParaName,
IR_CAB_ParaName,	IR_CAB_ParaName,
};

#define IR_CAB_GET_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))

const uint8_t IR_CAB_AlgorParaNum[IR_CAB_ALGOR_AMOUNT] = {
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),	IR_CAB_GET_PARA_NUM(IR_CAB_ParaName),
};

const uint8_t *GetParaNameIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if(algorType == IR_CAB_ALGOR_NUM)
		return IR_CAB_AlgorParaName[algor][ParaNum];
	else
		return NULL;
}

uint8_t GetPareNumIR_CAB(uint16_t algorType, uint16_t algor)
{
	if(algorType == IR_CAB_ALGOR_NUM)
		return IR_CAB_AlgorParaNum[algor];
	else
		return 0xff;
}

const uint8_t * MicTypeParaDisplayStr[] = {
(uint8_t *)"Off",(uint8_t *)"Dyn57",(uint8_t *)"Dyn58",(uint8_t *)"Dyn421",(uint8_t *)"Dyn16",(uint8_t *)"Dyn112",(uint8_t *)"Dyn609",(uint8_t *)"ConU67",(uint8_t *)"Con87A",(uint8_t *)"Con U87",(uint8_t *)"Rib 121"
};
uint8_t paraNameIR_CAB[32];

uint8_t *GetParaValDisplayIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val)
{
	algor = 0xffff;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(1-1))):
			StrCopy(paraNameIR_CAB, (uint8_t *)MicTypeParaDisplayStr[val]);
			break;
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(6-1))):
			ValtoStr20(val, paraNameIR_CAB);
			break;
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(7-1))):
			ValtoStr21(val, paraNameIR_CAB);
			break;
		default:
			ValToStr6(val, paraNameIR_CAB);
	}

	return paraNameIR_CAB;
}

uint32_t GetParaMainValIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	return 0;
}

uint32_t GetParaMaxValIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	uint32_t MaxVal=0;
	algor = 0xffff;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(1-1))):
			MaxVal = 10;
			break;
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(6-1))):
			MaxVal = 1981;
			break;
		case ((((uint32_t)(0xffff))<<16) | ((uint32_t)(7-1))):
			MaxVal = 1801;
			break;
		default:
			MaxVal = 100;
	}
	return MaxVal;
}

uint32_t IRCAB_NAME[IR_NAME_MAX_NUM>>2];

const uint8_t *GetAlgorNameIR_CAB(uint16_t algorType, uint16_t algor)
{
	if(algorType == IR_CAB_ALGOR_NUM)
	{
		if(algor < IR_WAV_MAX_NUM)
		{
			ReadIRName(algor, IRCAB_NAME);
			if(*(((uint8_t *)IRCAB_NAME)) == 0xff)
					return (const uint8_t *)"OFF";

			for(int i=0;i<sizeof(IRCAB_NAME);i++)
			{
				if(*(((uint8_t *)IRCAB_NAME)+i) == 0xff)
					(*(((uint8_t *)IRCAB_NAME)+i) = 0x0);
			}

			return (const uint8_t *)IRCAB_NAME;
		}
		else
			return (const uint8_t *)"OFF";
	}
	else
		return (const uint8_t *)"OFF";
}
