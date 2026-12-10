/*
 * 初始化 LCD 像素时钟、面板、背光和 emWin 显示环境。
 * Initializes the LCD pixel clock, panel, backlight, and emWin display environment.
 *
 * Copyright (c) 2016, Freescale Semiconductor, Inc.
 * Copyright 2016-2017 NXP
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * o Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived from this
 * software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "fsl_device_registers.h"
#include "fsl_debug_console.h"
#include "board.h"
#include "emwin_support.h"

#include "GUI.h"
#include "BUTTON.h"
#include "CHECKBOX.h"
#include "SLIDER.h"
#include "DROPDOWN.h"
#include "RADIO.h"
#include "MULTIPAGE.h"
#include "st7701_panel.h"

extern void init(void);
void BOARD_EnableLcdInterrupt(void);

void BOARD_InitLcdifPixelClock(void)
{
    clock_video_pll_config_t config = {
        .loopDivider = 31, .postDivider = 4 , .numerator = 0, .denominator = 0,
    };

    CLOCK_InitVideoPll(&config);

    CLOCK_SetMux(kCLOCK_Lcdif1PreMux, 2);

    CLOCK_SetDiv(kCLOCK_Lcdif1PreDiv, 2);

    CLOCK_SetDiv(kCLOCK_Lcdif1Div, 1);

    CLOCK_SetMux(kCLOCK_Lcdif1Mux, 0);
}

#include "audio.h"
extern GUI_CONST_STORAGE GUI_BITMAP bmtimg;
__attribute__((aligned(4))) uint8_t FlashLcdFlagString[sizeof(LcdFlagString)];

__attribute__((section("i.MLCDInit")))
int MainLCDInit(void)
{
    gpio_pin_config_t POWER_ON_config = {kGPIO_DigitalOutput, 0, kGPIO_NoIntmode};

	IOMUXC_SetPinMux(PINMUX_LCD_LIGHT, 0U);
    IOMUXC_SetPinConfig(PINMUX_LCD_LIGHT, 0x1090u);        
    GPIO_PinInit(PINGROUP_LCD_LIGHT, PININDEX_LCD_LIGHT, &POWER_ON_config);

    BOARD_InitLcdifPixelClock();

	LCD_SPIwriteInit();
	ST7701_PanelInitialCode();

	GUI_Init();

	GUI_SetBkColor(GUI_BLACK);
	GUI_Clear();
    GUI_UC_SetEncodeUTF8();

	SetLCDBacklight(1);

	GUI_Exec();

	return 0;
}

void MP1000_GUI_1ms(void)
{
}
