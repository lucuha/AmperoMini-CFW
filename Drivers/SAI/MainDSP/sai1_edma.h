/*
 * 声明 DSP 侧 SAI1 音频流的初始化、停止与缓冲区收发接口。
 * Declares initialization, shutdown and buffer transfer functions for the DSP SAI1 audio stream.
 */

#ifndef __SAI_EDMA_H
#define __SAI_EDMA_H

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
#include "app.h"
#include "sai2_edma.h"
#include "spi_audio_master.h"

typedef enum {
	AUDIO_INIT   = 0,
	AUDIO_INIT_FINISH,
}AudioInitTypeDef;

typedef struct{
	uint32_t SamplingFrequency;
	uint16_t FrameSize;
	AudioInitTypeDef AudioInitState;
	uint16_t AudioInitFlag;
	uint32_t InitSamplingFrequency;
	uint16_t InitFrameSize;
}AudioConfig;

extern volatile int32_t I2S_DataBuff[PLAY_CHANNELS*MAX_AUDIO_BUFF*3];
extern volatile uint32_t Write_I2S_DataBuffw, Read_I2S_DataBuffr;

extern AudioConfig AudioConfigStatic;

uint8_t Audio_I2S1_Init(uint32_t SamplingFrequency, uint16_t FrameSize);

void AudioINHandler(uint8_t Flag);

void AudioOUTHandler(uint8_t Flag);

void Audio_Stop(void);

void WriteI2SBuff(uint32_t *buff, uint32_t len);
void ReadI2SBuff(int32_t *buff, uint32_t len);

#endif
