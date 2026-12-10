/*
 * 声明FX1 效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for FX1 effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_FX1_H
#define __ALGORITHM_NAME_CONST_DATA_FX1_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameFX1(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumFX1(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayFX1(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValFX1(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValFX1(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameFX1(uint16_t algorType, uint16_t algor);

#endif
