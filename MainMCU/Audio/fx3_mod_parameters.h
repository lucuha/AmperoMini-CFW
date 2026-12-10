/*
 * 声明FX3 调制效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for FX3 modulation effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_FX3_MOD_H
#define __ALGORITHM_NAME_CONST_DATA_FX3_MOD_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameFX3_MOD(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumFX3_MOD(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayFX3_MOD(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValFX3_MOD(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValFX3_MOD(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameFX3_MOD(uint16_t algorType, uint16_t algor);

#endif
