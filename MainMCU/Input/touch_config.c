/*
 * 读写 Flash 中选择触摸配置的标志。
 * Reads and writes the flash flag that selects the touch configuration.
 */

#include "touch_config.h"

static __attribute__((aligned(4))) uint8_t FlashTouchFlagString[sizeof(TouchFlagString)];

uint32_t GetTouchConfig(void)
{
	PageRead(TOUCH_FLAG_ADDER, sizeof(TouchFlagString), (uint8_t *)FlashTouchFlagString);
	int i = 0;
	for(i=0;i<sizeof(TouchFlagString);i++)
	{
		if(TouchFlagString[i] != FlashTouchFlagString[i])
		{
			__NOP();
			break;
		}
	}
	if(i == sizeof(TouchFlagString))
	{
		return 0;
	}
	else
	{
		return 1;
	}
}

void SetTouchConfig(uint32_t OldOrNew)
{
	if(1 == OldOrNew)
	{
		EraseSectorRT(TOUCH_FLAG_ADDER);
	}
	else if(0 == OldOrNew)
	{
		FlashAnyWrite(TouchFlagString, TOUCH_FLAG_ADDER, sizeof(TouchFlagString));
	}
	else
	{
		EraseSectorRT(TOUCH_FLAG_ADDER);
	}
}
