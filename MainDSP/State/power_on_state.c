/*
 * 提供 DSP 开机状态的空回调。
 * Provides placeholder callbacks for the DSP startup state.
 */

#include "power_on_state.h"

void PowerOn1ms(void)
{
}

void PowerOnInit(void)
{
	return;
}

void PowerOnDeInit(void)
{
}

uint32_t PowerOnProcess(void * Message, uint8_t flag)
{
	t_msg *msg = (t_msg *)Message;

	return 0;
}
