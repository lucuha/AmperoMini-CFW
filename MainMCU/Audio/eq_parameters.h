/*
 * 声明均衡效果的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for equalizer effects.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_EQ_H
#define __ALGORITHM_NAME_CONST_DATA_EQ_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumEQ(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValEQ(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameEQ(uint16_t algorType, uint16_t algor);

#endif
