/*
 * 处理表情踏板输入，并根据当前分配控制效果参数和哇音开关。
 * Handles expression pedal input and applies the current assignments to effect parameters and wah switching.
 */

#include "exp_process.h"

uint32_t EXP_Process(void * Message)
{
	return 0;
}

uint16_t FX1flag = 0,FX2flag = 0, FX1_2_flag=0;
uint16_t GetEXPAlgorModeTemp[]={0,0,0,0};
#if 1
void SetAlgorPedalTarget(uint16_t FX1_flag,uint16_t FX2_flag,uint16_t PedalTarget)
{
	uint16_t algorithm_id = 0;
	uint16_t effect_enabled = 0;
	if(PedalTarget == 0)
	{
		if(FX1_flag == 1)
		{
			GetAlgor(0, &algorithm_id, &effect_enabled);
			if(16<= algorithm_id && algorithm_id<=20)
			{
				if(effect_enabled != 0)
					SetAlgor(0, algorithm_id, 0);
			}
		}
		if(FX2_flag == 1)
		{
			GetAlgor(1, &algorithm_id, &effect_enabled);
			if(38<= algorithm_id && algorithm_id<=42)
			{
				if(effect_enabled != 0)
					SetAlgor(1, algorithm_id, 0);
			}	
		}
	}
	else if(PedalTarget == 1)
	{
		if(FX1_flag == 1)
		{
			GetAlgor(0, &algorithm_id, &effect_enabled);
			if(16<= algorithm_id && algorithm_id<=20)
			{
				if(effect_enabled != 1)
					SetAlgor(0, algorithm_id, 1);
			}
		}
		if(FX2_flag == 1)
		{
			GetAlgor(1, &algorithm_id, &effect_enabled);
			if(38<= algorithm_id && algorithm_id<=42)
			{
				if(effect_enabled != 1)
					SetAlgor(1, algorithm_id, 1);
			}	
		}
	}
}

uint32_t Wah_ONOFF(void)
{
	return 0;
}
#else
uint32_t Wah_ONOFF(void)
{
	return 0;
}
#endif
