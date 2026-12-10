/*
 * 配置 MCU 运行模式使用的时钟源、锁相环和分频器。
 * Configures clock sources, PLLs and dividers for the MCU run mode.
 *
 * Copyright 2017 NXP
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

#include "fsl_common.h"
#include "clock_config.h"

#define CCM_CCGR0			0xFFFFFFFFU
#define CCM_CCGR1			0xFFFFFFFFU
#define CCM_CCGR2			0xFFFFFFFFU
#define CCM_CCGR3			0xFFFFFFFFU
#define CCM_CCGR4			0xFFFFFFFFU
#define CCM_CCGR5			0xFFFFFFFFU
#define CCM_CCGR6			0xFFFFFFFFU

const clock_arm_pll_config_t armPllConfig = {.loopDivider = 100U};

const clock_sys_pll_config_t sysPllConfig = {.loopDivider = 1U};

const clock_usb_pll_config_t usb1PllConfig = {.loopDivider = 0U};

const clock_arm_pll_config_t mArmPllConfig = {
	.loopDivider = 100,
};

const clock_sys_pll_config_t mSysPllConfig = {
	.loopDivider = 1,
	.numerator = 0,
	.denominator = 1,
};

const clock_usb_pll_config_t mUsb1PllConfig = {
	.loopDivider = 0,
};

const clock_audio_pll_config_t mAudioPllConfig = {
	.loopDivider = 32,
	.postDivider = 1,
	.numerator   = 77,
	.denominator = 100,
};

const clock_video_pll_config_t mVideoPllConfig = {
        .loopDivider = 31, .postDivider = 4 , .numerator = 0, .denominator = 0,
    };

extern uint32_t SystemCoreClock;

#if 1
static void BOARD_BootClockGate(void)
{
    CCM->CCGR0 = 0x00C0000FU;
    CCM->CCGR1 = 0xFFFFFFFFU;
    CCM->CCGR2 = 0xFF3F303FU;
    CCM->CCGR3 = 0xFFFFFFFFU;
    CCM->CCGR4 = 0x0000FF3CU;
    CCM->CCGR5 = 0xF003330FU;
    CCM->CCGR6 = 0x00FC0F00U;
}

void BOARD_BootClockRUN(void)
{
    CLOCK_SetXtalFreq(24000000U);
    CLOCK_SetRtcXtalFreq(32768U);

    CLOCK_SetMux(kCLOCK_PeriphClk2Mux, 0x1);
    CLOCK_SetMux(kCLOCK_PeriphMux, 0x1);

    DCDC->REG3 = (DCDC->REG3 & (~DCDC_REG3_TRG_MASK)) | DCDC_REG3_TRG(0x12);

    CLOCK_InitArmPll(&armPllConfig);
#ifndef SKIP_SYSCLK_INIT
    CLOCK_InitSysPll(&sysPllConfig);
#endif
#ifndef XIP_EXTERNAL_FLASH
    CLOCK_InitUsb1Pll(&usb1PllConfig);
#endif
    CLOCK_SetDiv(kCLOCK_ArmDiv, 0x1);
    CLOCK_SetDiv(kCLOCK_AhbDiv, 0x0);
    CLOCK_SetDiv(kCLOCK_IpgDiv, 0x3);

    CLOCK_SetMux(kCLOCK_PrePeriphMux, 0x3);
    CLOCK_SetMux(kCLOCK_PeriphMux, 0x0);

    BOARD_BootClockGate();

    CLOCK_DeinitAudioPll();
    CLOCK_DeinitVideoPll();
    CLOCK_DeinitEnetPll();
    CLOCK_DeinitUsb2Pll();

    CLOCK_SetMux(kCLOCK_UartMux, 0);
    CLOCK_SetDiv(kCLOCK_UartDiv, 0);

    SystemCoreClockUpdate();
}
#else
void BOARD_BootClockRUN(void)
{	
    CLOCK_SetRtcXtalFreq(32768U);
    CLOCK_SetXtalFreq(24000000U);

    CLOCK_SetMux(kCLOCK_PeriphClk2Mux, 1);
    CLOCK_SetMux(kCLOCK_PeriphMux, 1);

    DCDC->REG3 = (DCDC->REG3 & (~DCDC_REG3_TRG_MASK)) | DCDC_REG3_TRG(0x13);

    CLOCK_InitArmPll(&mArmPllConfig);	
#ifdef PLL_SYSCLK_INIT
	CLOCK_InitSysPll(&mSysPllConfig);
#endif
	CLOCK_InitUsb1Pll(&mUsb1PllConfig);
	CLOCK_InitVideoPll(&mVideoPllConfig);

    CLOCK_InitSysPfd(kCLOCK_Pfd0, 27);
    CLOCK_InitSysPfd(kCLOCK_Pfd1, 16);
    CLOCK_InitSysPfd(kCLOCK_Pfd2, 24);
    CLOCK_InitSysPfd(kCLOCK_Pfd3, 16);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd0, 12);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd1, 16);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd2, 17);
    CLOCK_InitUsb1Pfd(kCLOCK_Pfd3, 19);

    CLOCK_SetDiv(kCLOCK_ArmDiv, 1);
    CLOCK_SetDiv(kCLOCK_AhbDiv, 0);
    CLOCK_SetDiv(kCLOCK_IpgDiv, 3);

    CLOCK_SetMux(kCLOCK_PrePeriphMux, 3);
    CLOCK_SetMux(kCLOCK_PeriphMux, 0);

	CLOCK_SetMux(kCLOCK_PerclkMux, 1);
	CLOCK_SetDiv(kCLOCK_PerclkDiv, 0);

    CLOCK_SetMux(kCLOCK_FlexspiMux, 2);
    CLOCK_SetDiv(kCLOCK_FlexspiDiv, 2);

    CLOCK_SetMux(kCLOCK_UartMux, 0);
    CLOCK_SetDiv(kCLOCK_UartDiv, 0);

	CLOCK_DisableClock(kCLOCK_LcdPixel);
	CLOCK_SetMux(kCLOCK_Lcdif1PreMux, 2);
    CLOCK_SetDiv(kCLOCK_Lcdif1PreDiv, 2);
    CLOCK_SetDiv(kCLOCK_Lcdif1Div, 1);

    CLOCK_DisableClock(kCLOCK_Lpspi1);
    CLOCK_DisableClock(kCLOCK_Lpspi2);
    CLOCK_DisableClock(kCLOCK_Lpspi3);
    CLOCK_DisableClock(kCLOCK_Lpspi4);
    CLOCK_SetDiv(kCLOCK_LpspiDiv, 4);
    CLOCK_SetMux(kCLOCK_LpspiMux, 2);

    CLOCK_DisableClock(kCLOCK_Lpi2c1);
    CLOCK_DisableClock(kCLOCK_Lpi2c2);
    CLOCK_DisableClock(kCLOCK_Lpi2c3);
    CLOCK_SetDiv(kCLOCK_Lpi2cDiv, 0);
    CLOCK_SetMux(kCLOCK_Lpi2cMux, 0);

    CLOCK_EnableClock(kCLOCK_Pit);
	CLOCK_EnableClock(kCLOCK_Dma);
	CLOCK_EnableClock(kCLOCK_LcdPixel);
	CLOCK_EnableClock(kCLOCK_Lpspi1);
	CLOCK_EnableClock(kCLOCK_Lpspi2);
	CLOCK_EnableClock(kCLOCK_Lpspi3);
	CLOCK_EnableClock(kCLOCK_Lpspi4);

	CCM->CCGR0 = CCM_CCGR0;
	CCM->CCGR1 = CCM_CCGR1;
	CCM->CCGR2 = CCM_CCGR2;
	CCM->CCGR3 = CCM_CCGR3;
	CCM->CCGR4 = CCM_CCGR4;
	CCM->CCGR5 = CCM_CCGR5;
	CCM->CCGR6 = CCM_CCGR6;

    SystemCoreClockUpdate();
}
#endif
