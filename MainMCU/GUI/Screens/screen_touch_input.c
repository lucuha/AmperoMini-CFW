/*
 * 将输入消息转换为 emWin 触摸状态并处理快调控件的触摸操作。
 * Translates input messages into emWin touch states and handles gestures on quick adjustment controls.
 */

#include "screen_touch_input.h"

#define MY_MESSAGE_1 (WM_USER + 0)

uint8_t g_touchKnobFlag = 0;

void TouchTypeProcess(void *Message, GUI_PID_STATE *touchState)
{
	t_msg *msg = (t_msg *)Message;

	touchState->x = ((int)(msg->u64.time & 0x0000ffff));
	touchState->y = 480 - (int)(msg->u64.time >> 16);
	touchState->Pressed = msg->u64.val;
	touchState->Layer = msg->u64.spec;
	if (g_touchKnobFlag == 0) {
		GUI_TOUCH_StoreStateEx(touchState);
	} else {
		if (touchState->Pressed == 0) {
			GUI_TOUCH_StoreStateEx(touchState);
		}
	}
}

uint32_t g_first_pressed_time;
uint32_t g_first_unpressed_time;

uint8_t  CommonTouchUserFunc(const GUI_PID_STATE * pState, WM_HWIN *hWinWork, const uint16_t (*RectXY)[4], uint8_t offset)
{
	uint8_t knob_index;
	uint32_t now_ms = GetSysTime();
	WM_HWIN hWin = *hWinWork;
	/* WM_SendMessage dispatches synchronously; own the payload here. */
	WM_MESSAGE TouchUserMsg = {0};
	static uint8_t konb_id = 0xff;
	static uint8_t konb_id_pre = 0xff;
	static uint8_t konb_state = 0; 
	static int x_temp;
	uint8_t gesture_code = 0xff;

	if (konb_state != 4) {
		for (knob_index = 0; knob_index < 3 ; knob_index++) {
			if ((pState->x >= RectXY[knob_index + offset][0]) &&
				(pState->x <= RectXY[knob_index + offset][2]) &&
				(pState->y >= RectXY[knob_index + offset][1]) &&
				(pState->y <= RectXY[knob_index + offset][3])){
				konb_id = knob_index;
				g_touchKnobFlag = 1;
				break;
			} else {
				g_touchKnobFlag = 0;
				konb_id = 0xff;
			}
		}
	}

	if (konb_id != 0xff) {
		if (konb_id_pre == konb_id) {
			if (konb_state == 0) {
				if (pState->Pressed == 1) {
					konb_state = 1;
					x_temp = pState->x;
					g_first_pressed_time = GetSysTime();
				} else {
					g_touchKnobFlag = 0;
				}				
			} else if (konb_state == 1) {
				if (pState->Pressed == 1) {	
					#if(TOUCH_MOVE_FUNC == 1)
					if ((x_temp + Filter_data) < pState->x) {
						x_temp = pState->x;
						konb_state = 4;
						gesture_code = MSG_ADD;
					} else if ((x_temp - Filter_data) > pState->x) {
						x_temp = pState->x;
						konb_state = 4;
						gesture_code = MSG_SUB;
					} else 
					#endif

					if ((now_ms - g_first_pressed_time) == LONGTAPTIME) {
						gesture_code = MSG_LONGTAP;
						konb_state = 1;
					} else {
						konb_state = 1;
					}				
				} else if (pState->Pressed == 0) {
					g_touchKnobFlag = 0;
					if ((now_ms - g_first_pressed_time) < SHORTTAPTIME) {
						g_first_unpressed_time = now_ms;
						konb_state = 0;
						gesture_code = MSG_TAP;
					} else if ((now_ms - g_first_pressed_time) > LONGTAPTIME) {
						konb_state = 0;
					}
				}
			}

			#if(TOUCH_MOVE_FUNC == 1)
			else if (konb_state == 4) {
				if (pState->Pressed == 1) {
					if (x_temp < pState->x) {
						x_temp = pState->x;
					    gesture_code = MSG_ADD;
					} else if (x_temp > pState->x) {
						x_temp =  pState->x;
						gesture_code = MSG_SUB;					
					}
				} else if (pState->Pressed == 0) {
					g_touchKnobFlag = 0;
					konb_state = 0;					
				}
			}
			#endif
		} else {
			if (pState->Pressed == 1) {
				konb_state = 1;
				x_temp = pState->x;
				g_first_pressed_time = GetSysTime();
			} else {
				g_touchKnobFlag = 0;
				konb_state = 0;
			}			
		}

		if (gesture_code != 0xff) {
			if ((pState->x >= RectXY[konb_id + offset][0]) &&
				(pState->x <= RectXY[konb_id + offset][2])) {
				if ((konb_id == 0)&&pState->x < RectXY[konb_id + offset][0]+2) {
					TouchUserMsg.Data.v = 0;
				} else if((konb_id == 2)&&pState->x > RectXY[konb_id + offset][2]-2) {
					TouchUserMsg.Data.v = 100;
				} else {
					TouchUserMsg.Data.v = (pState->x - RectXY[konb_id + offset][0])*100/(RectXY[konb_id + offset][2] - RectXY[konb_id + offset][0]);
				}
			} else if ((pState->x < RectXY[konb_id + offset][0])) {
				TouchUserMsg.Data.v = 0;
			} else if ((pState->x > RectXY[konb_id + offset][2])) {
				TouchUserMsg.Data.v = 100;
			}

			TouchUserMsg.MsgId = MY_MESSAGE_1 + gesture_code + konb_id*4;

			if (hWin == WM_GetActiveWindow()) {
				WM_SendMessage(hWin, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;

	return 0;
}

uint16_t TouchClickChangeQAKvalueFunc(TouchClickMessage touchClickMsg)
{
	uint16_t next_value = touchClickMsg.curValue;

	if ((touchClickMsg.curPlaceX - touchClickMsg.leftPointX) > (touchClickMsg.touchLength / 2))
	{
		next_value++;
		if (next_value >= touchClickMsg.maxSetValue) 
		{
			next_value = touchClickMsg.maxSetValue;
		}
	}
	else
	{
		next_value--;
		if ((next_value <= touchClickMsg.minSetValue) | (next_value >= touchClickMsg.maxSetValue)) 
		{
			next_value = touchClickMsg.minSetValue;
		}
	}			

	return next_value;
}
