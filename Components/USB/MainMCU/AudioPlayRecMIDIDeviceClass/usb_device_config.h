/*
 * 配置 USB 设备栈所用的控制器、端点和可选功能。
 * Configures controllers, endpoints and optional features for the USB device stack.
 *
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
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

#ifndef _USB_DEVICE_CONFIG_H_
#define _USB_DEVICE_CONFIG_H_

#define USB_DEVICE_CONFIG_KHCI (0U)

#define USB_DEVICE_CONFIG_EHCI (1U)

#define USB_DEVICE_CONFIG_LPCIP3511FS (0U)

#define USB_DEVICE_CONFIG_LPCIP3511HS (0U)

#define USB_DEVICE_CONFIG_NUM (USB_DEVICE_CONFIG_KHCI + \
								USB_DEVICE_CONFIG_EHCI + \
								USB_DEVICE_CONFIG_LPCIP3511FS + \
								USB_DEVICE_CONFIG_LPCIP3511HS)

#define USB_DEVICE_CONFIG_HID (0U)

#define USB_DEVICE_CONFIG_CDC_ACM (0U)

#define USB_DEVICE_CONFIG_MSC (0U)

#define USB_DEVICE_CONFIG_AUDIO (1U)

#define USB_DEVICE_CONFIG_PHDC (0U)

#define USB_DEVICE_CONFIG_VIDEO (0U)

#define USB_DEVICE_CONFIG_CCID (0U)

#define USB_DEVICE_CONFIG_PRINTER (0U)

#define USB_DEVICE_CONFIG_DFU (0U)

#define USB_DEVICE_CONFIG_SELF_POWER (1U)

#define USB_DEVICE_CONFIG_ENDPOINTS (4U)

#define USB_DEVICE_CONFIG_USE_TASK (0U)

#define USB_DEVICE_CONFIG_MAX_MESSAGES (8U)

#define USB_DEVICE_CONFIG_USB20_TEST_MODE (0U)

#define USB_DEVICE_CONFIG_CV_TEST (0U)

#define USB_DEVICE_CONFIG_COMPLIANCE_TEST (0U)

#if ((defined(USB_DEVICE_CONFIG_COMPLIANCE_TEST)) && (USB_DEVICE_CONFIG_COMPLIANCE_TEST > 0U))

#undef USB_DEVICE_CONFIG_USB20_TEST_MODE
#undef USB_DEVICE_CONFIG_CV_TEST

#define USB_DEVICE_CONFIG_USB20_TEST_MODE (1U)

#define USB_DEVICE_CONFIG_CV_TEST (1U)

#endif

#if ((defined(USB_DEVICE_CONFIG_KHCI)) && (USB_DEVICE_CONFIG_KHCI > 0U))

#define USB_DEVICE_CONFIG_KHCI_DMA_ALIGN_BUFFER_LENGTH (64U)
#endif

#if ((defined(USB_DEVICE_CONFIG_EHCI)) && (USB_DEVICE_CONFIG_EHCI > 0U))
#define USB_DEVICE_CONFIG_EHCI_MAX_DTD (16U)

#define USB_DEVICE_CONFIG_EHCI_ID_PIN_DETECT (0U)
#endif

#define USB_DEVICE_CONFIG_KEEP_ALIVE_MODE (0U)

#define USB_DEVICE_CONFIG_BUFFER_PROPERTY_CACHEABLE (0U)

#define USB_DEVICE_CONFIG_LOW_POWER_MODE (0U)

#if ((defined(USB_DEVICE_CONFIG_LOW_POWER_MODE)) && (USB_DEVICE_CONFIG_LOW_POWER_MODE > 0U))
#define USB_DEVICE_CONFIG_REMOTE_WAKEUP (0U)

#define USB_DEVICE_CONFIG_LPM_L1 (0U)
#else
#define USB_DEVICE_CONFIG_REMOTE_WAKEUP (0U)
#endif

#define USB_DEVICE_CONFIG_DETACH_ENABLE (1U)

#define USB_DEVICE_CONFIG_ERROR_HANDLING (0U)

#endif
