/*
 * 声明 DSP 定时器 2 的初始化和中断处理接口。
 * Declares the setup and interrupt handling interfaces for DSP timer 2.
 */

#ifndef __TIME_H
#define __TIME_H

#include "fsl_device_registers.h"
#include "board.h"
#include "fsl_qtmr.h"
#include "fsl_iomuxc.h"

uint32_t Timer2TaskInit(uint16_t StartTime_ms);

void TMR2_IRQHandlerProcess(void);

#endif
