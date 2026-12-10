/*
 * 提供 USB 音频与 MIDI 设备描述符，并处理配置、接口与总线速度切换。
 * Provides USB audio and MIDI descriptors and handles changes in configuration, interface and bus speed.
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

#include "usb_device_config.h"
#include "usb.h"
#include "usb_device.h"

#include "usb_device_audio.h"
#include "usb_device_descriptor.h"
#include "audio_speaker.h"
#include "config.h"
#define USB_VER     	              0x0100
#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define USBD_VID                     0x84EF
#define USBD_PID                     0x0080
#endif

extern usb_status_t USB_DeviceCallback(usb_device_handle deviceHandle, uint32_t event, void *param);

uint8_t g_UsbDeviceCurrentConfigure = 0U;
uint8_t g_UsbDeviceInterface[USBD_MAX_NUM_INTERFACES];

USB_DMA_INIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
uint8_t g_UsbDeviceDescriptor[] = {
    USB_DESCRIPTOR_LENGTH_DEVICE,
    USB_DESCRIPTOR_TYPE_DEVICE,
    USB_SHORT_GET_LOW(USB_DEVICE_SPECIFIC_BCD_VERSION),
    USB_SHORT_GET_HIGH(USB_DEVICE_SPECIFIC_BCD_VERSION),
    USB_DEVICE_CLASS,
    USB_DEVICE_SUBCLASS,
    USB_DEVICE_PROTOCOL,
    USB_CONTROL_MAX_PACKET_SIZE,
    USB_SHORT_GET_LOW(USBD_VID),
    USB_SHORT_GET_HIGH(USBD_VID),

    USB_SHORT_GET_LOW(USBD_PID),
    USB_SHORT_GET_HIGH(USBD_PID),

    USB_SHORT_GET_LOW(USB_DEVICE_DEMO_BCD_VERSION),
    USB_SHORT_GET_HIGH(USB_DEVICE_DEMO_BCD_VERSION),
    USBD_IDX_MFC_STR,
    USBD_IDX_PRODUCT_STR,
    USBD_IDX_SERIAL_STR,
    USB_DEVICE_CONFIGURATION_COUNT,
};

USB_DMA_INIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
uint8_t g_UsbDeviceConfigurationDescriptor[USB_CONFIG_DESC_SIZ] = {
	9,
	USB_DESCRIPTOR_TYPE_CONFIGURE,
	USB_CONFIG_DESC_SIZ&0xff,(USB_CONFIG_DESC_SIZ>>8)&0xff,
	USBD_MAX_NUM_INTERFACES,
	0x01,
	USBD_IDX_CONFIG_STR,
	0x80,
	0x20,

	8,
	USB_DESCRIPTOR_TYPE_INTERFACE_ASSOCIATION,
	0,
	3,
	AUDIO_DEVICE,
	INTERFACE_SUBCLASS_UNDEFINED,
	IP_VERSION_02_00,
	0,

    0x09,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_CONTROL_INIER,
    0x00,
    0x00,
    AUDIO_DEVICE,
    AUDIOCONTROL,
    IP_VERSION_02_00,
    USBD_IDX_INTERFACE_STR,

		0x09,
		CS_INTERFACE,
		HEADER,
		0x00, 0x02,
		IO_BOX,
		(0x6f), (0x00),
		0x00,

		0x08,
		CS_INTERFACE,
		CLOCK_SOURCE,
		0x11,
		0x03,
		0x07,
		0x00,
		0x00,

		17,
		CS_INTERFACE,
		INPUT_TERMINAL,
		0x0b,
		0x01, 0x01,
		0x00,
		0x11,
		#if 1
		0x04,
		#else
		0x02,
		#endif
		0x03, 0x00, 0x00, 0x00,
		0x00,
		0x00, 0x00,
		0x00,

		18,
		CS_INTERFACE,
		FEATURE_UNIT,
		0x0c,
		0x0b,
		0x0f,0x00,0x00,0x00,
		0x0f,0x00,0x00,0x00,
		0x0f,0x00,0x00,0x00,
		0x00,

		12,
		CS_INTERFACE,
		OUTPUT_TERMINAL,
		0x0d,
		0x01, 0x03,
		0x00,
		0x0c,
		0x11,
		0x00, 0x00,
		0x00,

		17,
		CS_INTERFACE,
		INPUT_TERMINAL,
		0x08,
		0x01, 0x02,
		0x00,
		0x11,
		0x02,
		0x03, 0x00, 0x00, 0x00,
		0x00,
		0x00, 0x00,
		0x00,

		18,
		CS_INTERFACE,
		FEATURE_UNIT,
		0x09,
		0x08,
		0x0F,0x00,0x00,0x00,
		0x0f,0x00,0x00,0x00,
		0x0f,0x00,0x00,0x00,
		0x00,

		12,
		CS_INTERFACE,
		OUTPUT_TERMINAL,
		0x0a,
		0x01, 0x01,
		0x00,
		0x09,
		0x11,
		0x00, 0x00,
		0x00,

    9,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_REC_INTER,
    0x00,
    0x00,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

    9,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_REC_INTER,
    0x01,
    0x01,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

		16,
		CS_INTERFACE,
		AS_GENERAL,
		0x0a,
		0x03,
		FORMAT_TYPE_I,
		0x01, 0x00, 0x00, 0x00,
		0x02,
		0x03, 0x00, 0x00, 0x00,
		0x00,

		6,
		CS_INTERFACE,
		FORMAT_TYPE,
		FORMAT_TYPE_I,
		0x02,
		0x10,

    7,
    USB_DESCRIPTOR_TYPE_ENDPOINT,
    AUDIO_IN_EP,
    #if 1
    0x25,
    #else
    0x25,
    #endif
	AUDIO_STREAM_IN_PACKET&0xff,((AUDIO_STREAM_IN_PACKET>>8)&0xff),
    0x01,
		8,
		CS_ENDPOINT,
		EP_GENERAL,
		0x00,
		0x00,
		0x00,
		0x00, 0x00,

    9,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_REC_INTER,
    0x02,
    0x01,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

		16,
		CS_INTERFACE,
		AS_GENERAL,
		0x0a,
		0x03,
		FORMAT_TYPE_I,
		0x01, 0x00, 0x00, 0x00,
		0x02,
		0x03, 0x00, 0x00, 0x00,
		0x00,

		6,
		CS_INTERFACE,
		FORMAT_TYPE,
		FORMAT_TYPE_I,
		0x04,
		0x18,

    7,
    USB_DESCRIPTOR_TYPE_ENDPOINT,
    AUDIO_IN_EP,
    #if 1
    0x25,
    #else
    0x25,
    #endif
    AUDIO_STREAM_IN_PACKET&0xff,((AUDIO_STREAM_IN_PACKET>>8)&0xff),
    0x01,
		8,
		CS_ENDPOINT,
		EP_GENERAL,
		0x00,
		0x00,
		0x00,
		0x00, 0x00,

    0x09,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_PLAY_INTER,
    0x00,
    0x00,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

    0x09,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_PLAY_INTER,
    0x01,
    0x01,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

		16,
		CS_INTERFACE,
		AS_GENERAL,
		0x0b,
		0x03,
		FORMAT_TYPE_I,
		0x01, 0x00, 0x00, 0x00,
		0x02,
		0x03, 0x00, 0x00, 0x00,
		0x00,

		6,
		CS_INTERFACE,
		FORMAT_TYPE,
		FORMAT_TYPE_I,
		0x02,
		0x10,

    7,
    USB_DESCRIPTOR_TYPE_ENDPOINT,
    AUDIO_OUT_EP,
    #if 1
    0x05,
    #else
    0x05,
    #endif
    AUDIO_STREAM_OUT_PACKET&0xff,((AUDIO_STREAM_OUT_PACKET>>8)&0xff),
    0x01,
		0x08,
		CS_ENDPOINT,
		EP_GENERAL,
		0x00,
		0x00,
		0x00,
		0x00, 0x00,

    0x09,
    USB_DESCRIPTOR_TYPE_INTERFACE,
    USB_AUDIO_PLAY_INTER,
    0x02,
    0x01,
    AUDIO_DEVICE,
    AUDIOSTREAMING,
    IP_VERSION_02_00,
    0x00,

		16,
		CS_INTERFACE,
		AS_GENERAL,
		0x0b,
		0x03,
		FORMAT_TYPE_I,
		0x01, 0x00, 0x00, 0x00,
		0x02,
		0x03, 0x00, 0x00, 0x00,
		0x00,

		6,
		CS_INTERFACE,
		FORMAT_TYPE,
		FORMAT_TYPE_I,
		0x04,
		0x18,

    7,
    USB_DESCRIPTOR_TYPE_ENDPOINT,
    AUDIO_OUT_EP,
    #if 1
    0x05,
    #else
    0x05,
    #endif    
    AUDIO_STREAM_OUT_PACKET&0xff,((AUDIO_STREAM_OUT_PACKET>>8)&0xff),
    0x01,
		0x08,
		CS_ENDPOINT,
		EP_GENERAL,
		0x00,
		0x00,
		0x00,
		0x00, 0x00,

	0x09,
	USB_DESCRIPTOR_TYPE_INTERFACE,
	USB_MIDI_FLOW_INIER,
	0x00,
	0x02,
	0x01,
	0x03,
	0x00,
	USBD_IDX_MIDI_INTERFACE_STR,
        0x07,
        0x24,
        0x01,
        0x00, 0x01,
        0x41, 0x00,
        0x06,
        0x24,
        0x02,
        0x01,
        0x01,
        0x00,
        0x06,
        0x24,
        0x02,
        0x02,
        0x02,
        0x00,
        0x09,
        0x24,
        0x03,
        0x01,
        0x09,
        0x01,
        0x02,
        0x01,
        0x00,
        0x09,
        0x24,
        0x03,
        0x02,
        0x0a,
        0x01,
        0x01,
        0x01,
        0x00,
	0x09,
	USB_DESCRIPTOR_TYPE_ENDPOINT,
	MIDI_IN_EP,
	0x02,
	(AUDIO_MIDI_IN_PACKET&0xff), ((AUDIO_MIDI_IN_PACKET>>8)&0xff),
	0x00,
	0x00,
	0x00,
        0x05,
        0x25,
        0x01,
        0x01,
        0x09,
	0x09,
	USB_DESCRIPTOR_TYPE_ENDPOINT,
	MIDI_OUT_EP,
	0x02,
	(AUDIO_MIDI_OUT_PACKET&0xff), ((AUDIO_MIDI_OUT_PACKET>>8)&0xff),
	0x00,
	0x00,
	0x00,
        0x05,
        0x25,
        0x01,
        0x01,
        0x01,
};

#define USBD_MAX_STR_DESC_SIZ                 0x100

USB_DMA_INIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
uint8_t USBD_StrDesc[USBD_MAX_STR_DESC_SIZ];

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define USBD_LANGID_STRING            	0x409
#define USBD_MANUFACTURER_STRING      	"HOTONE AUDIO"
#define USBD_PRODUCT_HS_STRING        	"Ampero Mini"
#define USBD_SERIAL_STRING				"8641647642716732864728641174"
#define USBD_CONFIGURATION_HS_STRING  	"Ampero Mini HS Config"
#define USBD_INTERFACE_HS_STRING      	"Ampero Mini Audio"
#define USBD_MIDI_STRING      			"Ampero Mini MIDI"
#endif

static uint8_t USBD_GetLen(uint8_t *buf)
{
    uint8_t  len = 0;

    while (*buf != '\0') 
    {
        len++;
        buf++;
    }

    return len;
}

void USBD_GetString(uint8_t *desc, uint8_t *unicode, uint16_t *len)
{
	uint8_t idx = 0;

	if (desc != NULL) 
	{
		*len =  USBD_GetLen(desc) * 2 + 2;    
		unicode[idx++] = *len;
		unicode[idx++] =  USB_DESCRIPTOR_TYPE_STRING;

		while (*desc != '\0') 
		{
			unicode[idx++] = *desc++;
			unicode[idx++] =  0x00;
		}
	} 
}

USB_DMA_INIT_DATA_ALIGN(USB_DATA_ALIGN_SIZE)
uint8_t USBD_LangIDDesc[] = {
    2U + 2U, USB_DESCRIPTOR_TYPE_STRING, 0x09U, 0x04U,
};

usb_status_t USB_DeviceGetDescriptor(usb_device_handle handle,
                                     usb_setup_struct_t *setup,
                                     uint32_t *length,
                                     uint8_t **buffer)
{
    uint8_t descriptorType = (uint8_t)((setup->wValue & 0xFF00U) >> 8U);
    uint8_t descriptorIndex = (uint8_t)((setup->wValue & 0x00FFU));
	uint16_t stringLength;
    usb_status_t ret = kStatus_USB_Success;
    if (USB_REQUEST_STANDARD_GET_DESCRIPTOR != setup->bRequest)
    {
        return kStatus_USB_InvalidRequest;
    }
    switch (descriptorType)
    {
        case USB_DESCRIPTOR_TYPE_STRING:
        {
			switch(descriptorIndex)
			{
				case USBD_IDX_LANGID_STR:
					*buffer = (uint8_t *)USBD_LangIDDesc;
					*length = sizeof(USBD_LangIDDesc);
					break;
				case USBD_IDX_MFC_STR:
					USBD_GetString((uint8_t *)USBD_MANUFACTURER_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				case USBD_IDX_PRODUCT_STR:
					USBD_GetString((uint8_t *)USBD_PRODUCT_HS_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				case USBD_IDX_SERIAL_STR:
					USBD_GetString((uint8_t *)USBD_SERIAL_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				case USBD_IDX_CONFIG_STR:
					USBD_GetString((uint8_t *)USBD_CONFIGURATION_HS_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				case USBD_IDX_INTERFACE_STR:
					USBD_GetString((uint8_t *)USBD_INTERFACE_HS_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				case USBD_IDX_MIDI_INTERFACE_STR:
					USBD_GetString((uint8_t *)USBD_MIDI_STRING, USBD_StrDesc, &stringLength);
					*buffer = (uint8_t *)USBD_StrDesc;
					*length = stringLength;
					break;
				default:
					ret = kStatus_USB_InvalidRequest;
			}
        }
        break;
        case USB_DESCRIPTOR_TYPE_DEVICE:
        {
            *buffer = g_UsbDeviceDescriptor;
            *length = USB_DESCRIPTOR_LENGTH_DEVICE;
        }
        break;
        case USB_DESCRIPTOR_TYPE_CONFIGURE:
        {
            *buffer = g_UsbDeviceConfigurationDescriptor;
            *length = USB_DESCRIPTOR_LENGTH_CONFIGURATION_ALL;
        }
        break;
        default:
            ret = kStatus_USB_InvalidRequest;
            break;
    }
    return ret;
}

usb_status_t USB_DeviceSetConfigure(usb_device_handle handle, uint8_t configure)
{
    if (!configure)
    {
        return kStatus_USB_Error;
    }
    g_UsbDeviceCurrentConfigure = configure;

    return USB_DeviceCallback(handle, kUSB_DeviceEventSetConfiguration, &configure);
}

usb_status_t USB_DeviceGetConfigure(usb_device_handle handle, uint8_t *configure)
{
    *configure = g_UsbDeviceCurrentConfigure;
    return kStatus_USB_Success;
}

usb_status_t USB_DeviceSetInterface(usb_device_handle handle, uint8_t interface, uint8_t alternateSetting)
{
    g_UsbDeviceInterface[interface] = alternateSetting;
    return USB_DeviceCallback(handle, kUSB_DeviceEventSetInterface, &interface);
}

usb_status_t USB_DeviceGetInterface(usb_device_handle handle, uint8_t interface, uint8_t *alternateSetting)
{
    *alternateSetting = g_UsbDeviceInterface[interface];
    return kStatus_USB_Success;
}

usb_status_t USB_DeviceSetSpeed(uint8_t speed)
{
    usb_descriptor_union_t *descriptorHead;
    usb_descriptor_union_t *descriptorTail;

    descriptorHead = (usb_descriptor_union_t *)&g_UsbDeviceConfigurationDescriptor[0];
    descriptorTail =
        (usb_descriptor_union_t *)(&g_UsbDeviceConfigurationDescriptor[USB_DESCRIPTOR_LENGTH_CONFIGURATION_ALL - 1U]);

    while (descriptorHead < descriptorTail)
    {
        if (descriptorHead->common.bDescriptorType == USB_DESCRIPTOR_TYPE_ENDPOINT)
        {
            if (USB_SPEED_HIGH == speed)
            {
                if (((AUDIO_IN_EP&0x7F) ==
                     (descriptorHead->endpoint.bEndpointAddress & USB_ENDPOINT_NUMBER_MASK)) &&
                    ((descriptorHead->endpoint.bEndpointAddress >> USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT) ==
                     USB_OUT))
                {
                }
                else if (((AUDIO_IN_EP&0x7F) ==
                          (descriptorHead->endpoint.bEndpointAddress & USB_ENDPOINT_NUMBER_MASK)) &&
                         ((descriptorHead->endpoint.bEndpointAddress >>
                           USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT) == USB_IN))
                {
                }
                else
                {
                }
            }
            else
            {
                if (((AUDIO_IN_EP&0x7F) ==
                     (descriptorHead->endpoint.bEndpointAddress & USB_ENDPOINT_NUMBER_MASK)) &&
                    ((descriptorHead->endpoint.bEndpointAddress >> USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT) ==
                     USB_OUT))
                {
                }
                else if (((AUDIO_IN_EP&0x7F) ==
                          (descriptorHead->endpoint.bEndpointAddress & USB_ENDPOINT_NUMBER_MASK)) &&
                         ((descriptorHead->endpoint.bEndpointAddress >>
                           USB_DESCRIPTOR_ENDPOINT_ADDRESS_DIRECTION_SHIFT) == USB_IN))
                {
                }
                else
                {
                }
            }
        }
        descriptorHead = (usb_descriptor_union_t *)((uint8_t *)descriptorHead + descriptorHead->common.bLength);
    }

    return kStatus_USB_Success;
}
