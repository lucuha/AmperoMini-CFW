/*
 * 声明 ADC 低通滤波器的初始化和采样处理接口。
 * Declares setup and sample processing interfaces for the ADC low-pass filter.
 */

#ifndef __ADC_FILTER_H
#define __ADC_FILTER_H

#include "fsl_device_registers.h"
#include "math.h"
#include "stdio.h"

#define PI 3.1415926f

void ADCalgorithmInit_16(float Freq); 
uint16_t ADCalgorithmProcess_16(uint16_t ADC_Val, uint16_t cun);

#endif 
