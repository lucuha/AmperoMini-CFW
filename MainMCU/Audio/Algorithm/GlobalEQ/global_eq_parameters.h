/*
 * 声明全局均衡器的参数说明、默认值及显示值查询接口。
 * Declares accessors for global equalizer parameter metadata, defaults and display values.
 */

#ifndef __GLOBALEQ_H
#define __GLOBALEQ_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"
#include "algorithmParaNameConstData.h"

const uint8_t *GetParaNameGlobalEQ(uint8_t ParaNum);
uint8_t GetPareNumGlobalEQ(void);	
uint8_t *GetParaValDisplayGlobalEQ(uint8_t ParaNum, uint32_t val);
uint16_t GetParaMinValGlobalEQ(uint8_t ParaNum);
uint16_t GetParaMaxValGlobalEQ(uint8_t ParaNum);
uint16_t GetParaDefaultValGlobalEQ(uint8_t ParaNum);

#endif
