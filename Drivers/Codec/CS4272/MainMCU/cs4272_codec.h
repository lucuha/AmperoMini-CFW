/*
 * 声明 MCU 侧的 CS4272 音频编解码器初始化接口。
 * Declares the CS4272 audio codec initialization interface used on the MCU side.
 */

#ifndef __CS4272_H
#define __CS4272_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"
#include "I2C.h"
#include "signal.h"

uint8_t AudioCS4272Init(uint32_t SamplingFrequency, uint16_t FrameSize);

#endif
