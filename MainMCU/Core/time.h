/*
 * 声明 MCU 的计时、定时任务及鼓机节拍控制接口。
 * Declares MCU timekeeping, periodic task and drum timing interfaces.
 */

#ifndef __TIME_H
#define __TIME_H

#include "fsl_device_registers.h"
#include "board.h"
#include "fsl_qtmr.h"
#include "board_gpio.h"

typedef void (*StartADC_t)(void);

uint32_t Gettime0_31Bit(void);
void SetTimeCunClear(void);
uint32_t TimerInit(void);

uint32_t Timer2TaskInit(uint16_t StartTime_ms);

void StopTouchRead(void);

void StartTouchRead(void);

void TMR3_IRQHandlerProcess(void);
void TMR2_IRQHandlerProcess(void);

uint32_t Timer4DrumInit(uint32_t StartTime_us);

void TMR4_IRQHandlerProcess(void);

uint32_t Tick_get(void);

void Tick_prdset(uint32_t prd);

void Tick_start(void);

void Tick_stop(void);

#endif
