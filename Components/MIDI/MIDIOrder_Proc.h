/*
 * 声明各类 MIDI 消息的接收入口及发往主机的发送接口。
 * Declares the handlers for incoming MIDI messages and the interface for sending messages to the host.
 */

#ifndef __MIDIORDER_PROC_H
#define __MIDIORDER_PROC_H

#include "fsl_device_registers.h"
#include "USBD_MIDI.h"
#include "MidiProcess.h"

#include "UARTMidi.h"

void MIDIOrder1ms(void);

void MIDI_F0_Proc(uint8_t const *dat, uint16_t len);
void MIDI_8x9xAxBxEx_Proc(uint8_t const *dat, uint16_t len);
void MIDI_CxDx_Proc(uint8_t const *dat, uint16_t len);
void MIDI_FF_Proc(uint8_t const *dat, uint16_t len);

uint8_t MIDI_DrivesToHost(MidiCmd_t MidiCmd);

void UART_MIDI_OUT_wr(uint8_t *dat, uint16_t len);
void UART_MIDI_IN_Process(void);

#endif
