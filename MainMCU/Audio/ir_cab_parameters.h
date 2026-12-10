/*
 * 声明IR 箱体模型的参数名称、范围和显示值查询接口。
 * Declares accessors for parameter names, ranges and display values for IR cabinet models.
 */

#ifndef __ALGORITHM_NAME_CONST_DATA_IR_CAB_H
#define __ALGORITHM_NAME_CONST_DATA_IR_CAB_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"

#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint8_t GetPareNumIR_CAB(uint16_t algorType, uint16_t algor);
uint8_t *GetParaValDisplayIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum, uint32_t val);
uint32_t GetParaMainValIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);
uint32_t GetParaMaxValIR_CAB(uint16_t algorType, uint16_t algor, uint8_t ParaNum);

const uint8_t *GetAlgorNameIR_CAB(uint16_t algorType, uint16_t algor);

#endif
