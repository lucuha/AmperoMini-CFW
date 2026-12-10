/*
 * 声明 DSP 板级外设的引脚初始化接口。
 * Declares pin initialization routines for the DSP board peripherals.
 */

#ifndef _PIN_MUX_H_
#define _PIN_MUX_H_

#if defined(__cplusplus)
extern "C" {
#endif

void BOARD_InitPins(void);

void BOARD_InitSemcPins(void);

void BOARD_InitI2C1Pins(void);

void BOARD_InitGPIOPins(void);
void BOARD_ADInitPins(void);

void BORAD_LCDSPIInitPins(void);
#if defined(__cplusplus)
}
#endif

#endif
