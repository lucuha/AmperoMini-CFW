/*
 * 声明 MCU 侧 SPI 音频从机的数据传输与音频处理初始化接口。
 * Declares data transfers for the MCU SPI audio slave and initialization of audio processing.
 */

#ifndef __SPI_AUDIO_H__
#define __SPI_AUDIO_H__

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "lpspi_slave.h"

#include "config.h"
#include "cs4272_codec.h"
#include "drum.h"
#include "audio_pre_post_processing.h"
#include "usb_device_audio.h"
#define AUDIO_FRAME_SIZE 64U

typedef struct _spi_audio_slave_handle
{
    spi_slave_handle_t  dev;

    uint8_t             *rxBuf;
} spi_audio_slave_handle_t;

typedef bool SpiAudioInit_Flag;

extern SpiAudioInit_Flag AudioInitState;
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

void SpiAudioSlaveTransferData(spi_audio_slave_handle_t *handle, int32_t *txBuf, int32_t *rxBuf, uint32_t size);
void SpiAudioTransferData(int32_t *txBuf, int32_t *rxBuf, uint32_t size);
void AudioSPI_Init(void);
void SpiAudioSlaveInit(spi_audio_slave_handle_t *handle);
void SPITEST (uint8_t *txBuf ,uint8_t *rxBuf, uint32_t size);

void AudioDeveiveInit(void);
void AudioProcessInit(void);
#endif
