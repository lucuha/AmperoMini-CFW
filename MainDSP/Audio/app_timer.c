/*
 * 维护 DSP 应用的定时计数并提供毫秒延时。
 * Maintains the DSP application timer count and provides a millisecond delay.
 */

#include "app.h"

__IO uint32_t timer_count;

void delay_ms(uint32_t ms)
{
    uint32_t count = timer_count;

	while((timer_count - count) < (ms*100))
    {
        __NOP();
    }
}

void timer_ISR(int sig_int)
{    
    timer_count++;
}

void init_timer(void)
{
}

void deinit_timer(void)
{
}
