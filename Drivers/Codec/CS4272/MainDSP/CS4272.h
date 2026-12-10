/*
 * 声明 DSP 侧的 CS4272 音频编解码器初始化接口。
 * Declares the CS4272 audio codec initialization interface used on the DSP side.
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

extern __IO uint8_t Codec1State,Codec2State;

uint8_t AudioCS4272Init(uint8_t ChipAddr,uint32_t SamplingFrequency, uint16_t FrameSize);

#endif
