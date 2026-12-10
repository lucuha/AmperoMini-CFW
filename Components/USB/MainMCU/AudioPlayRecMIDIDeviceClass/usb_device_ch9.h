/*
 * 声明 USB 控制管道初始化接口及第九章标准请求所用常量。
 * Declares control pipe initialization and defines constants for standard USB Chapter 9 requests.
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

#ifndef __USB_DEVICE_CH9_H__
#define __USB_DEVICE_CH9_H__

#define USB_DEVICE_STATUS_SIZE (0x02U)

#define USB_INTERFACE_STATUS_SIZE (0x02U)

#define USB_ENDPOINT_STATUS_SIZE (0x02U)

#define USB_CONFIGURE_SIZE (0X01U)

#define USB_INTERFACE_SIZE (0X01U)

#define USB_GET_STATUS_DEVICE_MASK (0x03U)

#define USB_GET_STATUS_INTERFACE_MASK (0x03U)

#define USB_GET_STATUS_ENDPOINT_MASK (0x03U)

typedef enum _usb_device_control_read_write_sequence
{
    kUSB_DeviceControlPipeSetupStage = 0U,
    kUSB_DeviceControlPipeDataStage,
    kUSB_DeviceControlPipeStatusStage,
} usb_device_control_read_write_sequence_t;

#if defined(__cplusplus)
extern "C" {
#endif

extern usb_status_t USB_DeviceControlPipeInit(usb_device_handle handle);

#if defined(__cplusplus)
}
#endif

#endif
