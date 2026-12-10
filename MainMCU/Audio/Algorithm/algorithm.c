/*
 * 按设置的顺序调用已启用的算法来处理音频帧，并控制静音和旁通切换时的渐变。
 * Processes audio frames through enabled algorithms in order and controls fades during mute and bypass transitions.
 */

#include "algorithm.h"

AlgorWorkPara_t AlgorWorkPara;

int32_t sinTab44_JTM45[44] = { 
0,148892,294766,434667,565760,685387,791125,880831,
952687,1005236,1037414,1048569,1038475,1007336,955783,884861,
796008,691023,572035,441454,301927,156282,7470,-141494,
-287590,-427859,-559456,-679717,-786203,-876756,-949542,-1003085,
-1036301,-1048516,-1039483,-1009385,-958831,-888847,-800850,-696624,
-578281,-448218,-309073,-163665};

void process(int32_t *data, 
			 __IO uint16_t *AlgorPara,
			 uint16_t *ch_sel,
			 unsigned char *state_lr,
			 unsigned int *sw_foot)
{
	return;
}

inline static void FadeStateProc(int32_t * AduioData, uint16_t FrameSize)
{
	uint32_t i;

	for(i=0;i<FrameSize;i++)
	{
		*(AduioData) = (*(AduioData)*AlgorWorkPara.FadeVol)>>8;
		AduioData++;
		*(AduioData) = (*(AduioData)*AlgorWorkPara.FadeVol)>>8;
		AduioData++;

		if(AlgorWorkPara.AlgorStateMachineFade==NEED_MUTE)
		{
			for(i=0;i<FrameSize;i++)
			{
				if(AlgorWorkPara.FadeVol!=0)
					AlgorWorkPara.FadeVol--;
				else
				{
					AlgorWorkPara.AlgorStateMachine=MUTE;
					AlgorWorkPara.AlgorStateMachineFade=NC;
					break;
				}
			}
		}
		if(AlgorWorkPara.AlgorStateMachineFade==NO_NEED_MUTE)
		{
			for(i=0;i<FrameSize;i++)
			{
				if(AlgorWorkPara.FadeVol<255)
					AlgorWorkPara.FadeVol++;
				else
				{
					AlgorWorkPara.AlgorStateMachine = NO_MUTE_ALGOR_RUN;
					AlgorWorkPara.AlgorStateMachineFade=NC;
					break;
				}
			}
		}
	}
}

void AlgorithmProcessInit(void)
{
	uint32_t i;

	AlgorWorkPara.AlgorStateMachineFade=NC;
	AlgorWorkPara.AlgorStateMachine = BYPASS;
	AlgorWorkPara.FadeVol = 0xff;
	for(i=0;i<12;i++)
	{
		AlgorWorkPara.AlgorFunction[i] = NULL;
		AlgorWorkPara.AlgorFunctionInit[i] = NULL;
	}
}

void AlgoritmInit(uint32_t AlgorInitType, uint8_t *DataPara)
{
	if(AlgorWorkPara.AlgorFunctionInit[AlgorInitType])
		AlgorWorkPara.AlgorFunctionInit[AlgorInitType](AlgorWorkPara.AlgorPara[AlgorInitType],DataPara);
}

void AlgorithmFrameProcess(int32_t * AduioData, uint16_t FrameSize)
{
	uint32_t i,num;

	switch(AlgorWorkPara.AlgorStateMachine)
	{
		case MUTE:
			FadeStateProc(AduioData, FrameSize);
			break;
		case NO_MUTE_ALGOR_RUN:
			FadeStateProc(AduioData, FrameSize);

			for(i=0;i<ALGOR_TYPE_NUM;i++)
			{
				num = AlgorWorkPara.AlgorFunctionSerialNumber[i];
				if(AlgorWorkPara.AlgorFunction[num] && (AlgorWorkPara.AlgorOFFON[num]==ALGOR_ON))
					AlgorWorkPara.AlgorFunction[num](AduioData,
												   AlgorWorkPara.AlgorPara[num],
												   &FrameSize,
												   NULL,
												   NULL);
			}
			break;
		case BYPASS:
			FadeStateProc(AduioData, FrameSize);
			break;	
		default:
			AlgorWorkPara.AlgorStateMachine = MUTE;
	}
}
