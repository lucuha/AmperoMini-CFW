/*
 * 声明 DSP 侧 SPI 音频主机的数据收发、缓冲区读写及初始化接口。
 * Declares audio transfers, buffer access and initialization for the DSP SPI audio master.
 */

#ifndef __SPI_AUDIO_H__
#define __SPI_AUDIO_H__

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "lpspi_master.h"

#include "usb_device_audio.h"
#include "audio_pre_post_processing.h"
#include "config.h"
#include "CS4272.h"
typedef struct _spi_audio_master_handle
{
    spi_master_handle_t dev;

    uint8_t             *txBuf;
} spi_audio_master_handle_t;

#if defined(__GNUC__) && !defined(__ARMCC_VERSION)
#define SECTION_UNINIT(var, name) var __attribute__((section(name)))
#define SECTION_UNINIT_ALIGN(var, name, alignment) var __attribute__((section(name), aligned(alignment)))
#define SECTION_INIT(var, name) var __attribute__((section(name)))
#define SECTION_INIT_ALIGN(var, name, alignment) var __attribute__((section(name), aligned(alignment)))
#else
#define SECTION_UNINIT(var, name)					__attribute__((section(name), zero_init)) var
#define SECTION_UNINIT_ALIGN(var, name, align)		__attribute__((section(name), zero_init)) __align(align) var

#define SECTION_INIT(var, name)						__attribute__((section(name))) var
#define SECTION_INIT_ALIGN(var, name, align)		__attribute__((section(name))) __align(align) var
#endif

void SpiAudioMasterTransferData(spi_audio_master_handle_t *handle, int32_t *txBuf, int32_t *rxBuf, uint32_t size);

void SpiAudioMasterInit(spi_audio_master_handle_t *handle);
void AudioSPI_Init(void);
void SpiAudioTransferData(int32_t *txBuf, int32_t *rxBuf, uint32_t size);
void AudioOUTSPI(int32_t* SPIAudioOUTBuff);
void AudioINSPI(int32_t* SPIAudioINBuff);
void SPITEST (uint8_t *txBuf,uint8_t *rxBuf, uint32_t size);
void Write_SPI_IN_Data(int32_t *Data, uint32_t len);
void Read_SPI_IN_Data(int32_t *Data, uint32_t len);
void Write_SPI_OUT_Data(int32_t *Data, uint32_t len);
void Read_SPI_OUT_Data(int32_t *Data, uint32_t len);

#endif
