/*
 * 声明 DSP 侧 SAI2 音频流的初始化、停止与缓冲区收发接口。
 * Declares initialization, shutdown and buffer transfer functions for the DSP SAI2 audio stream.
 */

#ifndef __SAI_EDMA_SAI2_H
#define __SAI_EDMA_SAI2_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"
#include "CS4272.h"
#include "fsl_sai_edma.h"
#include "fsl_dmamux.h"
#include "usb_device_audio.h"
#include "audio_pre_post_processing.h"

typedef enum {
	AUDIO_INIT_SAI2   = 0,
	AUDIO_INIT_FINISH_SAI2,
}AudioInitTypeDef_SAI2;

typedef struct{
	uint32_t SamplingFrequency;
	uint16_t FrameSize;
	AudioInitTypeDef_SAI2 AudioInitState;
	uint16_t AudioInitFlag;
	uint32_t InitSamplingFrequency;
	uint16_t InitFrameSize;
}AudioConfig_SAI2;

extern volatile int32_t I2S_DataBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
extern volatile uint32_t Write_I2S_DataBuffw, Read_I2S_DataBuffr;

extern AudioConfig_SAI2 AudioConfigStatic_SAI2;

uint8_t Audio_I2S1_Init_SAI2(uint32_t SamplingFrequency, uint16_t FrameSize);

void AudioINHandler_SAI2(uint8_t Flag);

void AudioOUTHandler_SAI2(uint8_t Flag);

void Audio_Stop_SAI2(void);

void Write_SAI2_IN_Data(int32_t *Data, uint32_t len);
void Read_SAI2_IN_Data(int32_t *Data, uint32_t len);

void Write_SAI2_OUT_Data(int32_t *Data, uint32_t len);
void Read_SAI2_OUT_Data(int32_t *Data, uint32_t len);

#endif
