/*
 * 声明 USB MIDI 事件编解码、缓冲收发与主机连接状态接口。
 * Declares USB MIDI event encoding, decoding, buffered transfers and host connection status access.
 */

#ifndef __USBD_MIDI_H
#define __USBD_MIDI_H

#include "fsl_device_registers.h"
#include "usb.h"
#include "usb_device.h"
#include "config.h"
#include "audio_speaker.h"
#include "MIDIOrder_Proc.h"

void SetHostConnectFlag(uint16_t Flag);
uint16_t GetHostConnectFlag(void);

void USBMIDI_Init(void);

void USBMIDI_Decode(uint8_t *wMIDI, uint16_t len);
void MIDI_OUT_Process(void);
void MIDI_IN_EncodingSend(void);

void USBMIDI_StateIde(void);
void USBMIDI_StateBus(void);

uint8_t MIDI_IN_wr(uint8_t const *dat, uint16_t len);

#endif
