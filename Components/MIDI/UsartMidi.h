/*
 * 声明串口 MIDI 控制变更消息的处理入口。
 * Declares the handler for serial MIDI Control Change messages.
 */

#ifndef _USARTMIDI_H_
#define _USARTMIDI_H_

#include "MidiProcess.h"
#include "audio.h"
#include "MidiDeal.h"

void Usart_CC_Control_Deal(MidiCmd_t *MidiCmd);

#endif
