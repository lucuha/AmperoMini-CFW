/*
 * 将踏板位置按设定曲线和范围映射到音量或指定的效果参数。
 * Maps pedal position to volume or an assigned effect parameter using its configured curve and range.
 */

#include "exp_target_control.h"
#include "math.h"
#include "AudioToMidi.h"
#ifdef AMPERO_FLEX_PRIMARY
#include "flexible_preset.h"
#endif
uint8_t CurveExp[256];
uint8_t CurveLog[256];

static uint16_t CurveProcess(uint16_t AD_Val,
									uint16_t Min,
									uint16_t Max,
									uint16_t Curve)
{
	uint16_t ParaVol;

	if(Curve == EXP_CURVE_LINE)
	{
		ParaVol = (((Max-Min)*AD_Val)/255) + Min;
	}
	else if(Curve == EXP_CURVE_EXP)
	{
		ParaVol = (((Max-Min)*CurveExp[AD_Val])/255) + Min;
	}
	else if(Curve == EXP_CURVE_LOG)
	{
		ParaVol = (((Max-Min)*CurveLog[AD_Val])/255) + Min;
	}
	else
	{
		ParaVol = (((Max-Min)*AD_Val)/255) + Min;
	}

	return ParaVol;
}

uint16_t ParaVol;

void EXPProcess(uint16_t AD_Val, uint16_t EXP_Num)
{
	uint16_t CalibrationMin;
	uint16_t CalibrationMax;
	uint16_t CalibrationTrigger;
	uint16_t EXPTarget;

	uint16_t Paratype[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Effect[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t ParaNum[EXP_CONTROL_ALGOR_PARA_NUM];

	uint16_t Min[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Max[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Curve[EXP_CONTROL_ALGOR_PARA_NUM];

	uint16_t algor;
	uint16_t OFFON;

	int32_t paraMax, paraMin,ValMax;

	GetEXPCalibrationMinMax(EXP_Num, 
							&CalibrationMin, 
							&CalibrationMax, 
							&CalibrationTrigger);
	if(AD_Val<CalibrationMin)
		AD_Val = CalibrationMin;

	if(AD_Val>CalibrationMax)
		AD_Val = CalibrationMax;

	if(EXP_Num == 1)
	{
        if(CalibrationMax<=CalibrationMin) return;
		AD_Val = ((255 * AD_Val)/(CalibrationMax - CalibrationMin)) - \
					(CalibrationMin*255)/(CalibrationMax - CalibrationMin);
	}

#ifdef AMPERO_FLEX_PRIMARY
    FlexPrimaryExpressionQueue(AD_Val);
    return;
#endif
	GetEXPControlTarget(EXP_Num, &EXPTarget);

	if(EXPTarget == EXP_CONTROL_TYPE_VOL)
	{
		int16_t MinVol,MaxVol;

        GetEXPAlgorControlPara(EXP_Num, EXP_CONTROL_TYPE_VOL, Min, Max, Curve);

        ParaVol = CurveProcess(AD_Val, 0, 255, Curve[0]);

		MinVol = ((Min[0]*255)/100);
		MaxVol = ((Max[0]*255)/100);

		ParaVol = ((MaxVol-MinVol)*ParaVol)/(255-0)+MinVol-((MaxVol-MinVol)/(255-0))*0;

		if(ParaVol > 255)
			ParaVol = 255;

		SetPalVol(ParaVol);
	}

	GetEXPControlAlgorTarget(EXP_Num, Paratype, Effect, ParaNum);
    GetEXPAlgorControlPara(EXP_Num, EXP_CONTROL_TYPE_ALGOR_PARA, Min, Max, Curve);

	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		if(Paratype[i] <= REVB_ALGOR_NUM)
		{
			GetAlgor(Paratype[i], &algor, &OFFON);
			if(algor == Effect[i])
			{
				ParaVol = CurveProcess(AD_Val, 0, 255, Curve[i]);

				paraMin = GetParaMainVal(Paratype[i], Effect[i], ParaNum[i]);
				ValMax = paraMax = GetParaMaxVal(Paratype[i], Effect[i], ParaNum[i]);

				paraMin = ((Min[i]*paraMax)/100);
				paraMax = ((Max[i]*paraMax)/100);

				ParaVol = ((paraMax-paraMin)*ParaVol)/(255-0)+paraMin-((paraMax-paraMin)/(255-0))*0;
				if(ParaVol > ValMax)
					ParaVol = ValMax;

				if (ParaVol == HardwareParamter.PresetPara.AlgorPresetPara[Paratype[i]][ParaNum[i]])
					continue;

				SetPara(Paratype[i], Effect[i], ParaNum[i], ParaVol);
			}
		}
	}
}

uint16_t ParaOfPedalSetInPreset(uint16_t AD_Val, uint16_t *PedalPara, uint16_t *ADSPPara)
{
	return 0;
}

uint8_t CurveExp[256] = {
0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,
3,3,4,4,4,4,4,4,4,5,5,5,5,5,5,5,6,6,6,6,6,7,7,7,7,7,7,8,8,8,8,8,
9,9,9,9,10,10,10,10,11,11,11,11,11,12,12,
12,13,13,13,13,14,14,14,15,15,15,15,16,16,16,17,
17,17,18,18,19,19,19,20,20,20,21,21,22,22,23,23,
23,24,24,25,25,26,26,27,27,28,28,29,29,30,30,31,
31,32,32,33,34,34,35,35,36,37,37,38,39,39,40,41,
41,42,43,44,44,45,46,47,48,48,49,50,51,52,53,54,
54,55,56,57,58,59,60,61,62,63,64,65,67,68,69,70,
71,72,73,75,76,77,78,80,81,82,84,85,86,88,89,91,
92,94,95,97,98,100,102,103,105,107,108,110,112,114,116,117,
119,121,123,125,127,129,131,134,136,138,140,142,145,147,149,152,
154,157,159,162,164,167,169,172,175,178,180,183,186,189,192,195,
198,202,205,208,211,215,218,221,225,229,232,236,240,243,247,251,255,255
};

uint8_t CurveLog[256] = {
0,32,51,64,74,82,89,96,101,106,110,114,118,121,125,128,130,133,135,138,140,
142,144,146,148,150,152,153,155,156,158,159,161,162,164,165,166,167,168,170,
171,172,173,174,175,176,177,178,179,180,181,182,183,183,184,185,186,187,188,188,189,190,
191,191,192,193,193,194,195,195,196,197,197,198,199,199,200,200,
201,202,202,203,203,204,204,205,205,206,206,207,207,208,208,209,209,210,210,
211,211,212,212,213,213,214,214,214,215,215,216,216,217,217,217,218,218,219,219,219,220,
220,221,221,221,222,222,222,223,223,224,224,224,225,225,225,226,226,226,227,227,227,228,
228,228,229,229,229,230,230,230,230,231,231,231,232,232,232,233,233,233,233,234,234,234,
235,235,235,235,236,236,236,236,237,237,237,238,238,238,238,239,239,239,239,240,240,240,240,
241,241,241,241,242,242,242,242,243,243,243,243,243,244,244,244,244,245,245,245,245,245,246,
246,246,246,247,247,247,247,247,248,248,248,248,248,249,249,249,249,249,250,
250,250,250,250,251,251,251,251,251,252,252,252,252,252,253,253,253,253,253,
254,254,254,254,254,254,255,255,255,
};
