/*
 * 定义 USB 音频设备状态，并声明设备初始化、音量设置及 MIDI 发送接口。
 * Defines USB audio device state and declares interfaces for device initialization, volume control and MIDI transmission.
 *
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016 NXP
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * o Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from this
 * software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef __USB_AUDIO_SPEAKER_H__
#define __USB_AUDIO_SPEAKER_H__ 1U

#include "stdint.h"
#include "usb_device_descriptor.h"
#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
	#define CONTROLLER_ID kUSB_ControllerEhci0
#endif

#if defined(USB_DEVICE_CONFIG_KHCI) && (USB_DEVICE_CONFIG_KHCI > 0U)
	#define CONTROLLER_ID kUSB_ControllerKhci0
#endif

#if defined(USB_DEVICE_CONFIG_LPCIP3511FS) && (USB_DEVICE_CONFIG_LPCIP3511FS > 0U)
	#define CONTROLLER_ID kUSB_ControllerLpcIp3511Fs0
#endif

#if defined(USB_DEVICE_CONFIG_LPCIP3511HS) && (USB_DEVICE_CONFIG_LPCIP3511HS > 0U)
	#define CONTROLLER_ID kUSB_ControllerLpcIp3511Hs0
#endif

#define USB_DEVICE_INTERRUPT_PRIORITY (3U)

typedef struct
{
	usb_device_handle deviceHandle;
	uint8_t speed;
	uint8_t  SetConfiguration;

	int8_t  RecAlternativeSetting;
	int8_t  RecMuteMast;
	int8_t  RecMuteL;
	int8_t  RecMuteR;
	volatile int16_t RecVolumeMast;
	volatile int16_t RecVolumeL;
	volatile int16_t RecVolumeR;
	int16_t RecMaxVolume;
	int16_t RecMinVolume;
	int16_t RecResVolume;

	int16_t RecVolumeMastCurrent;
	int16_t RecVolumeLCurrent;
	int16_t RecVolumeRCurrent;

	int8_t  PlayAlternativeSetting;
	int8_t  PlayMuteMast;
	int8_t  PlayMuteL;
	int8_t  PlayMuteR;
	volatile int16_t PlayVolumeMast;
	volatile int16_t PlayVolumeL;
	volatile int16_t PlayVolumeR;
	int16_t PlayMaxVolume;
	int16_t PlayMinVolume;
	int16_t PlayResVolume;

	int16_t PlayVolumeMastCurrent;
	int16_t PlayVolumeLCurrent;
	int16_t PlayVolumeRCurrent;

	uint32_t SampleFreq;
	uint32_t FeedbackRate;
	float RealitySampleFreq;

	uint8_t ClockSele;
}AudioControl_t;

typedef struct
{
	uint16_t wNumSubRanges;
	uint8_t bMIN;
	uint8_t bMAX;
	uint8_t bRES;
}range_layout1;

typedef struct
{
	uint16_t wNumSubRanges;
	uint16_t wMIN;
	uint16_t wMAX;
	uint16_t wRES;
}range_layout2;

typedef struct
{
	uint16_t wNumSubRanges;
	uint32_t dMIN;
	uint32_t dMAX;
	uint32_t dRES;
}range_layout3;
void USB_APPInit(void);
uint8_t USB_MIDI_IN_Send(uint8_t *data, uint32_t len);
void USB_Volume_GainCalculate(void);
#endif
