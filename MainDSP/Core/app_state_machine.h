/*
 * 声明 DSP 应用状态的查询、切换和事件分派接口。
 * Declares interfaces for querying and switching DSP application states and dispatching events.
 */

#ifndef __PROCESS_H
#define __PROCESS_H

#include "fsl_device_registers.h"
#include "config.h"
#include "app_message.h"
#include "fsl_debug_console.h"
#include "w25q64_flexspi.h"
#include "ft6236U_rt.h"
#include "time.h" 

#include "CS4272.h"
#include "power_on_state.h"
#include "sai1_edma.h"
void ProcessInit(void);
void GuiProc1ms(void);
void StateMsgProcess(void);

uint32_t GetPageUpState(void);
uint32_t GetState(void);
uint32_t StateSele(uint32_t Staet);

void StateMsgProcess1(void);
void StateMsgProcess2(uint32_t State);
void StateMsgProcess3(uint32_t State);

#endif
