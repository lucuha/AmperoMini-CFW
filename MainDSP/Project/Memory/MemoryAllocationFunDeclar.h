/*
 * 声明 DSP 算法内存的初始化、程序查询及内存测试接口。
 * Declares routines to initialize DSP algorithm memory, look up algorithm programs and test memory.
 */

#ifndef __MEMORYALLOCATIONFUNDECLAR_H
#define __MEMORYALLOCATIONFUNDECLAR_H

#include "fsl_device_registers.h"
#include "config.h"

void MemoryAllocationInit(void);
void GetAlgorProgram(uint32_t AlgorType, uint32_t Algor, uint32_t *AlgorProgramAdder,uint32_t *AlgorProgramSize);
void AlgorBinCopy(uint32_t AlgorType, 
					uint32_t Algor, 
					AlgorFunctionInit_t *AlgorFunctionInit, 
					AlgorFunction_t *AlgorFunction);
void MemoryTest(void);

#endif
