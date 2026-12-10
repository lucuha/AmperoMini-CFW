/*
 * 提供 DSP 正常工作状态的空回调。
 * Provides placeholder callbacks for the normal DSP operating state.
 */

#include "normal_operation_state.h"

void NormalWorking1ms(void)
{
}

void NormalWorkingInit(void)
{
}

void NormalWorkingDeInit(void)
{
}

uint32_t NormalWorkingProcess(void * Message, uint8_t flag)
{
	t_msg  *msg = (t_msg *)Message;

	return 0;
}
