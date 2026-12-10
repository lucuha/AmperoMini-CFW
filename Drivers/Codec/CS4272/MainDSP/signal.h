/*
 * 声明生成诊断正弦波采样数据的 DSP 侧接口。
 * Declares the DSP-side interface for generating diagnostic sine wave samples.
 */

#ifndef __SIGNAL_H
#define __SIGNAL_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"

void GetSinSignal_data(uint32_t SampFre, int32_t * buff, uint32_t num);

#endif
