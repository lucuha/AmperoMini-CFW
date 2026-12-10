/*
 * 定义 MCU 算法运行状态并声明算法初始化与音频帧处理接口。
 * Defines MCU algorithm state and declares the algorithm setup and audio frame processing interfaces.
 */

#ifndef __ALGORITHM_H
#define __ALGORITHM_H

#include "fsl_device_registers.h"
#include "config.h"
#include "Global.h"
#include "audio.h"

#define NEED_MUTE		0
#define NO_NEED_MUTE	2
#define NC				5

#define MUTE				1
#define NO_MUTE_ALGOR_RUN	3
#define BYPASS				4

#define INPUT_L_IXD	0
#define INPUT_R_IXD	1

#define OUTPUT_L_IXD	0
#define OUTPUT_R_IXD	1

typedef struct{
	__IO uint16_t AlgorFunctionSerialNumber[ALGOR_TYPE_NUM];
	__IO uint16_t AlgorOFFON[ALGOR_TYPE_NUM];

	__IO AlgorFunctionInit_t AlgorFunctionInit[ALGOR_TYPE_NUM];
	__IO AlgorFunction_t AlgorFunction[ALGOR_TYPE_NUM];

	__IO uint16_t AlgorStateMachine;
	__IO uint16_t AlgorStateMachineFade;

	__IO uint16_t FadeVol;
	__IO uint16_t AlgorPara[ALGOR_TYPE_NUM][ALGOR_PARA_NUM];
}AlgorWorkPara_t;

extern AlgorWorkPara_t AlgorWorkPara;

void AlgorithmProcessInit(void);
void AlgoritmInit(uint32_t AlgorInitFlag, uint8_t *DataPara);
void AlgorithmFrameProcess(int32_t * AduioData, uint16_t FrameSize);

#endif
