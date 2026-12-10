/*
 * 定义 USB 音频接口、端点参数及录放缓冲区访问接口。
 * Defines USB audio interfaces and endpoint constants and declares access to playback and recording buffers.
 *
 * Copyright (c) 2015 - 2016, Freescale Semiconductor, Inc.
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

#ifndef __USB_DEVICE_AUDIO_H__
#define __USB_DEVICE_AUDIO_H__ 1

#if USB_DEVICE_CONFIG_AUDIO
#define USBCFG_AUDIO_CLASS_2_0 0
#endif

#define USB_AUDIO_CONTROL_INIER 0
#define USB_AUDIO_REC_INTER	1
#define USB_AUDIO_PLAY_INTER	2
#define USB_MIDI_CONTROL_INIER 3
#define USB_MIDI_FLOW_INIER 3
#define USB_HID_INIER 5

#define AUDIO_CONTROL_IN_EP		0x80
#define AUDIO_CONTROL_OUT_EP	0x00
#define AUDIO_IN_EP		0x82
#define AUDIO_OUT_EP	0x02
#define MIDI_IN_EP		0x83
#define MIDI_OUT_EP		0x03

#define FORMAT_TYPE_UNDEFINED 0x00
#define FORMAT_TYPE_I 0x01
#define FORMAT_TYPE_II 0x02
#define FORMAT_TYPE_III 0x03

#define DESCRIPTOR_UNDEFINED 0x00
#define EP_GENERAL 0x01

#define REQUEST_CODE_UNDEFINED 0x00
#define CUR 0x01
#define RANGE 0x02
#define MEM 0x03

#define AUDIO_DEVICE 0x01

#define INTERFACE_SUBCLASS_UNDEFINED 0x00
#define AUDIOCONTROL 0x01
#define AUDIOSTREAMING 0x02
#define MIDISTREAMING 0x03

#define INTERFACE_PROTOCOL_UNDEFINED 0x00
#define IP_VERSION_02_00 0x20

#define CS_UNDEFINED 0x20
#define CS_DEVICE 0x21
#define CS_CONFIGURATION 0x22
#define CS_STRING 0x23
#define CS_INTERFACE 0x24
#define CS_ENDPOINT 0x25

#define AS_DESCRIPTOR_UNDEFINED 0x00
#define AS_GENERAL 0x01
#define FORMAT_TYPE 0x02
#define ENCODER 0x03
#define DECODER 0x04

#define AC_DESCRIPTOR_UNDEFINED 0x00
#define HEADER 0x01
#define INPUT_TERMINAL 0x02
#define OUTPUT_TERMINAL 0x03
#define MIXER_UNIT 0x04
#define SELECTOR_UNIT 0x05
#define FEATURE_UNIT 0x06
#define EFFECT_UNIT 0x07
#define PROCESSING_UNIT 0x08
#define EXTENSION_UNIT 0x09
#define CLOCK_SOURCE 0x0A
#define CLOCK_SELECTOR 0x0B
#define CLOCK_MULTIPLIER 0x0C
#define SAMPLE_RATE_CONVERTER 0x0D

#define FUNCTION_SUBCLASS_UNDEFINED 0x00
#define DESKTOP_SPEAKER 0x01
#define HOME_THEATER 0x02
#define MICROPHONE 0x03
#define HEADSET 0x04
#define TELEPHONE 0x05
#define CONVERTER 0x06
#define VOICE_SOUND_RECORDER 0x07
#define IO_BOX 0x08
#define MUSICAL_INSTRUMENT 0x09
#define PRO_AUDIO 0x0A
#define AUDIO_VIDEO 0x0B
#define CONTROL_PANEL 0x0C
#define OTHER 0xFF

#define CS_CONTROL_UNDEFINED 0x00
#define CS_SAM_FREQ_CONTROL 0x01
#define CS_CLOCK_VALID_CONTROL 0x02

#define FU_CONTROL_UNDEFINED 0x00
#define FU_MUTE_CONTROL 0x01
#define FU_VOLUME_CONTROL 0x02

#define AS_CONTROL_UNDEFINED 0x00
#define AS_ACT_ALT_SETTING_CONTROL 0x01
#define AS_VAL_ALT_SETTINGS_CONTROL 0x02
#define AS_AUDIO_DATA_FORMAT_CONTROL 0x03

#define AUDIO_OUT_PACKET	(MAX_AUDIO_BUFF)
#define AUDIO_IN_PACKET	(MAX_AUDIO_BUFF)
#define AUDIO_DEFAULT_VOLUME	70

#define MIDI_OUT_PACKET 64
#define MIDI_IN_PACKET  64

#define HID_OUT_PACKET 64
#define HID_IN_PACKET  64

#include "stdint.h"

typedef struct Volume_Cal
{
    float GainMast;
    float GainLeft;
    float GainRight;
}Volume_Cal;
extern volatile uint8_t Vol_Adj_Flag;
void PlayBuffInit(void);
uint32_t GetValidPlayDataNum(void);
void ReadPlayData(int32_t *Data, uint32_t *ActualLen, uint32_t Len, uint32_t SampleFreq);
void WritePlayData(int32_t *Data, uint32_t Len, uint32_t SampleFreq);

void RecBuffInit(void);
uint32_t GetValidRecDataNum(void);
void ReadRecData(int32_t *Data, uint32_t *ActualLen, uint32_t Len, uint32_t SampleFreq, uint8_t *rateAdjust);
void WriteRecData(int32_t *Data, uint32_t Len, uint32_t SampleFreq);

void CalGain(void);

#endif
