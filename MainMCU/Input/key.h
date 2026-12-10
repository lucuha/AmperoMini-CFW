/*
 * 定义硬件按键引脚与按压时序，并声明按键扫描接口。
 * Defines hardware key pins and timing thresholds and declares the key scanning interface.
 */

#ifndef __KEY_H
#define __KEY_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "config.h"
#include "app_message.h"

enum {
	key_default = 0u,
	key_pressed,
	key_short_held,
	key_long_held,
	key_pressed_released,
    key_held_released,
};

#define KEY_CNT 		        4

#define KEY_JITTER_TIME         1
#define KEY_SHORT_REPEATED_TIME 10
#define KEY_SHORT_HELD_TIME 	30
#define KEY_LONG_HELD_TIME      100

#define LOW_LEVEL 0
#define HIGH_LEVEL 1

#define KEY_FS_ID_1_GPIO 			GPIO1
#define KEY_FS_ID_1_PIN 		    (13U)
#define KEY_FS_ID_1_IOMUXC			IOMUXC_GPIO_AD_B0_13_GPIO1_IO13

#define KEY_FS_ID_2_GPIO 			GPIO1
#define KEY_FS_ID_2_PIN 		    (12U)
#define KEY_FS_ID_2_IOMUXC			IOMUXC_GPIO_AD_B0_12_GPIO1_IO12

#define KEY_EXP_ID_L_GPIO 			GPIO1
#define KEY_EXP_ID_L_PIN 		    (18U)
#define KEY_EXP_ID_L_IOMUXC			IOMUXC_GPIO_AD_B1_02_GPIO1_IO18

#define KEY_EXP_ID_R_GPIO 			GPIO1
#define KEY_EXP_ID_R_PIN 		    (17U)
#define KEY_EXP_ID_R_IOMUXC			IOMUXC_GPIO_AD_B1_01_GPIO1_IO17

extern uint32_t TimingVal;

uint8_t GetKeyLevel(uint8_t id);
uint8_t get_key_pressed_level(uint8_t id);

void KEY_Init(void);
void KEY_Scan(void);

#endif
