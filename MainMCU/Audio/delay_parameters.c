/*
 * 提供延迟效果的参数名称、取值范围和显示格式。
 * Provides parameter names, ranges and display formats for delay effects.
 */

#include "delay_parameters.h"

const uint8_t * DLY_Sweetie_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_Recaller_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_PureEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_AnalogEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_MagEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_TubeEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_Backmask_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_PingPong_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_MultiHead_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Tone", (uint8_t *)"Mode", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_Slapback_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Trail"
};
const uint8_t * DLY_VintageRack_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Mod", (uint8_t *)"Tone", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_SweepEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Sweep Depth", (uint8_t *)"Sweep Rate", (uint8_t *)"Swp Sync", (uint8_t *)"Time Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_TremEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Trem Depth", (uint8_t *)"Trem Rate", (uint8_t *)"Trem Sync", (uint8_t *)"Time Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_LofiEko_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Bit", (uint8_t *)"Krush", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_RingEko_ParaName[] = {
(uint8_t *)"Dly Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Ring Mix", (uint8_t *)"Freq", (uint8_t *)"Tone", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_Ekoverb_ParaName[] = {
(uint8_t *)"Dly Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Rvb Mix", (uint8_t *)"Hi Cut", (uint8_t *)"Decay", (uint8_t *)"Sync", (uint8_t *)"Trail"
};
const uint8_t * DLY_2290_Mod_ParaName[] = {
(uint8_t *)"Mix", (uint8_t *)"Feedback", (uint8_t *)"Time", (uint8_t *)"Mod Rate", (uint8_t *)"Mod Depth", (uint8_t *)"Phase Reverse",
(uint8_t *)"Low Cut", (uint8_t *)"High Cut", (uint8_t *)"Level", (uint8_t *)"Sync", (uint8_t *)"Trail"
};

const uint8_t **DLY_AlgorParaName[DLY_ALGOR_AMOUNT] = {
DLY_Sweetie_ParaName,
DLY_Recaller_ParaName,
DLY_PureEko_ParaName,
DLY_AnalogEko_ParaName,
DLY_MagEko_ParaName,
DLY_TubeEko_ParaName,
DLY_Backmask_ParaName,
DLY_PingPong_ParaName,
DLY_MultiHead_ParaName,
DLY_Slapback_ParaName,
DLY_VintageRack_ParaName,
DLY_SweepEko_ParaName,
DLY_TremEko_ParaName,
DLY_LofiEko_ParaName,
DLY_RingEko_ParaName,
DLY_Ekoverb_ParaName,
DLY_2290_Mod_ParaName,
};

#define DLY_GET_PARA_NUM(x)	(sizeof((x))/sizeof((x)[0]))

const uint8_t DLY_AlgorParaNum[DLY_ALGOR_AMOUNT] = {
DLY_GET_PARA_NUM(DLY_Sweetie_ParaName),
DLY_GET_PARA_NUM(DLY_Recaller_ParaName),
DLY_GET_PARA_NUM(DLY_PureEko_ParaName),
DLY_GET_PARA_NUM(DLY_AnalogEko_ParaName),
DLY_GET_PARA_NUM(DLY_MagEko_ParaName),
DLY_GET_PARA_NUM(DLY_TubeEko_ParaName),
DLY_GET_PARA_NUM(DLY_Backmask_ParaName),
DLY_GET_PARA_NUM(DLY_PingPong_ParaName),
DLY_GET_PARA_NUM(DLY_MultiHead_ParaName),
DLY_GET_PARA_NUM(DLY_Slapback_ParaName),
DLY_GET_PARA_NUM(DLY_VintageRack_ParaName),
DLY_GET_PARA_NUM(DLY_SweepEko_ParaName),
DLY_GET_PARA_NUM(DLY_TremEko_ParaName),
DLY_GET_PARA_NUM(DLY_LofiEko_ParaName),
DLY_GET_PARA_NUM(DLY_RingEko_ParaName),
DLY_GET_PARA_NUM(DLY_Ekoverb_ParaName),
DLY_GET_PARA_NUM(DLY_2290_Mod_ParaName),
};

const uint8_t *GetParaNameDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	if(algorType == DLY_ALGOR_NUM)
		return DLY_AlgorParaName[algor][ParaNum];
	else
		return NULL;
}

uint8_t GetPareNumDLY(uint16_t algorType, uint16_t algor)
{
	if(algorType == DLY_ALGOR_NUM)
		return DLY_AlgorParaNum[algor];
	else
		return 0xff;
}

const uint8_t * DlyStrNum[12]={
"1","2","3","4","5","6","7","8","9","10","11","12",
};
uint8_t paraNameDLY[32];

uint8_t *GetParaValDisplayDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val)
{
	uint16_t para;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Slapback))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(10-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(11-1))):
			if(val == 0)
				StrCopy(paraNameDLY, (uint8_t*)"Off");
			else if(val == 1)
				StrCopy(paraNameDLY, (uint8_t*)"On");
			else
				StrCopy(paraNameDLY, (uint8_t*)"NULL");
			break;
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 4-1, &para);
			if(para == 0)
				ValtoStr13(val, paraNameDLY);
			else
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			break;

		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 4-1, &para);
			if(para == 0)
				ValtoStr24(val, paraNameDLY);
			else
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			break;

		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 6-1, &para);
			if(para == 0)
				ValtoStr13(val, paraNameDLY);
			else
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			break;			
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 7-1, &para);
			if(para == 0)
				ValtoStr13(val, paraNameDLY);
			else
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 10-1, &para);
			if(para == 0)
				ValtoStr13(val, paraNameDLY);
			else
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			break;
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(5-1))):
			GetPara(algorType, algor, 6-1, &para);
			if(para == 1)
				StrCopy(paraNameDLY, (uint8_t*)Subdivision[((val>10)?10:val)]);
			else
				ValToStr6(val, paraNameDLY);
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(4-1))):
			ValtoStr23(val, paraNameDLY);
			break;
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(5-1))):
			if(val >=0 && val <=11)
				StrCopy(paraNameDLY, (uint8_t*)DlyStrNum[val]);
			else
				StrCopy(paraNameDLY, (uint8_t*)"NULL");
			break;
		case ((((uint32_t)(DLY_TYPE_Slapback))<<16) | ((uint32_t)(3-1))):
			ValtoStr14(val, paraNameDLY);
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(6-1))):
			StrCopy(paraNameDLY, get_argument_name(17, val));
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(7-1))):
			StrCopy(paraNameDLY, get_argument_name(18, val));
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(8-1))):
			StrCopy(paraNameDLY, get_argument_name(19, val));
			break;
		default:
			ValToStr6(val, paraNameDLY);
	}
	return paraNameDLY;
}

uint32_t GetParaMainValDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	return 0;
}

uint32_t GetParaMaxValDLY(uint16_t algorType, uint16_t algor, uint8_t ParaNum)
{
	uint16_t para;
	uint32_t MaxVal=0;
	uint32_t Flag = ((((uint32_t)algor)<<16) | ((uint32_t)ParaNum));
	switch(Flag)
	{
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Slapback))<<16) | ((uint32_t)(4-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(8-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(10-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(11-1))):
			MaxVal = 1;
			break;
		case ((((uint32_t)(DLY_TYPE_Sweetie))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Recaller))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Pure_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Analog_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Mag_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Tube_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ping_Pong))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 4-1, &para);
			if(para == 0)
				MaxVal = 3980;
			else
				MaxVal = 10;
			break;
		case ((((uint32_t)(DLY_TYPE_Backmask))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 4-1, &para);
			if(para == 0)
				MaxVal = 1980;
			else
				MaxVal = 10;
			break;			
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Vintage_Rack))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Lofi_Eko))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 6-1, &para);
			if(para == 0)
				MaxVal = 3980;
			else
				MaxVal = 10;
			break;	
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ring_Eko))<<16) | ((uint32_t)(3-1))):
		case ((((uint32_t)(DLY_TYPE_Ekoverb))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 7-1, &para);
			if(para == 0)
				MaxVal = 3980;
			else
				MaxVal = 10;
			break;		
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(3-1))):
			GetPara(algorType, algor, 10-1, &para);
			if(para == 0)
				MaxVal = 3980;
			else
				MaxVal = 10;
			break;
		case ((((uint32_t)(DLY_TYPE_Sweep_Eko))<<16) | ((uint32_t)(5-1))):
		case ((((uint32_t)(DLY_TYPE_Trem_Eko))<<16) | ((uint32_t)(5-1))):
			GetPara(algorType, algor, 6-1, &para);
			if(para == 0)
				MaxVal = 100;
			else
				MaxVal = 10;
			break;
		case ((((uint32_t)(DLY_TYPE_Multi_Head))<<16) | ((uint32_t)(5-1))):
			MaxVal = 11;
			break;
		case ((((uint32_t)(DLY_TYPE_Slapback))<<16) | ((uint32_t)(3-1))):
			MaxVal = 280;
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(4-1))):
			MaxVal = 990;
			break;
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(6-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(7-1))):
		case ((((uint32_t)(DLY_TYPE_2290_Mod))<<16) | ((uint32_t)(8-1))):
			MaxVal = 3;
			break;
		default:
			MaxVal = 100;
	}
	return MaxVal;
}

const uint8_t *DLY_AlgorName[DLY_ALGOR_AMOUNT] = {
	(uint8_t *)"Sweetie",
	(uint8_t *)"Recaller",
	(uint8_t *)"Pure Eko",
	(uint8_t *)"Analog Eko",
	(uint8_t *)"Mag Eko",
	(uint8_t *)"Tube Eko",
	(uint8_t *)"Backmask",
	(uint8_t *)"Ping Pong",
	(uint8_t *)"Multi Head",
	(uint8_t *)"Slapback",
	(uint8_t *)"Vintage Rack",
	(uint8_t *)"Sweep Eko",
	(uint8_t *)"Trem Eko",
	(uint8_t *)"Lofi Eko",
	(uint8_t *)"Ring Eko",
	(uint8_t *)"Ekoverb",
	(uint8_t *)"2290 Mod",
};

const uint8_t *GetAlgorNameDLY(uint16_t algorType, uint16_t algor)
{
	if(algorType == DLY_ALGOR_NUM)
	{
		if(algor < DLY_ALGOR_AMOUNT)
			return DLY_AlgorName[algor];
		else
			return (uint8_t *)"NULL";
	}
	else
		return (uint8_t *)"NULL";
}
