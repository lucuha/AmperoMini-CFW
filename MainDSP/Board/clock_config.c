/*
 * 配置 DSP 运行模式使用的时钟源、锁相环和分频器。
 * Configures clock sources, PLLs and dividers for the DSP run mode.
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

const clock_arm_pll_config_t armPllConfig = {.loopDivider = 100U};

const clock_sys_pll_config_t sysPllConfig = {.loopDivider = 1U};

const clock_usb_pll_config_t usb1PllConfig = {.loopDivider = 0U};

extern uint32_t SystemCoreClock;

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
