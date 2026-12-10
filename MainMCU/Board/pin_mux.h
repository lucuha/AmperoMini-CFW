/*
 * 定义 MCU 显示和触摸接口的引脚并声明板级初始化函数。
 * Defines MCU display and touch pin assignments and declares their board setup functions.
 */

#ifndef _PIN_MUX_H_
#define _PIN_MUX_H_

#include "fsl_common.h"
#include "fsl_iomuxc.h"
#include "fsl_gpio.h"

#define PINMUX_LCD_LIGHT IOMUXC_GPIO_AD_B1_07_GPIO1_IO23
#define PINGROUP_LCD_LIGHT GPIO1
#define PININDEX_LCD_LIGHT 23

#define PINMUX_LCD_LCDRST IOMUXC_GPIO_B1_15_GPIO2_IO31
#define PINGROUP_LCD_LCDRST GPIO2
#define PININDEX_LCD_LCDRST 31

#define PINMUX_LCD_LCDCS IOMUXC_GPIO_B1_14_GPIO2_IO30
#define PINGROUP_LCD_LCDCS GPIO2
#define PININDEX_LCD_LCDCS 30

#define PINMUX_LCD_LCDSCL IOMUXC_GPIO_B1_13_GPIO2_IO29
#define PINGROUP_LCD_LCDSCL GPIO2
#define PININDEX_LCD_LCDSCL 29

#define PINMUX_LCD_LCDSDI IOMUXC_GPIO_B1_12_GPIO2_IO28
#define PINGROUP_LCD_LCDSDI GPIO2
#define PININDEX_LCD_LCDSDI 28

#define PINMUX_LCD_CTP_SCL IOMUXC_GPIO_SD_B1_04_LPI2C1_SCL

#define PINMUX_LCD_CTP_SDA IOMUXC_GPIO_SD_B1_05_LPI2C1_SDA

#define PINMUX_LCD_CTP_RST IOMUXC_GPIO_AD_B1_11_GPIO1_IO27
#define PINGROUP_LCD_CTP_RST GPIO1
#define PININDEX_LCD_CTP_RST 27

#define PINMUX_LCD_CTP_INT IOMUXC_GPIO_SD_B1_03_GPIO3_IO03
#define PINGROUP_LCD_CTP_INT GPIO3
#define PININDEX_LCD_CTP_INT 3

#if defined(__cplusplus)
extern "C" {
#endif

void BOARD_Init_Lcd_Pins(void);
void BOARD_Init_Touch_Codec_Pins(void);

#if defined(__cplusplus)
}
#endif

#endif
