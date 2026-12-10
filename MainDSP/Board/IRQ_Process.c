/*
 * 处理 DSP 的系统时钟节拍并分派定时器和音频传输中断。
 * Handles DSP system ticks and dispatches timer and audio transfer interrupts.
 */

#include "fsl_device_registers.h"
#include "emwin_support.h"
#include "board.h"
#include "config.h"
#include "memory_layout.h"
#include "time.h" 

#include "fsl_edma.h"
#include "sai1_edma.h"
#include "sai2_edma.h"

#include "lpspi1_dma_slave.h"

void SysTick_Handler(void)
{
	HardwareParamter.CPU_UserFlag++;
	H_IncTick();

	HardwareParamter.SysTime++;
}

void DMA4_DMA20_IRQHandler(void)
{
	if ((EDMA_GetChannelStatusFlags(DMA0,20)&kEDMA_DoneFlag)==kEDMA_DoneFlag)
	{
		DMA0->CINT = 20;
		DMA0->CERR = 20;
		DMA0->CDNE = 20;
	}

	if((EDMA_GetChannelStatusFlags(DMA0,4)&kEDMA_DoneFlag)==kEDMA_DoneFlag)
	{
		DMA0->CINT = 4;
		DMA0->CERR = 4;
		DMA0->CDNE = 4;		

		CompleteIsrProcess();
	}
}

void DMA3_DMA19_IRQHandler(void)
{
    if ((EDMA_GetChannelStatusFlags(DMA0, 3U) & kEDMA_InterruptFlag) != 0U)
    {
		DMA0->CINT = 3;
		DMA0->CERR = 3;
		DMA0->CDNE = 3;

		if((DMA0->TCD[3].CITER_ELINKNO & (~0x8000)) <= \
			((DMA0->TCD[3].BITER_ELINKNO & (~0x8000))>>1))
		{
			AudioOUTHandler(0);
		}
		else
		{
			AudioOUTHandler(1);
		}
    }
	if((EDMA_GetChannelStatusFlags(DMA0, 19U) & kEDMA_InterruptFlag) != 0U)
	{
		DMA0->CINT = 19;
		DMA0->CERR = 19;
		DMA0->CDNE = 19;

		if((DMA0->TCD[19].CITER_ELINKNO & (~0x8000)) <= \
			((DMA0->TCD[19].BITER_ELINKNO & (~0x8000))>>1))
		{
			AudioINHandler(0);
		}
		else
		{
			AudioINHandler(1);
		}	
	}
}

uint32_t SAI1_TCSR_FRF=0, SAI1_TCSR_FWF_=0;

void SAI1_IRQHandler(void)
{
    if (SAI1->TCSR & I2S_TCSR_FEF_MASK)
    {
        SAI_TxClearStatusFlags(SAI1, kSAI_FIFOErrorFlag);

        SAI_TxSoftwareReset(SAI1, kSAI_ResetTypeFIFO);
    }

    if (SAI1->TCSR & I2S_TCSR_FRF_MASK)
    {
		SAI1_TCSR_FRF++;
    }

    if (SAI1->TCSR & I2S_TCSR_FWF_MASK)
    {
		SAI1_TCSR_FWF_++;
    }
	__NOP();
}
