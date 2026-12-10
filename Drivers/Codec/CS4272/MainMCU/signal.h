/*
 * 声明为编解码器诊断生成正弦波采样数据的接口。
 * Declares the interfaces for generating sine wave samples for codec diagnostics.
 */

#ifndef __SIGNAL_H
#define __SIGNAL_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_flexspi.h"
#include "fsl_iomuxc.h"
#include "config.h"

void GetSinSignal(uint32_t SampFre, int32_t * buff, uint32_t num);
void GetSinSignal_data(uint32_t SampFre, int32_t * buff, uint32_t num);

#endif
