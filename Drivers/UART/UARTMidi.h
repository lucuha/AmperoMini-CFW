/*
 * 声明串口 MIDI 的初始化、收发控制与缓冲区访问接口。
 * Declares serial MIDI initialization, transmit and receive control and buffer access.
 */

#ifndef __UART_H
#define __UART_H

#include "fsl_device_registers.h"
#include "board.h"
#include "stdio.h"	
#include "fsl_lpuart_edma.h"
#include "fsl_dmamux.h"
#include "pin_mux.h"
#include "fsl_iomuxc.h"
#include "config.h"
#include "fsl_common.h"
#include "fsl_debug_console.h"

#include "MIDIOrder_Proc.h"

#define LPUART_REC_LEN          200
#define EN_LPUART1_RX 			    1

#define MIDI_IN_OUTBUFF_SIZE 256

extern uint8_t  LPUART_RX_BUF[LPUART_REC_LEN];
extern uint16_t LPUART_RX_STA;
extern uint8_t MIDI_Data_Buff[MIDI_IN_OUTBUFF_SIZE];
extern uint8_t MIDI_Data_Addr;
extern uint8_t MIDI_Data_Len;

void USART_MIDIInit(uint32_t  BaudRate);

void StartUARTOUT_MIDI(uint8_t *buff, uint16_t DataLength);

void StopUARTOUT_MIDI(void);

void WriteMIDI_OUT_Buff(uint8_t *buff, uint16_t len);

void UARTOUT_MIDI_IRQn(void);

void StartUARTIN_MIDI(uint8_t *buff, uint16_t DataLength);

void StopUARTIN_MIDI(void);

void UARTIN_MIDI_IRQn(uint8_t IRQnFlag);

void UART_MIDI_IN_BuffRest(void);

uint8_t UART_MIDI_IN_rd(uint8_t *dat, uint16_t *len);

#endif
