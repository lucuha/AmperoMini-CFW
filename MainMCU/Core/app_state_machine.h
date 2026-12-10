/*
 * 声明 MCU 界面状态的切换、查询及输入事件分派接口。
 * Declares the interfaces for switching and querying MCU screen states and dispatching input events.
 */

#ifndef __PROCESS_H
#define __PROCESS_H

#include <stdint.h>

#include "preset_home_screen.h"
#include "drum_screen.h"
#include "hardware_test_screen.h"

#define SPEED_TRIGGER (400)
#define SPEED_NORMAL (100)
#define SPEED_CHANGE_VALUE (SPEED_NORMAL/10)

void ProcessInit(void);
void GuiProc1ms(void);
void StateMsgProcess(void);

uint32_t GetPageUpState(void);
uint32_t GetState(void);
uint32_t StateSele(uint32_t Staet);

void ADC_Porcess_Data_Init(void);
void ADC_SendMsg(void);

void StateMsgProcess1(void);
void StateMsgProcess2(uint32_t State);
void StateMsgProcess3(uint32_t State);

uint8_t get_cnt_value(void);
void set_cnt_value(uint8_t value);

#endif
