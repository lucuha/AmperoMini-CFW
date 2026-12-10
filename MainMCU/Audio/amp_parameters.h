/*
 * 声明音箱放大器模型的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for amplifier models.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_AMP_H
#define __ALGORITHM_NAME_CONST_DATA_AMP_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameAMP(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumAMP(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayAMP(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValAMP(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValAMP(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameAMP(uint16_t algorType, uint16_t algor);

#endif
