/*
 * 声明FX2 效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for FX2 effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_FX2_H
#define __ALGORITHM_NAME_CONST_DATA_FX2_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameFX2(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumFX2(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayFX2(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValFX2(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValFX2(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameFX2(uint16_t algorType, uint16_t algor);

#endif
