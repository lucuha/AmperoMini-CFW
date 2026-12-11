/*
 * 按踏板开关的功能分配处理脚踏按键事件。
 * Handles footswitch events according to the assigned switch functions.
 */

#include "fs_process.h"
#include "key.h"

uint32_t FS_Process(void *Message)
{
	static U8 Double_Hold_flag = 0xff;
	uint16_t CTRL_Fun = 0;
	uint16_t FS_Fun = 0;
	uint16_t CTRL_TAP_Fun;
	t_msg *msg = (t_msg *)Message;

	if (msg->u64.type == KEY_TYPE)
	{
		GetCTRL_Fun(&CTRL_Fun);
		GetCTRL_TAP_Fun(&CTRL_TAP_Fun);
		if (msg->u64.id == KEY_FS_ID_1)
		{
			if (msg->u64.val == key_pressed_released)
			{
				FS_FUN_Proces(0, 0, msg->u64.time);
			}
			else if (msg->u64.val == key_pressed)
			{
				Double_Hold_flag = 0;
			}
			else if (msg->u64.val == key_short_held && Double_Hold_flag == 0)
			{
#ifdef AMPERO_FLEX_PRIMARY
                GetFS_Fun(FSNUM_FS1TAP,&FS_Fun);
                if(FS_Fun!=FS_PATCH_DEC) return 0;
#endif
				if (HardwareParamter.FsMode[0] == 0)
				{
					HardwareParamter.FsMode[0] = 1;
				}
				else
				{
					HardwareParamter.FsMode[0] = 0;
				}
			}
			else if (msg->u64.val == key_long_held && Double_Hold_flag == 0)
			{
			}
		}
		else if (msg->u64.id == KEY_FS_ID_2)
		{
			if (msg->u64.val == key_pressed_released)
			{
				FS_FUN_Proces(0, 2, msg->u64.time);
			}
			else if (msg->u64.val == key_pressed)
			{
				Double_Hold_flag = 0;
			}
			else if (msg->u64.val == key_short_held && Double_Hold_flag == 0)
			{
				GetFS_Fun(FSNUM_FS2HOLD, &FS_Fun);
				if (HardwareParamter.FsMode[1] == 0)
				{
					HardwareParamter.FsMode[1] = 1;
				}
				else
				{
					HardwareParamter.FsMode[1] = 0;
				}
			}
			else if (msg->u64.val == key_long_held && Double_Hold_flag == 0)
			{
			}
		}
		else if (msg->u64.id == KEY_EXP_ID_L)
		{
			if (msg->u64.val == key_pressed)
			{
				GetFS_Fun(FSNUM_LFSTAP, &FS_Fun);
				FS_L_R_FUN_Proces(0, 11, msg->u64.time);
			}
		}
		else if (msg->u64.id == KEY_EXP_ID_R)
		{
			if (msg->u64.val == key_pressed)
			{
				GetFS_Fun(FSNUM_RFSTAP, &FS_Fun);
				FS_L_R_FUN_Proces(0, 13, msg->u64.time);
			}
		}
	}
	else if (msg->u64.type == DOUBLE_KEY_TYPE)
	{
		if (msg->u64.val == key_pressed_released)
		{
			Double_Hold_flag = 0;
			StateSele(TUNER_WORK_STATE);
		}
		else if (msg->u64.val == key_short_held)
		{
			Double_Hold_flag = 0;
			StateSele(LOOP_WORK_STATE);
		}
		else
		{
			Double_Hold_flag = 1;
		}
	}

	return 0;
}
