/*
 * 管理 USB 音频录放缓冲区，并处理音频样本增益。
 * Manages USB audio playback and recording buffers and applies gain to audio samples.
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

#include "usb_device_config.h"
#include "usb.h"
#include "usb_device.h"
#include "usb_device_descriptor.h"

#if USB_DEVICE_CONFIG_AUDIO
#include "usb_device_audio.h"

#endif
#include "audio_speaker.h"
#include "config.h"
#include "audio.h"

int32_t audioPlayDataBuff[2][(AUDIO_STREAM_OUT_PACKET/4)*5];
volatile uint32_t WritePlayData_w=0;
volatile uint32_t ReadPlayData_w=0;
#define PlayDET(rd,wr,len)   ((wr)>=(rd)?((wr)-(rd)):((wr)+(len)-(rd)))
uint32_t PlayFlag=0;

float PlayGain = 1.0;

Volume_Cal PlayVol = {1.0,1.0,1.0};
Volume_Cal RecVol = {1.0,1.0,1.0};

void PlayBuffInit(void)
{
	for(int i=0;i<2;i++)
		for(PlayFlag=0;PlayFlag<((AUDIO_STREAM_OUT_PACKET/4)*5);PlayFlag++)
			audioPlayDataBuff[i][PlayFlag] = 0;

	PlayFlag=0;
	WritePlayData_w=0, ReadPlayData_w=0;

	PlayGain = 1.0;
}

uint32_t GetValidPlayDataNum(void)
{
	return PlayDET(ReadPlayData_w, WritePlayData_w, ((AUDIO_STREAM_OUT_PACKET/4)*5));
}

#define PLAY_BUFF_CNT  (64*3)

#define DET(rd,wr,len)   ((wr)>=(rd)?(wr)-(rd):(wr)+(len)-(rd))

int32_t GainProcess(int32_t data, float Gain)
{
	float dataTemp = (((float)data/8388608.f)*Gain);

	if(dataTemp>1)
		dataTemp = 1;
	else if(dataTemp < -1)
		dataTemp = -1;

	return ((int32_t)(dataTemp*8388607.f));
}

float dBtoAv[] = {
	0.1,
	0.112201845,
	0.125892541,
	0.141253754,
	0.158489319,
	0.177827941,
	0.199526231,
	0.223872114,
	0.251188643,
	0.281838293,
	0.316227766,
	0.354813389,
	0.398107171,
	0.446683592,
	0.501187234,
	0.562341325,
	0.630957344,
	0.707945784,
	0.794328235,
	0.891250938,
	1,
	1.122018454,
	1.258925412,
	1.412537545,
	1.584893192,
	1.77827941,
	1.995262315,
	2.238721139,
	2.511886432,
	2.818382931,
	3.16227766,
	3.548133892,
	3.981071706,
	4.466835922,
	5.011872336,
	5.623413252,
	6.309573445,
	7.079457844,
	7.943282347,
	8.912509381,
	10,
};

extern AudioControl_t AudioControl;
float GainInt2Float(uint16_t Volume);

inline float GainInt2Float(uint16_t Volume)
{
    float TmpData0;
    int TmpData1;
    float TmpGain;
    TmpData1 =  (-1) * (65536 - Volume);
    TmpData0 = (float)TmpData1/32767.f;
    TmpGain = pow(10.0,(TmpData0*2)); 
    return TmpGain;
}

void CalGain(void)
{
    if(AudioControl.PlayMuteMast == 0x01)
    {
        PlayVol.GainMast = 0.0;   
    }
    else 
    {
        if(AudioControl.PlayVolumeMast != 0)
        {
            PlayVol.GainMast = GainInt2Float((uint16_t)AudioControl.PlayVolumeMast);
        }
        else
        {
            PlayVol.GainMast = 1.0;
        }
    }

    if(AudioControl.PlayMuteL == 0x01)
    {
        PlayVol.GainLeft = 0.0;
    }
    else
    {
        if(AudioControl.PlayVolumeL != 0)
        {
            PlayVol.GainLeft = GainInt2Float((uint16_t)AudioControl.PlayVolumeL);
        }
        else
        {
            PlayVol.GainLeft = 1.0;
        }
    }

    if(AudioControl.PlayMuteR == 0x01)
    {
        PlayVol.GainRight = 0.0;
    }
    else
    {
        if(AudioControl.PlayVolumeR != 0)
        {
            PlayVol.GainRight = GainInt2Float((uint16_t)AudioControl.PlayVolumeR);
        }
        else
        {
            PlayVol.GainRight = 1.0;
        }
    }

    if(AudioControl.RecMuteMast == 0x01)
    {
        RecVol.GainMast = 0.0;
    }
    else
    {
        if(AudioControl.RecVolumeMast != 0)
        {
            RecVol.GainMast = GainInt2Float((uint16_t)AudioControl.RecVolumeMast);
        }
        else
        {
            RecVol.GainMast = 1.0;
        }
    }

    if(AudioControl.RecMuteL == 0x01)
    {
        RecVol.GainLeft = 0.0;
    }
    else
    {
        if(AudioControl.RecVolumeL != 0)
        {
            RecVol.GainLeft = GainInt2Float((uint16_t)AudioControl.RecVolumeL);
        }
        else
        {
            RecVol.GainLeft = 1.0;
        }
    }

    if(AudioControl.RecMuteR == 0x01)
    {
        RecVol.GainRight = 0.0;
    }
    else
    {
        if(AudioControl.RecVolumeR != 0)
        {
            RecVol.GainRight = GainInt2Float((uint16_t)AudioControl.RecVolumeR);
        }
        else
        {
            RecVol.GainRight = 1.0;
        }
    }
}

uint32_t usb_play_read_cnt = 0;
uint32_t usb_play_write_cnt = 0;
uint32_t usb_tmp_cnt = 0;
uint32_t usb_tmp_flag = 0;
uint32_t testWritePlayData_w=0;
uint32_t testReadPlayData_w=0;
#define USB_PLAY_POINT 128
void ReadPlayData(int32_t *Data, uint32_t *ActualLen, uint32_t Len, uint32_t SampleFreq)
{
	uint16_t i;
	int32_t *pDate = Data;

	if(PlayFlag==0)
	{
        testWritePlayData_w = WritePlayData_w;
		if(testWritePlayData_w > 0)
        {
            usb_play_write_cnt = USB_PLAY_POINT;
            usb_play_read_cnt = 0;
            if(testWritePlayData_w >= USB_PLAY_POINT)
            {
                ReadPlayData_w = testWritePlayData_w - USB_PLAY_POINT;
            }
            else
            {
                ReadPlayData_w = PLAY_BUFF_CNT - USB_PLAY_POINT + testWritePlayData_w;
            }
            testReadPlayData_w = ReadPlayData_w;
			PlayFlag = 1;
        }
		else
        {
			for(i=0;i<Len;i++)
				*(pDate+(i<<1))=*(pDate+(i<<1)+1)=0;
        }
	}
	if(PlayFlag==1)
	{
		for(i=0;i<Len;i++)
		{
			*(pDate+(i<<1)) = audioPlayDataBuff[0][ReadPlayData_w];
			*(pDate+(i<<1)+1) = audioPlayDataBuff[1][ReadPlayData_w];

            usb_play_read_cnt++;
            ReadPlayData_w++;
            if(ReadPlayData_w == WritePlayData_w)
            {
                PlayBuffInit();
            }

            if(ReadPlayData_w>=PLAY_BUFF_CNT)
                ReadPlayData_w = 0;
		}
	}
	*ActualLen = Len;
}

void WritePlayData(int32_t *Data, uint32_t Len, uint32_t SampleFreq)
{
	uint16_t USB_OutGain;

	GetUSBOut_Gain(&USB_OutGain);
	if(USB_OutGain>(sizeof(dBtoAv)/sizeof(dBtoAv[0])))
		USB_OutGain = (sizeof(dBtoAv)/sizeof(dBtoAv[0]))-1;

	for(int i=0;i<Len;i++)
	{
		audioPlayDataBuff[0][WritePlayData_w] = GainProcess(Data[i*2+0], PlayGain*PlayVol.GainMast*PlayVol.GainLeft);
		audioPlayDataBuff[1][WritePlayData_w] = GainProcess(Data[i*2+1], PlayGain*PlayVol.GainMast*PlayVol.GainRight);

		if(PlayGain < dBtoAv[USB_OutGain])
			PlayGain += 0.01f;
		if(PlayGain > dBtoAv[USB_OutGain])
			PlayGain -= 0.01f;

        usb_play_write_cnt++;
		WritePlayData_w++;

		if(WritePlayData_w >= PLAY_BUFF_CNT)
			WritePlayData_w = 0;
	}
}

int32_t audioRecDataBuff[2][(AUDIO_STREAM_IN_PACKET/4)*5];
volatile uint32_t WriteRecData_w=0;
volatile uint32_t ReadRecData_w=0;
uint32_t RecFlag=0;

#define REC_BUFF_CNT  128

float RecGain=1;

void RecBuffInit(void)
{
	for(int i=0;i<2;i++)
		for(RecFlag=0;RecFlag<((AUDIO_STREAM_IN_PACKET/4)*5);RecFlag++)
			audioRecDataBuff[i][RecFlag] = 0;

	RecFlag=0;
	WriteRecData_w=0, ReadRecData_w=0;

	RecGain=1.0;
}

 void ReadRecData(int32_t *Data, uint32_t *ActualLen, uint32_t Len, uint32_t SampleFreq, uint8_t *rateAdjust)
{
	uint16_t i;
	int32_t *pDate = Data;

	if(RecFlag==0)
	{
		if(DET(ReadRecData_w,WriteRecData_w,REC_BUFF_CNT) >= (REC_BUFF_CNT/2))
			RecFlag = 1;
		else 
			for(i=0;i<Len;i++)
				*(pDate+(i<<1))=*(pDate+(i<<1)+1)=0;
	}
	else
	{
        if(DET(ReadRecData_w,WriteRecData_w,REC_BUFF_CNT) >= 96)
        {
            *rateAdjust = 1;
        }
        else
        {
            *rateAdjust = 0;
        }
		for(i=0;i<Len;i++)
		{
			*(pDate+(i<<1)) = audioRecDataBuff[0][ReadRecData_w];
			*(pDate+(i<<1)+1) = audioRecDataBuff[1][ReadRecData_w];

            ReadRecData_w++;
            if(ReadRecData_w>=REC_BUFF_CNT)
                ReadRecData_w = 0;
		}
	}
	*ActualLen = Len;
}

int32_t sinTab44[44] = { 
0,148892,294766,434667,565760,685387,791125,880831,
952687,1005236,1037414,1048569,1038475,1007336,955783,884861,
796008,691023,572035,441454,301927,156282,7470,-141494,
-287590,-427859,-559456,-679717,-786203,-876756,-949542,-1003085,
-1036301,-1048516,-1039483,-1009385,-958831,-888847,-800850,-696624,
-578281,-448218,-309073,-163665};
int32_t cun_sinTab44 = 0;

void WriteRecData(int32_t *Data, uint32_t Len, uint32_t SampleFreq)
{
	uint16_t USB_IN_Gain;
	for(int i=0;i<Len;i++)
	{
		GetUSB_INGain(&USB_IN_Gain);
		if(USB_IN_Gain>(sizeof(dBtoAv)/sizeof(dBtoAv[0])))
			USB_IN_Gain = (sizeof(dBtoAv)/sizeof(dBtoAv[0]))-1;

		audioRecDataBuff[0][WriteRecData_w] = GainProcess(Data[i*2+0], RecGain*RecVol.GainMast*RecVol.GainLeft);
		audioRecDataBuff[1][WriteRecData_w] = GainProcess(Data[i*2+1], RecGain*RecVol.GainMast*RecVol.GainRight);

		if(RecGain < dBtoAv[USB_IN_Gain])
			RecGain += 0.01f;
		if(RecGain > dBtoAv[USB_IN_Gain])
			RecGain -= 0.01f;

		WriteRecData_w++;
		if(WriteRecData_w >= REC_BUFF_CNT)
			WriteRecData_w = 0;
	}
}
