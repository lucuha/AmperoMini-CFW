/*
 * 逐帧绘制开机动画并处理启动界面的状态切换。
 * Draws the startup animation frame by frame and handles the startup screen transition.
 */

#include "power_on_screen.h"

void PowerOn1ms(void)
{
}

void PowerOnInit(void)
{
    /* The state machine opens Home as soon as the audio/DSP setup returns.
       Never wait for animation frames or forward startup touches to Home. */
    AudioInit((HardwareParamter_t *)&HardwareParamter, NULL);
}

void PowerOnDeInit(void)
{
}

uint32_t PowerOnProcess(void * Message, uint8_t flag)
{
	t_msg *msg = (t_msg *)Message;

	if(msg->u64.type == TOUCH_TYPE)
	{
		GUI_PID_STATE State;
		State.x = ((int)(msg->u64.time&0x0000ffff));
		State.y = 480-(int)(msg->u64.time>>16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;

		GUI_TOUCH_StoreStateEx(&State);

		GUI_Exec();	
	}

	return 0;
}
