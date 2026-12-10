/*
 * 定义 ST7701 面板串行控制引脚，并声明面板初始化接口。
 * Defines the ST7701 serial control pins and declares the panel initialization interface.
 */

#ifndef __LCD_CONTROL_H
#define __LCD_CONTROL_H

#include "fsl_device_registers.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"
#include "pin_mux.h"
#include "config.h"

#include "emwin_support.h"

#define SPI_CS_SET()	GPIO_PinWrite(PINGROUP_LCD_LCDCS, PININDEX_LCD_LCDCS, 1U)
#define SPI_CS_REST()	GPIO_PinWrite(PINGROUP_LCD_LCDCS, PININDEX_LCD_LCDCS, 0U)

#define SPI_CLK_SET()	GPIO_PinWrite(PINGROUP_LCD_LCDSCL, PININDEX_LCD_LCDSCL, 1U)
#define SPI_CLK_REST()	GPIO_PinWrite(PINGROUP_LCD_LCDSCL, PININDEX_LCD_LCDSCL, 0U)

#define SPI_SDI_SET()	GPIO_PinWrite(PINGROUP_LCD_LCDSDI, PININDEX_LCD_LCDSDI, 1U)
#define SPI_SDI_REST()	GPIO_PinWrite(PINGROUP_LCD_LCDSDI, PININDEX_LCD_LCDSDI, 0U)

#define LCD_DISPLAY_CHIP_SET(state) GPIO_PinWrite(PINGROUP_LCD_LCDRST, PININDEX_LCD_LCDRST, state)

#define LCD_Backlight_OFF()		GPIO_PinWrite(PINGROUP_LCD_LIGHT, PININDEX_LCD_LIGHT, 0U)
#define LCD_Backlight_ON()		GPIO_PinWrite(PINGROUP_LCD_LIGHT, PININDEX_LCD_LIGHT, 1U)

void LCD_SPIwriteInit(void);

void ST7701_PanelInitialCode(void);

#endif
