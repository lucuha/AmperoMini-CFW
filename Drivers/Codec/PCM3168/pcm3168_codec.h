/*
 * 声明 PCM3168 多通道音频编解码器的初始化接口。
 * Declares the initialization interface for the PCM3168 multichannel audio codec.
 */

#ifndef __PCM3168_H
#define __PCM3168_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"
#include "I2C.h"
#include "signal.h"

status_t pcm3168Init(void);

#endif
