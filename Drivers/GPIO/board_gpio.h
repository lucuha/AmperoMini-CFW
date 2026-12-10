/*
 * 定义板级 GPIO 引脚与 LED 状态，并声明板级输入输出控制接口。
 * Defines board GPIO pins and LED states and declares the board input and output control interface.
 */

#ifndef __IO_H
#define __IO_H

#include "fsl_common.h"
#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "board.h"
#include "pin_mux.h"
#include "config.h"
#include "time.h"
#include "GUI.h"
#include "ft6236U_rt.h"
#include "tuner_processing.h"
#include "fsl_iomuxc.h"

#define LED_STATE_OFF	0   
#define LED_STATE_ON	1
#define LED_STATE_FLASH	2

#define PINMUX_LED_595_SRCLK IOMUXC_GPIO_AD_B1_08_GPIO1_IO24
#define PINGROUP_LED_595_SRCLK GPIO1
#define PININDEX_LED_595_SRCLK (24)
#define PINMUX_LED_595_RCLK IOMUXC_GPIO_AD_B1_06_GPIO1_IO22
#define PINGROUP_LED_595_RCLK GPIO1
#define PININDEX_LED_595_RCLK (22)
#define PINMUX_LED_595_SI IOMUXC_GPIO_AD_B0_14_GPIO1_IO14
#define PINGROUP_LED_595_SI GPIO1
#define PININDEX_LED_595_SI (14)

#define SI_LED_SET()		GPIO_PinWrite(PINGROUP_LED_595_SI, PININDEX_LED_595_SI, 1U)
#define SI_LED_RESET()		GPIO_PinWrite(PINGROUP_LED_595_SI, PININDEX_LED_595_SI, 0U)
#define SRCLK_LED_SET()		GPIO_PinWrite(PINGROUP_LED_595_SRCLK, PININDEX_LED_595_SRCLK, 1U)
#define SRCLK_LED_RESET()	GPIO_PinWrite(PINGROUP_LED_595_SRCLK, PININDEX_LED_595_SRCLK, 0U)
#define RCLK_LED_SET()		GPIO_PinWrite(PINGROUP_LED_595_RCLK, PININDEX_LED_595_RCLK, 1U)
#define RCLK_LED_RESET()	GPIO_PinWrite(PINGROUP_LED_595_RCLK, PININDEX_LED_595_RCLK, 0U)

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define FS1_GREEN			((uint32_t)(0x0001<<0))
#define FS1_RED				((uint32_t)(0x0001<<1))
#define FS1_BLUE			((uint32_t)(0x0001<<2))
#define FS2_GREEN			((uint32_t)(0x0001<<3))
#define FS2_RED				((uint32_t)(0x0001<<4))
#define FS2_BLUE			((uint32_t)(0x0001<<5))
#define BIT6_NULL			((uint32_t)(0x0001<<6))
#define BIT7_NULL			((uint32_t)(0x0001<<7))
#define BIT8_NULL			((uint32_t)(0x0001<<8))
#define BIT9_NULL			((uint32_t)(0x0001<<9))
#define BIT10_NULL			((uint32_t)(0x0001<<10))
#define BIT11_NULL			((uint32_t)(0x0001<<11))
#define BIT12_NULL			((uint32_t)(0x0001<<12))
#define BIT13_NULL			((uint32_t)(0x0001<<13))
#define BIT14_NULL			((uint32_t)(0x0001<<14))
#define BIT15_NULL			((uint32_t)(0x0001<<15))
#define BIT16_NULL			((uint32_t)(0x0001<<16))
#define BIT17_NULL			((uint32_t)(0x0001<<17))
#define BIT18_NULL			((uint32_t)(0x0001<<18))
#define BIT19_NULL			((uint32_t)(0x0001<<19))
#define BIT20_NULL			((uint32_t)(0x0001<<20))
#define BIT21_NULL			((uint32_t)(0x0001<<21))
#define BIT22_NULL			((uint32_t)(0x0001<<22))
#define BIT23_NULL			((uint32_t)(0x0001<<23))
#define BIT24_NULL			((uint32_t)(0x0001<<24))
#define BIT25_NULL			((uint32_t)(0x0001<<25))
#define BIT26_NULL			((uint32_t)(0x0001<<26))
#define BIT27_NULL			((uint32_t)(0x0001<<27))
#define BIT28_NULL			((uint32_t)(0x0001<<28))
#define BIT29_NULL			((uint32_t)(0x0001<<29))
#define BIT30_NULL			((uint32_t)(0x0001<<30))
#define BIT31_NULL			((uint32_t)(0x0001<<31))
#endif

#define FS1_PURPLE	(FS1_RED |   FS1_BLUE)
#define FS1_WHITE	(FS1_RED |   FS1_BLUE | FS1_GREEN)
#define FS1_YELLOW	(FS1_RED |   FS1_GREEN)
#define FS1_CYAN	(FS1_GREEN | FS1_BLUE)
#define FS1_OFF		(FS1_RED |   FS1_BLUE | FS1_GREEN)

#define FS2_PURPLE	(FS2_RED |   FS2_BLUE)
#define FS2_WHITE	(FS2_RED |   FS2_BLUE | FS2_GREEN)
#define FS2_YELLOW	(FS2_RED |   FS2_GREEN)
#define FS2_CYAN	(FS2_GREEN | FS2_BLUE)
#define FS2_OFF		(FS2_RED |   FS2_BLUE | FS2_GREEN)

void IOInit(void);

void GPIO1_Exter_IRQHandler(void);

void IO_SetUnbalOutputGain(uint16_t Gain);
void IO_SetBalOutputGain(uint16_t Gain);
void IO_SetOutputMuteFun(uint16_t Mute);

void LEDProcess1ms(void);
void SetLEDState(uint32_t SIO_Pin, uint8_t IOState, uint32_t FlashTime);
void SerialIOProc(uint32_t SIO_Pin, uint8_t IOState, uint8_t UpdateFlag);

#endif
