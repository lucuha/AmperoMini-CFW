/*
 * 声明 USB 与串口 MIDI 命令分派及周期处理入口。
 * Declares the USB and serial MIDI command dispatchers and the periodic processing entry point.
 */

#ifndef __MIDIPROCESS_H
#define __MIDIPROCESS_H

#include "fsl_device_registers.h"
#include "fsl_adc.h"
#include "board.h"
#include "config.h"
#include "MIDIOrder_Proc.h"
#include "MidiDeal.h"

extern uint8_t FactoryState;

uint8_t MidiProcessInit(void);

uint8_t MidiProcess1ms(void);

uint8_t MidiCmdOUTProcess(uint8_t * Message);

uint8_t UART_MidiCmdOUTProcess(uint8_t * Message);

#endif
