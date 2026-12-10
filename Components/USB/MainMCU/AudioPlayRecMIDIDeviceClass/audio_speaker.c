/*
 * 初始化 USB 复合设备，处理音频类请求以及录放和 MIDI 端点回调。
 * Initializes the composite USB device and handles audio class requests and callbacks for the playback, recording and MIDI endpoints.
 *
 * Copyright (c) 2015 - 2016, Freescale Semiconductor, Inc.
 * Copyright 2016 - 2017 NXP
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
#include "config.h"
#include "usb_device_audio.h"

#include "usb_device_ch9.h"
#include "usb_device_descriptor.h"

#include "audio_speaker.h"
#include "fsl_device_registers.h"
#include "clock_config.h"
#include "board.h"
#include "fsl_debug_console.h"
#include <stdio.h>
#include <stdlib.h>
#if (defined(FSL_FEATURE_SOC_SYSMPU_COUNT) && (FSL_FEATURE_SOC_SYSMPU_COUNT > 0U))
#include "fsl_sysmpu.h"
#endif

#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
#include "usb_phy.h"
#endif
#include "USBD_MIDI.h"
#include "pin_mux.h"
#include "fsl_sai.h"
#include "fsl_dmamux.h"
#include "fsl_sai_edma.h"

#include "SpiAudio.h"

USB_DMA_NONINIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
int32_t audioPlayPacket[AUDIO_STREAM_OUT_PACKET*2];
int32_t audioPlayPacket_Temp[AUDIO_STREAM_OUT_PACKET*2];

USB_DMA_NONINIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
int32_t audioRecPacket[AUDIO_STREAM_IN_PACKET*2];
int32_t audioRecPacket_Temp[AUDIO_STREAM_IN_PACKET*2];

USB_DMA_NONINIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
uint8_t audioFeedBackBuffer[4];

uint8_t USB_MIDIBuff_OUT[AUDIO_MIDI_OUT_PACKET*2];

extern uint8_t g_UsbDeviceInterface[USBD_MAX_NUM_INTERFACES]; 

#define SAMP_FREQ_44_1KHZ_EN	1
#define SAMP_FREQ_48_0KHZ_EN	0
#define SAMP_FREQ_88_2KHZ_EN	0
#define SAMP_FREQ_96_0KHZ_EN	0
#define SAMP_FREQ_176_4KHZ_EN	0
#define SAMP_FREQ_192_0KHZ_EN	0

#define SAMPLE_FREQ_NUM	   (SAMP_FREQ_176_4KHZ_EN+\
							SAMP_FREQ_192_0KHZ_EN+\
							SAMP_FREQ_44_1KHZ_EN+\
							SAMP_FREQ_48_0KHZ_EN+\
							SAMP_FREQ_88_2KHZ_EN+\
							SAMP_FREQ_96_0KHZ_EN)

#if (SAMP_FREQ_176_4KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif
#if (SAMP_FREQ_192_0KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif
#if (SAMP_FREQ_44_1KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif
#if (SAMP_FREQ_48_0KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif
#if (SAMP_FREQ_88_2KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif
#if (SAMP_FREQ_96_0KHZ_EN>1)
	#error	"宏定义 SAMP_FREQ_176_4KHZ_EN 只能是0或者1"
#endif

uint8_t SampleFreqLayout3Tab[]=
{
(SAMPLE_FREQ_NUM&0xff),((SAMPLE_FREQ_NUM>>8)&0xff),

#if (SAMP_FREQ_176_4KHZ_EN == 1)
	(SAMP_FREQ_176_4KHZ&0xff),((SAMP_FREQ_176_4KHZ>>8)&0xff),((SAMP_FREQ_176_4KHZ>>16)&0xff),((SAMP_FREQ_176_4KHZ>>24)&0xff),
	(SAMP_FREQ_176_4KHZ&0xff),((SAMP_FREQ_176_4KHZ>>8)&0xff),((SAMP_FREQ_176_4KHZ>>16)&0xff),((SAMP_FREQ_176_4KHZ>>24)&0xff),
	0,0,0,0,
#endif

#if (SAMP_FREQ_192_0KHZ_EN == 1)	
	(SAMP_FREQ_192_0KHZ&0xff),((SAMP_FREQ_192_0KHZ>>8)&0xff),((SAMP_FREQ_192_0KHZ>>16)&0xff),((SAMP_FREQ_192_0KHZ>>24)&0xff),
	(SAMP_FREQ_192_0KHZ&0xff),((SAMP_FREQ_192_0KHZ>>8)&0xff),((SAMP_FREQ_192_0KHZ>>16)&0xff),((SAMP_FREQ_192_0KHZ>>24)&0xff),
	0,0,0,0,
#endif	

#if (SAMP_FREQ_44_1KHZ_EN == 1)		
	(SAMP_FREQ_44_1KHZ&0xff),((SAMP_FREQ_44_1KHZ>>8)&0xff),((SAMP_FREQ_44_1KHZ>>16)&0xff),((SAMP_FREQ_44_1KHZ>>24)&0xff),
	(SAMP_FREQ_44_1KHZ&0xff),((SAMP_FREQ_44_1KHZ>>8)&0xff),((SAMP_FREQ_44_1KHZ>>16)&0xff),((SAMP_FREQ_44_1KHZ>>24)&0xff),
	0,0,0,0,
#endif	

#if (SAMP_FREQ_48_0KHZ_EN == 1)	
	(SAMP_FREQ_48_0KHZ&0xff),((SAMP_FREQ_48_0KHZ>>8)&0xff),((SAMP_FREQ_48_0KHZ>>16)&0xff),((SAMP_FREQ_48_0KHZ>>24)&0xff),
	(SAMP_FREQ_48_0KHZ&0xff),((SAMP_FREQ_48_0KHZ>>8)&0xff),((SAMP_FREQ_48_0KHZ>>16)&0xff),((SAMP_FREQ_48_0KHZ>>24)&0xff),
	0,0,0,0,
#endif		

#if (SAMP_FREQ_88_2KHZ_EN == 1)	
	(SAMP_FREQ_88_2KHZ&0xff),((SAMP_FREQ_88_2KHZ>>8)&0xff),((SAMP_FREQ_88_2KHZ>>16)&0xff),((SAMP_FREQ_88_2KHZ>>24)&0xff),
	(SAMP_FREQ_88_2KHZ&0xff),((SAMP_FREQ_88_2KHZ>>8)&0xff),((SAMP_FREQ_88_2KHZ>>16)&0xff),((SAMP_FREQ_88_2KHZ>>24)&0xff),
	0,0,0,0,
#endif	

#if (SAMP_FREQ_96_0KHZ_EN == 1)	
	(SAMP_FREQ_96_0KHZ&0xff),((SAMP_FREQ_96_0KHZ>>8)&0xff),((SAMP_FREQ_96_0KHZ>>16)&0xff),((SAMP_FREQ_96_0KHZ>>24)&0xff),
	(SAMP_FREQ_96_0KHZ&0xff),((SAMP_FREQ_96_0KHZ>>8)&0xff),((SAMP_FREQ_96_0KHZ>>16)&0xff),((SAMP_FREQ_96_0KHZ>>24)&0xff),
	0,0,0,0
#endif	
};

const uint8_t FrameDataNum_44_1k[2][16]={
	{ 5,6,5,6,5,6,5,6,  5,6,5,6,5,6,5,6 },
	{ 5,6,5,6,5,6,5,6,  5,6,5,6,5,6,6,6 },
};

const uint8_t FrameDataNum_48k[]={
	6
};
const uint8_t FrameDataNum_88_2k[]={
	11,11,11,11,	11,11,11,11,
	11,11,11,11,	11,11,11,11,
	11,11,11,11,	11,11,11,11,
	11,11,11,11,	11,11,11,11,
	11,11,11,11,	11,11,11,12,
};
const uint8_t FrameDataNum_96k[]={
	12
};
const uint8_t FrameDataNum_176_4k[]={
	22,22,	22,22,
	22,22,	22,22,
	22,22,	22,22,
	22,22,	22,22,
	22,22,	22,23,
};
const uint8_t FrameDataNum_192k[]={
	24
};

int16_t PlayVolumeMast_t=0, PlayVolumeL_t=0, PlayVolumeR_t=0;
int16_t RecVolumeMast_t=0, RecVolumeL_t=0, RecVolumeR_t=0;

AudioControl_t AudioControl;
uint32_t RangeLayout[52];
volatile uint8_t Vol_Adj_Flag = 0;

#if (defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U))
void USB_OTG1_IRQHandler(void)
{
    USB_DeviceEhciIsrFunction(AudioControl.deviceHandle);
}
#endif
#if (defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U))
void USB_OTG2_IRQHandler(void)
{
    USB_DeviceEhciIsrFunction(AudioControl.deviceHandle);
}
#endif

void USB_DeviceClockInit(void)
{
#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
    usb_phy_config_struct_t phyConfig = {
        BOARD_USB_PHY_D_CAL, 
		BOARD_USB_PHY_TXCAL45DP, 
		BOARD_USB_PHY_TXCAL45DM,
    };
#endif
#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
    if (CONTROLLER_ID == kUSB_ControllerEhci0)
    {
        CLOCK_EnableUsbhs0PhyPllClock(kCLOCK_Usbphy480M, 480000000U);
        CLOCK_EnableUsbhs0Clock(kCLOCK_Usb480M, 480000000U);
    }
    else
    {
        CLOCK_EnableUsbhs1PhyPllClock(kCLOCK_Usbphy480M, 480000000U);
        CLOCK_EnableUsbhs1Clock(kCLOCK_Usb480M, 480000000U);
    }
    USB_EhciPhyInit(CONTROLLER_ID, BOARD_XTAL0_CLK_HZ, &phyConfig);
#endif
}

void USB_DeviceIsrEnable(void)
{
    uint8_t irqNumber;
#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
    uint8_t usbDeviceEhciIrq[] = USBHS_IRQS;
    irqNumber = usbDeviceEhciIrq[CONTROLLER_ID - kUSB_ControllerEhci0];
#endif
#if defined(__GIC_PRIO_BITS)
    GIC_SetPriority((IRQn_Type)irqNumber, USB_DEVICE_INTERRUPT_PRIORITY);
#else
    NVIC_SetPriority((IRQn_Type)irqNumber, NVIC_EncodePriority(__NVIC_GetPriorityGrouping(), 0, 0));
#endif
    EnableIRQ((IRQn_Type)irqNumber);
}

#if USB_DEVICE_CONFIG_USE_TASK
void USB_DeviceTaskFn(void *deviceHandle)
{
#if defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)
    USB_DeviceEhciTaskFunction(deviceHandle);
#endif
}
#endif

float Uint16Tofloat(uint16_t val)
{
	uint8_t symbol = ((val>>15)&0x0001);
	if(symbol == 1)
	{
		val = ~val;
		val += 1;
		val |= 0x8000;
	}
	uint8_t dot = val&0x00ff;
	uint8_t uns = ((val>>8)&0x007f);	

	return (symbol==1)?(0-((((float)dot)*0.00390625f)+((float)uns))):(((float)dot)*0.00390625f)+((float)uns);
}
#include <math.h>
float dBToAv_Fun(float dB)
{
	return powf(10.f, dB/20.f);
}

static uint8_t ClockValidControl = 1;
static usb_status_t AUDIO_REQ_GetClass(usb_device_handle handle,
									   usb_setup_struct_t *setup,
									   uint32_t *length,
									   uint8_t **buffer)
{
	usb_status_t error = kStatus_USB_Success;
	uint8_t *wInx = (uint8_t *)RangeLayout;
	if(((setup->wIndex&0xff) >= USB_AUDIO_CONTROL_INIER)||(setup->bmRequestType&0x03)==0x02)
	{
		if(setup->bRequest==CUR)
		{
			if((setup->bmRequestType&0x03)==0x02)
			{
				error = kStatus_USB_InvalidRequest;
			}
			else if((setup->bmRequestType&0x03)==0x01)
			{
				if(((setup->wIndex>>8)&0xff)==9)
				{
					if((setup->wValue>>8)==FU_MUTE_CONTROL)
					{
						if((setup->wValue&0xff)==0)
						{
							*buffer = (uint8_t *)&AudioControl.RecMuteMast;
							*length = sizeof(AudioControl.RecMuteMast);
						}
						else if((setup->wValue&0xff)==1)
						{
							*buffer = (uint8_t *)&AudioControl.RecMuteL;
							*length = sizeof(AudioControl.RecMuteL);
						}
						else if((setup->wValue&0xff)==2)
						{
							*buffer = (uint8_t *)&AudioControl.RecMuteR;
							*length = sizeof(AudioControl.RecMuteR);
						}
						else 
							error = kStatus_USB_InvalidRequest;
					}
					else if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
						if((setup->wValue&0xff)==0)
						{
							*buffer = (uint8_t *)&AudioControl.RecVolumeMast;
							*length = sizeof(AudioControl.RecVolumeMast);
						}
						else if((setup->wValue&0xff)==1)
						{
							*buffer = (uint8_t *)&AudioControl.RecVolumeL;
							*length = sizeof(AudioControl.RecVolumeL);
						}
						else if((setup->wValue&0xff)==2)
						{
							*buffer = (uint8_t *)&AudioControl.RecVolumeR;
							*length = sizeof(AudioControl.RecVolumeR);
						}
						else 
							error = kStatus_USB_InvalidRequest;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)==12)
				{
					if((setup->wValue>>8)==FU_MUTE_CONTROL)
					{
						if((setup->wValue&0xff)==0)
						{
							*buffer = (uint8_t *)&AudioControl.PlayMuteMast;
							*length = sizeof(AudioControl.PlayMuteMast);
						}
						else if((setup->wValue&0xff)==1)
						{
							*buffer = (uint8_t *)&AudioControl.PlayMuteL;
							*length = sizeof(AudioControl.PlayMuteL);
						}
						else if((setup->wValue&0xff)==2)
						{
							*buffer = (uint8_t *)&AudioControl.PlayMuteR;
							*length = sizeof(AudioControl.PlayMuteR);
						}
						else
							error = kStatus_USB_InvalidRequest;
					}
					else if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
						if((setup->wValue&0xff)==0)
						{
							*buffer = (uint8_t *)&AudioControl.PlayVolumeMast;
							*length = sizeof(AudioControl.PlayVolumeMast);
						}
						else if((setup->wValue&0xff)==1)
						{
							*buffer = (uint8_t *)&AudioControl.PlayVolumeL;
							*length = sizeof(AudioControl.PlayVolumeL);
						}
						else if((setup->wValue&0xff)==2)
						{
							*buffer = (uint8_t *)&AudioControl.PlayVolumeR;
							*length = sizeof(AudioControl.PlayVolumeR);
						}
						else
							error = kStatus_USB_InvalidRequest;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)>=0x11)
				{
					if((setup->wValue>>8)==CS_CLOCK_VALID_CONTROL)
					{
						*buffer = &ClockValidControl;
						*length = setup->wLength;
					}
					else if((setup->wValue>>8)==CS_SAM_FREQ_CONTROL)
					{
						*buffer = (uint8_t *)(&AudioControl.SampleFreq);
						*length = setup->wLength;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else
					error = kStatus_USB_InvalidRequest;
			}
		}
		else if(setup->bRequest==RANGE)
		{
			if((setup->bmRequestType&0x03)==0x02)
			{
				error = kStatus_USB_InvalidRequest;
			}
			else if((setup->bmRequestType&0x03)==0x01)
			{
				if(((setup->wIndex>>8)&0xff)==9)
				{
					if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
						((range_layout2*)wInx)->wNumSubRanges = 1;
						((range_layout2*)wInx)->wMIN = AudioControl.RecMinVolume;
						((range_layout2*)wInx)->wMAX = AudioControl.RecMaxVolume;
						((range_layout2*)wInx)->wRES = AudioControl.RecResVolume;

						*buffer = (uint8_t *)(wInx);
						*length = setup->wLength;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)==12)
				{
					if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
						((range_layout2*)wInx)->wNumSubRanges = 1;
						((range_layout2*)wInx)->wMIN = AudioControl.PlayMinVolume;
						((range_layout2*)wInx)->wMAX = AudioControl.PlayMaxVolume;
						((range_layout2*)wInx)->wRES = AudioControl.PlayResVolume;

						*buffer = (uint8_t *)(wInx);
						*length = setup->wLength;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)>=0x11)
				{
					*buffer = (uint8_t *)(&SampleFreqLayout3Tab[((setup->wIndex>>8)&0xff)-0x10-1]);
					*length = setup->wLength;
				}
				else
					error = kStatus_USB_InvalidRequest;
			}
			else
				error = kStatus_USB_InvalidRequest;
		}
		else
			error = kStatus_USB_InvalidRequest;
	}
	else
		error = kStatus_USB_InvalidRequest;

	return error;
}

static usb_status_t  AUDIO_REQ_SetClass(usb_device_handle handle,
									   usb_setup_struct_t *setup,
									   uint32_t *length,
									   uint8_t **buffer)
{
    usb_status_t error = kStatus_USB_Success;
	uint8_t *wInx = *buffer;
	if(((setup->wIndex&0xff) >= USB_AUDIO_CONTROL_INIER)||(setup->bmRequestType&0x03)==0x02)
	{
		if(setup->bRequest==CUR)
		{
			if((setup->bmRequestType&0x03)==0x02)
			{
				error = kStatus_USB_InvalidRequest;
			}
			else if((setup->bmRequestType&0x03)==0x01)
			{
				if(((setup->wIndex>>8)&0xff)==9)
				{
					if((setup->wValue>>8)==FU_MUTE_CONTROL)
					{
                        Vol_Adj_Flag = 1;
						if((setup->wValue&0xff)==0)
							AudioControl.RecMuteMast = wInx[0];
						else if((setup->wValue&0xff)==1)
							AudioControl.RecMuteL = wInx[0];
						else if((setup->wValue&0xff)==2)
							AudioControl.RecMuteR = wInx[0];
						else
							error = kStatus_USB_InvalidRequest;
					}
					else if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
                        Vol_Adj_Flag = 1;
						if((setup->wValue&0xff)==0)
							AudioControl.RecVolumeMast = wInx[0]|(wInx[1]<<8);
						else if((setup->wValue&0xff)==1)
							AudioControl.RecVolumeL = wInx[0]|(wInx[1]<<8);
						else if((setup->wValue&0xff)==2)
							AudioControl.RecVolumeR = wInx[0]|(wInx[1]<<8);
						else
							error = kStatus_USB_InvalidRequest;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)==12)
				{
					if((setup->wValue>>8)==FU_MUTE_CONTROL)
					{
                        Vol_Adj_Flag = 1;
						if((setup->wValue&0xff)==0)
							AudioControl.PlayMuteMast = wInx[0];
						else if((setup->wValue&0xff)==1)
							AudioControl.PlayMuteL = wInx[0];
						else if((setup->wValue&0xff)==2)
							AudioControl.PlayMuteR = wInx[0];
						else
							error = kStatus_USB_InvalidRequest;
					}
					else if((setup->wValue>>8)==FU_VOLUME_CONTROL)
					{
                        Vol_Adj_Flag = 1;
						if((setup->wValue&0xff)==0)
							AudioControl.PlayVolumeMast = wInx[0]|(wInx[1]<<8);
						else if((setup->wValue&0xff)==1)
							AudioControl.PlayVolumeL = wInx[0]|(wInx[1]<<8);
						else if((setup->wValue&0xff)==2)
							AudioControl.PlayVolumeR = wInx[0]|(wInx[1]<<8);
						else
							error = kStatus_USB_InvalidRequest;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)>=0x11)
				{
					uint32_t temp = (wInx[0]) | (wInx[1]<<8) | (wInx[2]<<16) | (wInx[3]<<24);
					if(temp != AudioControl.SampleFreq)
					{
						AudioControl.SampleFreq = temp;
					}
				}
				else
					error = kStatus_USB_InvalidRequest;
			}
		}
		else if(setup->bRequest==RANGE)
		{
			if((setup->bmRequestType&0x03)==0x02)
			{
				error = kStatus_USB_InvalidRequest;
			}
			else if((setup->bmRequestType&0x03)==0x01)
			{
				if(((setup->wIndex>>8)&0xff)==9)
				{
					if(((range_layout2*)wInx)->wNumSubRanges==1)
					{
						AudioControl.RecMinVolume = ((range_layout2*)wInx)->wMIN;
						AudioControl.RecMaxVolume = ((range_layout2*)wInx)->wMAX;
						AudioControl.RecResVolume = ((range_layout2*)wInx)->wRES;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)==12)
				{
					if(((range_layout2*)wInx)->wNumSubRanges==1)
					{
						AudioControl.PlayMinVolume = ((range_layout2*)wInx)->wMIN;
						AudioControl.PlayMaxVolume = ((range_layout2*)wInx)->wMAX;
						AudioControl.PlayResVolume = ((range_layout2*)wInx)->wRES;
					}
					else
						error = kStatus_USB_InvalidRequest;
				}
				else if(((setup->wIndex>>8)&0xff)>=0x11)
				{
					error = kStatus_USB_InvalidRequest;
				}
				else
					error = kStatus_USB_InvalidRequest;
			}
			else
				error = kStatus_USB_InvalidRequest;
		}
		else
			error = kStatus_USB_InvalidRequest;
	}
	else
		error = kStatus_USB_InvalidRequest;

    return error;
}

usb_status_t USB_DeviceProcessClassRequest(usb_device_handle handle,
                                           usb_setup_struct_t *setup,
                                           uint32_t *length,
                                           uint8_t **buffer)
{
    usb_status_t error = kStatus_USB_InvalidRequest;

        switch(setup->bmRequestType>>7)
        {
			case 0:
				error = AUDIO_REQ_SetClass(handle, setup, length, buffer);
				break;
			case 1:
				error = AUDIO_REQ_GetClass(handle, setup, length, buffer);
				break;
			default:
				error = kStatus_USB_InvalidRequest;
        }

    return error;
}

usb_status_t USB_DeviceGetSetupBuffer(usb_device_handle handle, usb_setup_struct_t **setupBuffer)
{
    static uint32_t audioSpeakerSetup[2];
    if (NULL == setupBuffer)
    {
        return kStatus_USB_InvalidParameter;
    }
    *setupBuffer = (usb_setup_struct_t *)&audioSpeakerSetup;
    return kStatus_USB_Success;
}

usb_status_t USB_DeviceGetClassReceiveBuffer(usb_device_handle handle,
                                             usb_setup_struct_t *setup,
                                             uint32_t *length,
                                             uint8_t **buffer)
{
    static uint8_t setupOut[8];
    if ((NULL == buffer) || ((*length) > sizeof(setupOut)))
    {
        return kStatus_USB_InvalidRequest;
    }
    *buffer = setupOut;
    return kStatus_USB_Success;
}

usb_status_t USB_DeviceConfigureRemoteWakeup(usb_device_handle handle, uint8_t enable)
{
    return kStatus_USB_InvalidRequest;
}

usb_status_t USB_DeviceConfigureEndpointStatus(usb_device_handle handle, uint8_t ep, uint8_t status)
{
    if (status)
    {
        if (((AUDIO_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceStallEndpoint(handle, ep);
        }
        else if (((AUDIO_CONTROL_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceStallEndpoint(handle, ep);
        }
		else if (((AUDIO_OUT_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceStallEndpoint(handle, ep);
        }
		else if (((MIDI_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceStallEndpoint(handle, ep);
        }
        else
        {
        }
    }
    else
    {
        if (((AUDIO_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceUnstallEndpoint(handle, ep);
        }
        else if (((AUDIO_CONTROL_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceUnstallEndpoint(handle, ep);
        }
		else if (((AUDIO_OUT_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceUnstallEndpoint(handle, ep);
        }
		else if (((MIDI_IN_EP&0x7F) == (ep & USB_ENDPOINT_NUMBER_MASK)) && (ep & 0x80))
        {
            return USB_DeviceStallEndpoint(handle, ep);
        }
        else
        {
        }
    }
    return kStatus_USB_InvalidRequest;
}

static uint16_t rec_Pack=0;

uint32_t USBAudioDataLen(uint32_t SamplingFrequency, uint8_t rateAdjust)
{
	uint32_t Cnt;

	switch(SamplingFrequency)
	{
		case SAMP_FREQ_44_1KHZ:
			Cnt = FrameDataNum_44_1k[rateAdjust][rec_Pack];
			rec_Pack++;
			if(rec_Pack>=16)
				rec_Pack = 0;
			break;
		case SAMP_FREQ_48_0KHZ:
			Cnt = FrameDataNum_48k[rec_Pack];
			rec_Pack++;
			if(rec_Pack>=sizeof(FrameDataNum_48k))
				rec_Pack = 0;
			break;
		case SAMP_FREQ_88_2KHZ:
			Cnt = FrameDataNum_88_2k[rec_Pack];
			rec_Pack++;
			if(rec_Pack>=sizeof(FrameDataNum_88_2k))
				rec_Pack = 0;
			break;
		case SAMP_FREQ_96_0KHZ:
			Cnt = FrameDataNum_96k[rec_Pack];
			rec_Pack++;
			if(rec_Pack>=sizeof(FrameDataNum_96k))
				rec_Pack = 0;
			break;
		case SAMP_FREQ_176_4KHZ:
			Cnt = FrameDataNum_176_4k[rec_Pack];
			rec_Pack++;
			if(rec_Pack>=sizeof(FrameDataNum_176_4k))
				rec_Pack = 0;
			break;
		case SAMP_FREQ_192_0KHZ:
			Cnt = FrameDataNum_192k[rec_Pack];
			rec_Pack++;
			if(rec_Pack>=sizeof(FrameDataNum_192k))
				rec_Pack = 0;
			break;
		default:
			Cnt = FrameDataNum_44_1k[rateAdjust][rec_Pack];
			rec_Pack++;
			if(rec_Pack>=16)
				rec_Pack = 0;
	}

	return (Cnt);
}

#include "time.h"
float SampFreqwen1 = 0;
uint32_t ActualLen;
uint32_t PlayOUT_Callback_Cun=0;
uint32_t FeedBackIN_Callback_Cun=0;
usb_status_t USB_PlayOUT_Callback(usb_device_handle deviceHandle,
								   usb_device_endpoint_callback_message_struct_t *event,
								   void *arg)
{
    usb_status_t error = kStatus_USB_InvalidRequest;
    usb_device_endpoint_callback_message_struct_t *ep_cb_param;
    ep_cb_param = (usb_device_endpoint_callback_message_struct_t *)event;

    if ((AudioControl.SetConfiguration) && (ep_cb_param->length != (USB_UNINITIALIZED_VAL_32)))
    {
		if(AudioInitState)
		{
			if(AudioControl.PlayAlternativeSetting == 1)
			{
				for(int i=0;i<((ep_cb_param->length/2)/2);i++)
				{
					audioPlayPacket_Temp[i*2+0] = \
						(int32_t)(((int32_t)(((int16_t *)audioPlayPacket)[i*2+0]))<<8);

					audioPlayPacket_Temp[i*2+1] = \
						(int32_t)(((int32_t)(((int16_t *)audioPlayPacket)[i*2+1]))<<8);
				}
			}
			else if(AudioControl.PlayAlternativeSetting == 2)
			{
				for(int i=0;i<((ep_cb_param->length/4)/2);i++)
				{
					audioPlayPacket_Temp[i*2] = (int32_t)(((int32_t)(audioPlayPacket[i*2]))>>8);
					audioPlayPacket_Temp[i*2+1] = (int32_t)(((int32_t)(audioPlayPacket[i*2+1]))>>8);
				}
			}

            WritePlayData(&audioPlayPacket_Temp[0], 
                        (AudioControl.PlayAlternativeSetting == 1)?\
                            ((ep_cb_param->length/2)/2):\
                            ((ep_cb_param->length/4)/2), 
                            AudioControl.SampleFreq);
		}
		else
		{
			for(int i=0;i<((ep_cb_param->length/4)/2);i++)
			{
				audioPlayPacket_Temp[i*2+0] = 0;
				audioPlayPacket_Temp[i*2+1] = 0;
			}		
		}

		PlayOUT_Callback_Cun++;

        error = USB_DeviceRecvRequest(deviceHandle, 
									  (AUDIO_OUT_EP&0x7F),
									  (uint8_t *)&audioPlayPacket[0],
                                      AUDIO_STREAM_OUT_PACKET);
    }
    return error;
}

#include "signal.h"
usb_status_t USB_RecIN_Callback(usb_device_handle deviceHandle,
							   usb_device_endpoint_callback_message_struct_t *event,
							   void *arg)
{
    static uint8_t RateAdjust = 0;
	uint32_t SamplingCun,ActualLen;
	usb_status_t error = kStatus_USB_InvalidRequest;

    usb_device_endpoint_callback_message_struct_t *ep_cb_param;
    ep_cb_param = (usb_device_endpoint_callback_message_struct_t *)event;

    if ((AudioControl.SetConfiguration) && (ep_cb_param->length != (USB_UNINITIALIZED_VAL_32)))
    {
		SamplingCun = USBAudioDataLen(AudioControl.SampleFreq, RateAdjust);

		if(AudioInitState)
		{
			ReadRecData(audioRecPacket_Temp, &ActualLen, SamplingCun, AudioControl.SampleFreq, &RateAdjust);
			if(ActualLen<SamplingCun)
			{
				uint32_t i;
				for(i=ActualLen;i<(SamplingCun);i++)
				{
					audioRecPacket_Temp[i*2+0] = 0;			
					audioRecPacket_Temp[i*2+1] = 0;
				}
			}
		}
		else
		{
			ActualLen = SamplingCun;
			for(int i=0;i<ActualLen;i++)
			{
				audioRecPacket_Temp[i*2+0] = 0;
				audioRecPacket_Temp[i*2+1] = 0;
			}
		}

		if(AudioControl.RecAlternativeSetting == 1)
		{
			for(int i=0;i<ActualLen;i++)
			{
				(((int16_t *)audioRecPacket)[i*2+0]) = \
					(int16_t)(((int32_t)audioRecPacket_Temp[i*2+0])>>8);

				(((int16_t *)audioRecPacket)[i*2+1]) = \
					(int16_t)(((int32_t)audioRecPacket_Temp[i*2+1])>>8);
			}
		}
		else if(AudioControl.RecAlternativeSetting == 2)
		{
			for(int i=0;i<ActualLen;i++)
			{
				audioRecPacket[i*2+0] = (int32_t)(audioRecPacket_Temp[i*2+0]<<8);
				audioRecPacket[i*2+1] = (int32_t)(audioRecPacket_Temp[i*2+1]<<8);
			}
		}

		if(AudioControl.RecAlternativeSetting == 1)
		{
			error = USB_DeviceSendRequest(deviceHandle, 
										  (AUDIO_IN_EP&0x7F), 
										  (uint8_t *)&audioRecPacket[0],
										  ActualLen*2*2);
		}
		else
		{
			error = USB_DeviceSendRequest(deviceHandle, 
										  (AUDIO_IN_EP&0x7F), 
										  (uint8_t *)&audioRecPacket[0],
										  ActualLen*2*4);
		}

		int16_t Volume = Uint16Tofloat(AudioControl.RecVolumeMast);
		Volume = 127 + Volume;
		if(AudioControl.RecVolumeMastCurrent < Volume)
			AudioControl.RecVolumeMastCurrent++;
		if(AudioControl.RecVolumeMastCurrent > Volume)
			AudioControl.RecVolumeMastCurrent--;

		Volume = Uint16Tofloat(AudioControl.RecVolumeL);
		Volume = 127 + Volume;
		if(AudioControl.RecVolumeLCurrent < Volume)
			AudioControl.RecVolumeLCurrent++;
		if(AudioControl.RecVolumeLCurrent > Volume)
			AudioControl.RecVolumeLCurrent--;

		Volume = Uint16Tofloat(AudioControl.RecVolumeR);
		Volume = 127 + Volume;
		if(AudioControl.RecVolumeRCurrent < Volume)
			AudioControl.RecVolumeRCurrent++;
		if(AudioControl.RecVolumeRCurrent > Volume)
			AudioControl.RecVolumeRCurrent--;
	}

	return error;
}

usb_status_t PlayOUT_EPInit(usb_device_handle handle)
{
	usb_status_t error = kStatus_USB_InvalidRequest;

	usb_device_endpoint_init_struct_t epInitStruct;
	usb_device_endpoint_callback_struct_t epCallback;

	epCallback.callbackFn = USB_PlayOUT_Callback;
	epCallback.callbackParam = handle;

	epInitStruct.zlt = 0U;
	epInitStruct.transferType = USB_ENDPOINT_ISOCHRONOUS;
	epInitStruct.endpointAddress = (AUDIO_OUT_EP&0x7F) |
								   (USB_OUT << USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT);

	epInitStruct.maxPacketSize = AUDIO_STREAM_OUT_PACKET;

	USB_DeviceInitEndpoint(AudioControl.deviceHandle, 
						   &epInitStruct, 
						   &epCallback);

	error = USB_DeviceRecvRequest(AudioControl.deviceHandle,
								  (AUDIO_OUT_EP&0x7F), 
								  (uint8_t *)&audioPlayPacket[0],
								  AUDIO_STREAM_OUT_PACKET);

	return error;
}

usb_status_t RecIN_EPInit(usb_device_handle handle)
{
	uint32_t SamplingCun;
	usb_status_t error = kStatus_USB_InvalidRequest;

	usb_device_endpoint_init_struct_t epInitStruct;
	usb_device_endpoint_callback_struct_t epCallback;

	epCallback.callbackFn = USB_RecIN_Callback;
	epCallback.callbackParam = handle;

	epInitStruct.zlt = 0U;
	epInitStruct.transferType = USB_ENDPOINT_ISOCHRONOUS;
	epInitStruct.endpointAddress = (AUDIO_IN_EP&0x7F) |
								   (USB_IN << USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT);

	epInitStruct.maxPacketSize = AUDIO_STREAM_IN_PACKET;

	USB_DeviceInitEndpoint(AudioControl.deviceHandle, 
						   &epInitStruct, 
						   &epCallback);

	SamplingCun = USBAudioDataLen(AudioControl.SampleFreq, 0);
	for(int i=0;i<SamplingCun;i++)
		audioRecPacket[i] = 0;

	error = USB_DeviceSendRequest(AudioControl.deviceHandle,
								  (AUDIO_IN_EP&0x7F), 
								  (uint8_t *)&audioRecPacket[0],
								  SamplingCun*2*4);

	return error;
}

uint8_t USB_MIDI_IN_Send(uint8_t *data, uint32_t len)
{
	usb_status_t error = kStatus_USB_Success;

    error = USB_DeviceSendRequest(AudioControl.deviceHandle,
								  (MIDI_IN_EP&0x7F), 
								  (uint8_t *)data,
								  len);

	return error;
}

usb_status_t USB_MIDI_IN_Callback(usb_device_handle deviceHandle,
								   usb_device_endpoint_callback_message_struct_t *event,
								   void *arg)
{
	usb_status_t error = kStatus_USB_Success;

    usb_device_endpoint_callback_message_struct_t *ep_cb_param;
    ep_cb_param = (usb_device_endpoint_callback_message_struct_t *)event;

    if ((AudioControl.SetConfiguration) && (ep_cb_param->length != (USB_UNINITIALIZED_VAL_32)))
    {
        USBMIDI_StateIde();
    }

	return error;
}
usb_status_t USB_MIDI_OUT_Callback(usb_device_handle deviceHandle,
								   usb_device_endpoint_callback_message_struct_t *event,
								   void *arg)
{
    usb_status_t error = kStatus_USB_InvalidRequest;
    usb_device_endpoint_callback_message_struct_t *ep_cb_param;
    ep_cb_param = (usb_device_endpoint_callback_message_struct_t *)event;

    if ((AudioControl.SetConfiguration) && (ep_cb_param->length != (USB_UNINITIALIZED_VAL_32)))
    {
        error = USB_DeviceRecvRequest(deviceHandle, 
									  (MIDI_OUT_EP&0x7F),
									  (uint8_t *)&USB_MIDIBuff_OUT[0],
                                      AUDIO_MIDI_OUT_PACKET);

        USBMIDI_Decode((uint8_t *)&USB_MIDIBuff_OUT[0], ep_cb_param->length);  
    }
    return error;
}

usb_status_t MIDI_IN_EPInit(usb_device_handle handle)
{
	usb_status_t error = kStatus_USB_InvalidRequest;

	usb_device_endpoint_init_struct_t epInitStruct;
	usb_device_endpoint_callback_struct_t epCallback;

	epCallback.callbackFn = USB_MIDI_IN_Callback;
	epCallback.callbackParam = handle;

	epInitStruct.zlt = 0U;
	epInitStruct.transferType = USB_ENDPOINT_BULK;
	epInitStruct.endpointAddress = (MIDI_IN_EP&0x7F) |
								   (USB_IN << USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT);

	epInitStruct.maxPacketSize = AUDIO_MIDI_IN_PACKET;

	USB_DeviceInitEndpoint(AudioControl.deviceHandle, 
						   &epInitStruct, 
						   &epCallback);

	return error;
}

usb_status_t MIDI_OUT_EPInit(usb_device_handle handle)
{
	usb_status_t error = kStatus_USB_InvalidRequest;

	usb_device_endpoint_init_struct_t epInitStruct;
	usb_device_endpoint_callback_struct_t epCallback;

	epCallback.callbackFn = USB_MIDI_OUT_Callback;
	epCallback.callbackParam = handle;

	epInitStruct.zlt = 0U;
	epInitStruct.transferType = USB_ENDPOINT_BULK;
	epInitStruct.endpointAddress = (MIDI_OUT_EP&0x7F) |
								   (USB_OUT << USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT);

	epInitStruct.maxPacketSize = AUDIO_MIDI_OUT_PACKET;

	USB_DeviceInitEndpoint(AudioControl.deviceHandle, 
						   &epInitStruct, 
						   &epCallback);

	error = USB_DeviceRecvRequest(handle, 
								  (MIDI_OUT_EP&0x7F),
								  (uint8_t *)&USB_MIDIBuff_OUT[0],
								  AUDIO_MIDI_OUT_PACKET);

	return error;
}

void USB_DeviceAudioSpeakerStatusReset(void)
{
	AudioControl.SampleFreq = SAMP_FREQ_44_1KHZ;
	AudioControl.PlayAlternativeSetting=0;
	AudioControl.PlayMaxVolume=0;
	AudioControl.PlayMinVolume=0x8001;
	AudioControl.PlayResVolume=1;
	AudioControl.PlayVolumeMast=0;
	AudioControl.PlayVolumeL=0;
	AudioControl.PlayVolumeR=0;
	AudioControl.PlayMuteMast=0;
	AudioControl.PlayMuteL=0;
	AudioControl.PlayMuteR=0;

	AudioControl.RecAlternativeSetting=0;
	AudioControl.RecMaxVolume=0;
	AudioControl.RecMinVolume=0x8001;
	AudioControl.RecResVolume=1;
	AudioControl.RecVolumeMast=0;
	AudioControl.RecVolumeL=0;
	AudioControl.RecVolumeR=0;
	AudioControl.RecMuteMast=0;
	AudioControl.RecMuteL=0;
	AudioControl.RecMuteR=0;

	for(int i=0;i<(AUDIO_STREAM_IN_PACKET*2);i++)
	{
		audioPlayPacket[i]=0;
		audioRecPacket[i]=0;
	}  

	PlayVolumeMast_t=0; PlayVolumeL_t=0; PlayVolumeR_t=0;
	RecVolumeMast_t=0; RecVolumeL_t=0; RecVolumeR_t=0;
}

usb_status_t USB_DeviceCallback(usb_device_handle handle, uint32_t event, void *param)
{
    usb_status_t error = kStatus_USB_Error;
    uint8_t *temp8 = (uint8_t *)param;

    switch (event)
    {
        case kUSB_DeviceEventBusReset:
        {
			USB_DeviceAudioSpeakerStatusReset();
            AudioControl.SetConfiguration = 0U;
            error = kStatus_USB_Success;
            USB_DeviceControlPipeInit(AudioControl.deviceHandle);

#if (defined(USB_DEVICE_CONFIG_EHCI) && (USB_DEVICE_CONFIG_EHCI > 0U)) || \
    (defined(USB_DEVICE_CONFIG_LPCIP3511HS) && (USB_DEVICE_CONFIG_LPCIP3511HS > 0U))
            if (kStatus_USB_Success == USB_DeviceGetStatus(AudioControl.deviceHandle, 
															kUSB_DeviceStatusSpeed,
                                                           &AudioControl.speed))
            {
            }
            if (USB_SPEED_HIGH == AudioControl.speed)
            {
            }
#endif
			USBMIDI_Init();
			MIDI_IN_EPInit(handle);
			MIDI_OUT_EPInit(handle);
        }
        break;
        case kUSB_DeviceEventSetConfiguration:
            if (USB_AUDIO_SPEAKER_CONFIGURE_INDEX == (*temp8))
            {
				SetHostConnectFlag(1);

                AudioControl.SetConfiguration = 1U;
                AudioControl.PlayAlternativeSetting = 0U;
				AudioControl.RecAlternativeSetting = 0U;

				error = kStatus_USB_Success;
            }
            break;
        case kUSB_DeviceEventSetInterface:
            if (AudioControl.SetConfiguration)
            {
				uint8_t interface = (*temp8) & 0xFF;
				uint8_t alternateSetting = g_UsbDeviceInterface[interface];

				if(interface == USB_AUDIO_PLAY_INTER)
				{
					PlayBuffInit();
					if(alternateSetting == 0)
					{
						USB_DeviceDeinitEndpoint(AudioControl.deviceHandle,
										 (AUDIO_OUT_EP&0x7F) | (USB_OUT << 7U));
					}
					else
					{
						PlayOUT_EPInit(handle);
					}
					AudioControl.PlayAlternativeSetting = alternateSetting;

					error = kStatus_USB_Success;
				}
				else if(interface == USB_AUDIO_REC_INTER)
				{
					rec_Pack=0;
					{
						if(alternateSetting == 0)
						{
							USB_DeviceDeinitEndpoint(AudioControl.deviceHandle,
											 (AUDIO_IN_EP&0x7F) | (USB_IN << 7U));					
						}
						else
						{
							RecBuffInit();
							RecIN_EPInit(handle);
						}
						AudioControl.RecAlternativeSetting = alternateSetting;
					}
					error = kStatus_USB_Success;
				}
				error = kStatus_USB_Success;
			}
			error = kStatus_USB_Success;
            break;
		case kUSB_DeviceEventDetach:
			PlayBuffInit();
			RecBuffInit();
			SetHostConnectFlag(0);
			break;
        default:
            break;
    }

    return error;
}

void USB_APPInit(void)
{
	usb_status_t error = kStatus_USB_Error;

    USB_DeviceClockInit();

#if (defined(FSL_FEATURE_SOC_SYSMPU_COUNT) && (FSL_FEATURE_SOC_SYSMPU_COUNT > 0U))
    SYSMPU_Enable(SYSMPU, 0);
#endif

	error = USB_DeviceInit(CONTROLLER_ID, USB_DeviceCallback, &AudioControl.deviceHandle);
    if (kStatus_USB_Success != error)
    {
        usb_echo("USB device failed\r\n");
        return;
    }
    else
    {
        usb_echo("USB device audio speaker demo\r\n");
    }

    USB_DeviceIsrEnable();

    USB_DeviceRun(AudioControl.deviceHandle);
}

void USB_Volume_GainCalculate(void)
{
	if(Vol_Adj_Flag == 1)
	{
			CalGain();
			Vol_Adj_Flag = 0;
	}
}
