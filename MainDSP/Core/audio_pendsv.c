/*
 * 配置并触发 PendSV 中断，在其中执行 DSP 音频处理。
 * Configures and triggers the PendSV interrupt that runs DSP audio processing.
 */

#include "app.h"
#include "audio_pendsv.h"
#include "audio_profile.h"

#define  NVIC_INT_CTRL      0xE000ED04
#define  NVIC_PENDSV_SET    0x10000000
#define  NVIC_SYSPRI2       0xE000ED20
#define  NVIC_PENDSV_PRI    0x000000FF
#define  MEM32(addr)        *(volatile unsigned long *)(addr)
#define  MEM8(addr)         *(volatile unsigned char *)(addr)

#ifdef AMPERO_AUDIO_PROFILE
volatile AudioProfileSnapshot audio_profile;
volatile uint32_t audio_profile_ready_cycle;
volatile uint32_t audio_profile_overlapping_irqs;
#endif

void Init_PendSV(void)
{
#ifdef AMPERO_AUDIO_PROFILE
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    audio_profile.version = 1;
    audio_profile.core_hz = SystemCoreClock;
    audio_profile.period_cycles = (uint32_t)((uint64_t)SystemCoreClock * AUDIO_HALF_FRAME_LEN / 44100u);
    if (!(DWT->CTRL & DWT_CTRL_NOCYCCNT_Msk)) {
        DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
        audio_profile.enabled = (DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) != 0;
    }
#endif
	NVIC_SetPriority(PendSV_IRQn, 5);
}

void trigger_PendSV(void)
{
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

uint64_t audioProcessTime = 0;

void PendSV_Handler(void)
{
	uint64_t process_start_us = GetTimeCun_u64();
	Processmain();
	audioProcessTime = GetTimeCun_u64()-process_start_us;
}
