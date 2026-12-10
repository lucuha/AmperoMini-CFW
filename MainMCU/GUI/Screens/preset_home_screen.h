/*
 * 声明预设首页界面的状态回调和输入处理接口。
 * Declares state callbacks and input handling interfaces for the preset home screen.
 */

#ifndef __NORMAL_WORKING_H
#define __NORMAL_WORKING_H

#include <stdint.h>
#include "WM.h"
#include "config.h"

extern WM_HWIN hWinNormalWorking;

#define MIDI_CTRL1_SWITCH            85
#define MIDI_CTRL2_SWITCH            86
#define MIDI_CTRL3_SWITCH            87
#define MIDI_CTRL4_SWITCH            88

void CTRL_CCControlDeal(MidiCmd_t *midiCmd);
void NormalWorking1ms(void);
void NormalWorkingInit(void);
void NormalWorkingDeInit(void);
uint32_t NormalWorkingProcess(void * Message, uint8_t flag);

#endif
