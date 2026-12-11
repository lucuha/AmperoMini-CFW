/*
 * 显示当前预设和电平并处理首页的控制输入。
 * Shows the current preset and signal levels and handles home screen controls.
 */

#include "preset_home_screen.h"

#include <string.h>
#include "app_state_machine.h"
#include "app_message.h"
#include "audio.h"
#include "key.h"
#include "time.h"
#include "FS_FunDef.h"
#include "exp_process.h"
#include "exp_target_control.h"
#include "fs_process.h"
#include "screen_touch_input.h"
#include "ui_text_and_theme.h"
#include "DIALOG.h"
#ifdef AMPERO_FLEX_PRIMARY
#include "flexible_preset.h"
#include "flexible_preset_screen.h"
#include <stdio.h>
#include "flex_swipe.h"
#endif

WM_HWIN hWinNormalWorking;
uint8_t is_SWIPELIST_scrolling = 0;
WM_HWIN scrolling_SWIPELIST_item;
GUI_RECT scrolling_SWIPELIST_rect;

#define ID_WINDOW_0     (GUI_ID_USER + 0x00)

#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_2 (GUI_ID_USER + 0x03)
#define ID_BUTTON_3 (GUI_ID_USER + 0x04)
#define ID_BUTTON_LOCK (GUI_ID_USER + 0x05)
#define ID_BUTTON_5 (GUI_ID_USER + 0x06)
#define ID_BUTTON_6 (GUI_ID_USER + 0x07)

#define ID_TEXT_BPM (GUI_ID_USER + 0x12)
#define ID_TEXT_4 (GUI_ID_USER + 0x15)
#define ID_TEXT_5 (GUI_ID_USER + 0x16)
#define ID_TEXT_6 (GUI_ID_USER + 0x17)

#define ID_PROGBAR_0 (GUI_ID_USER + 0x21)
#define ID_PROGBAR_1 (GUI_ID_USER + 0x22)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x23)

#define ID_SWIPELIST_0          (GUI_ID_USER + 0x31)
#define ID_SWIPELIST_1          (GUI_ID_USER + 0x32)
#define ID_SWIPELIST_2          (GUI_ID_USER + 0x33)
#define ID_SWIPELIST_3          (GUI_ID_USER + 0x34)
#define ID_SWIPELIST_4          (GUI_ID_USER + 0x35)
#define ID_SWIPELIST_5          (GUI_ID_USER + 0x36)
#define ID_SWIPELIST_6          (GUI_ID_USER + 0x37)
#define ID_SWIPELIST_7          (GUI_ID_USER + 0x38)
#define ID_SWIPELIST_8          (GUI_ID_USER + 0x39)

#define ID_TEXT_IN               		(GUI_ID_USER + 0x3C)
#define ID_TEXT_OUT               		(GUI_ID_USER + 0x3D)
#define ID_PROGBAR_IN            		(GUI_ID_USER + 0x3E)
#define ID_PROGBAR_OUTLEFT            	(GUI_ID_USER + 0x3F)
#define ID_PROGBAR_OUTRIGHT            	(GUI_ID_USER + 0x40)
#define ID_BUTTON_INPUT          	    (GUI_ID_USER + 0x41)
#define ID_BUTTON_OUTPUT_LEFT          	(GUI_ID_USER + 0x42)
#define ID_BUTTON_OUTPUT_RIGHT         	(GUI_ID_USER + 0x43)

#define ID_TEXT_PRSET 				(GUI_ID_USER + 0x44)
#define ID_SLIDER_PRSET             (GUI_ID_USER + 0x45)
#define ID_TEXT_CTRL 				(GUI_ID_USER + 0x46)

#define MY_MESSAGE_1 (WM_USER + 0)
#define MY_MESSAGE_2 (WM_USER + 1)
#define MY_MESSAGE_3 (WM_USER + 2)
#define MY_MESSAGE_4 (WM_USER + 3)
#define MY_MESSAGE_5 (WM_USER + 4)
#define MY_MESSAGE_6 (WM_USER + 5)
#define MY_MESSAGE_7 (WM_USER + 6)
#define MY_MESSAGE_8 (WM_USER + 7)
#define MY_MESSAGE_9 (WM_USER + 8)
#define MY_MESSAGE_10 (WM_USER + 9)
#define MY_MESSAGE_11 (WM_USER + 10)
#define MY_MESSAGE_12 (WM_USER + 11)

extern GUI_CONST_STORAGE GUI_BITMAP bmamp_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmcab_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmdly_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmeq_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx1_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx2_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx3_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmnr_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmrvb_n;
extern GUI_CONST_STORAGE GUI_BITMAP bmvolume;
extern GUI_CONST_STORAGE GUI_BITMAP bmXX;
extern GUI_CONST_STORAGE GUI_BITMAP bmpatch_tempo;
static const uint16_t Rect1XY[3][4] ={
	{20,86,20+300,86+64},
	{326,86,326+454,86+64},
	{118, 308, 118+564, 308+52}
};
static const uint16_t Line1XY[3][4] ={
	{170,98,170,138},
	{496,98,496,138},
	{628,98,628,138}
};

static const uint16_t FocusRectXY[5][4] =
{
	{331,94,330 + 292, 94 + 48},
	{116,156,568 + 116, 204 + 156},
	{20,420-50,20+246,420+50},
	{276,420-50,276+246,420+50},
	{532,420-50,532+246,420+50}
};

static const uint16_t FocusRectXY_mapped[3][4] =
{
	{66, 420 - 50, 20 + 246, 420 + 50},
	{276, 420 - 50, 276 + 246, 420 + 50},
	{532, 420 - 50, 722, 420 + 50}
};

static const char *AlgorithmModule[] =
{
	"FX1  ", "FX2  ", "AMP  ", "NR  ", "CAB  ", "EQ  ", "FX3  ", "DLY  ", "RVB  "
};

static GUI_CONST_STORAGE GUI_BITMAP *bitmap[] = { &bmfx1_n, &bmfx2_n ,&bmamp_n, &bmnr_n,
&bmcab_n, &bmeq_n ,&bmfx3_n ,&bmdly_n ,&bmrvb_n ,&bmvolume, &bmpatch_tempo, &bmXX };

uint8_t UiRedrawFlag = 0xff;
uint32_t Normal_BackState = NORMAL_WORKING_STATE;
uint8_t ListBox_index = 0;
uint8_t ListBox_index_pre = 0;
uint32_t Btn4TapTime;
uint32_t Btn4TapFlag;

uint16_t FS_Fun = 0xFF;
uint8_t MIDI_CTRL1;
uint8_t MIDI_CTRL2;
uint8_t MIDI_CTRL3;
uint8_t SliderClickFlag = 0;
uint8_t KnobChangePatchFlag = 0;
static uint8_t PatchChangeDelay = 0;
uint16_t NormalWorkDisplayCnt = 0;
TouchClickMessage Normal_touchClickMsg;
GUI_PID_STATE State;

char str[120];
static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] = {
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x64, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_0, 20, 0, 180, 80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_1, 213, 0, 180, 80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_2, 407, 0, 180, 80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_3, 600, 0, 180, 80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_LOCK, 332, 95, 290, 46, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_5, 20, 156, 88, 204, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_6, 692, 156, 88, 204, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_BPM, 628, 98, 146, 40, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_4, 33, 368, 220, 44, 0, 0x0, 0  },
{ TEXT_CreateIndirect, "", ID_TEXT_5, 290, 368, 220, 44, 0, 0x0, 0  },
{ TEXT_CreateIndirect, "", ID_TEXT_6, 545, 368, 220, 44, 0, 0x0, 0  },

{ PROGBAR_CreateIndirect, "", ID_PROGBAR_0, 33, 415, 220, 50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_1, 290, 415, 220, 50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_2, 545, 415, 220, 50, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_OUT,  22, 86, 62, 64, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "",ID_TEXT_IN , 172, 86, 62, 64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_INPUT  , 302, 114, 8, 8, 0, 0x0, 0},
{ BUTTON_CreateIndirect, "", ID_BUTTON_OUTPUT_LEFT , 152, 121, 8, 8, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_OUTPUT_RIGHT, 152, 107, 8, 8, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_IN      , 232, 114, 68, 8, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_OUTLEFT ,  82, 121, 68, 8, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_OUTRIGHT,  82, 107, 68, 8, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_PRSET	, 118, 158, 564, 150, 0, 0x0, 0  },
{ SLIDER_CreateIndirect, "", ID_SLIDER_PRSET, 118, 308, 564, 52, 0, 0x0, 18  },

{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_0, 24, 93, 263+100, 270, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_1, 24, 93 + 48, 263+100, 270 - 48, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_2, 287+100, 98, 200, 266, 0, 0, 0},

{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_3, 273-55, 93, 263+100, 48, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_4, 273-55, 93 + 48, 263+100, 270 - 48, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_5, 287 + 273 - 24+100-55, 99, 200, 266, 0, 0x0, 0 },

{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_6, 273 + 256 - 14-100, 93, 263+100, 48, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_7, 273 + 256 - 14-100, 93 + 48, 263+100, 270 - 48, 0, 0x0, 0 },
{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_8, 287 + 98-100-15-55, 99, 200, 266, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_CTRL,  0,   160, 800, 160,0, 0x0, 0 },
};

uint32_t first_pressed_time;
uint32_t first_unpressed_time;
uint32_t twice_pressed_time;
uint32_t TouchHoldTime = 0;
uint8_t TouchKnobFlag = 0;
static uint8_t LongTapMsgFlag = 0;

#ifdef AMPERO_FLEX_PRIMARY
static FlexSwipe home_swipe;
static FlexWireChain home_draft;
static unsigned home_slot,home_knob,home_start,home_dirty;
static uint32_t home_bank,home_next;
static uint16_t home_learn_seen[FLEX_WIRE_SLOTS];

static void HomeSwipeTick(uint32_t now,int flush)
{
    if(!home_dirty || (!flush && (int32_t)(now-home_next)<0)) return;
    home_dirty=0;
    home_next=now+30;
    if(GetBankNum()!=home_bank) return;
    unsigned rc=FlexPrimaryLiveSlot(&home_draft,home_slot);
    UiRedrawFlag=0xff;
    if(rc!=FLEX_WIRE_OK) {
        home_swipe.state=FLEX_SWIPE_IGNORE;
        TEXT_SetText(WM_GetDialogItem(hWinNormalWorking,ID_TEXT_5),"Live edit failed");
    }
}

static int HomeSwipeTouch(const GUI_PID_STATE *p,uint32_t now)
{
    if(home_swipe.state==FLEX_SWIPE_IDLE) {
        if(!p->Pressed || SliderClickFlag || Normal_BackState!=NORMAL_WORKING_STATE) return 0;
        for(unsigned i=0;i<FLEX_QUICK_COUNT;++i) {
            const uint16_t *rect=FocusRectXY[i+2];
            if(p->x<rect[0] || p->x>rect[2] || p->y<rect[1] || p->y>rect[3]) continue;
            if(FlexPrimaryGetDraft(&home_draft)!=FLEX_WIRE_OK ||
               !FlexQuickResolve(&home_draft,i,&home_slot,&home_knob)) return 0;
            home_swipe=(FlexSwipe){p->x,p->y,FLEX_SWIPE_WAIT};
            home_start=home_draft.slots[home_slot].knobs[home_knob];
            home_bank=GetBankNum();
            home_next=now;
            return 0; /* Ordinary tap/hold still reaches the stock recognizer. */
        }
    } else if(!p->Pressed) {
        unsigned state=home_swipe.state;
        HomeSwipeTick(now,1);
        home_swipe.state=FLEX_SWIPE_IDLE;
        return state!=FLEX_SWIPE_WAIT;
    } else {
        int dx=flex_swipe_move(&home_swipe,p->x,p->y);
        if(GetBankNum()!=home_bank) {
            home_dirty=0;
            home_swipe.state=FLEX_SWIPE_IGNORE;
        }
        if(home_swipe.state==FLEX_SWIPE_DRAG) {
            FlexWireSlot *s=&home_draft.slots[home_slot];
            unsigned lo=FlexPresetKnobMin(s,home_knob), hi=FlexPresetParamMax(s,home_knob);
            if(hi>UINT16_MAX) hi=UINT16_MAX;
            int32_t value;
            if(home_knob==FlexLearnKnob(s->category,s->model)) {
                /* LEARN is a trigger, not a continuous slider. Latch at most
                 * one transition per gesture; crossing back must not retrigger. */
                if(dx<24 && dx>-24) return 1;
                value=dx>0?hi:lo;
                home_swipe.state=FLEX_SWIPE_IGNORE;
            } else value=flex_swipe_value(home_start,lo,hi,220,dx);
            if(FlexPresetChangeValue(s,home_knob,value)) home_dirty=1;
        }
        return home_swipe.state!=FLEX_SWIPE_WAIT;
    }
    return 0;
}
#endif

uint8_t  TouchUserFunc(GUI_PID_STATE * pState)
{
	uint8_t i;
	uint32_t Time = GetSysTime();
	/* WM_SendMessage dispatches synchronously; own the payload here. */
	WM_MESSAGE TouchUserMsg = {0};
	static uint8_t konb_id = 0xff;
	static uint8_t konb_id_pre = 0xff;
	static uint8_t konb_state = 0;
	static int x_temp;
	uint8_t send_msg = 0xff;
    static uint8_t SliderEnableFlag = 1;
    WM_HWIN hItem;
#ifdef AMPERO_FLEX_PRIMARY
    if(HomeSwipeTouch(pState,Time)) {
        konb_state=0;
        konb_id_pre=0xff;
        LongTapMsgFlag=0;
        TouchKnobFlag=pState->Pressed!=0;
        return 0;
    }
#endif

	if(konb_state != 4)
	{
		for(i = 0; i<3 ; i++)
		{
			if((pState->x>=FocusRectXY[i+2][0])
				&&(pState->x<=FocusRectXY[i+2][2])
				&&(pState->y>=FocusRectXY[i+2][1])
				&&(pState->y<=FocusRectXY[i+2][3]))
			{
				konb_id = i;
				break;
			}
			else
			{
				konb_id = 0xff;
			}
		}
	}
	if(konb_id!=0xff)
	{
		if(konb_id_pre == konb_id)
		{
			if(konb_state == 0)
			{
                LongTapMsgFlag = 0;
				if(pState->Pressed == 1)
				{
					konb_state = 1;
					x_temp = pState->x;
					first_pressed_time = GetSysTime();
				}
			}
			else if(konb_state == 1)
			{
				if(pState->Pressed == 1)
				{	
					#if(TOUCH_MOVE_FUNC == 1) && !defined(AMPERO_FLEX_PRIMARY)
					if((x_temp+Filter_data) < pState->x)
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_ADD;
					}
					else if((x_temp-Filter_data) > (pState->x))
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_SUB;
					}
					#endif
					TouchHoldTime = Time - first_pressed_time;
					if(TouchHoldTime>=(LONGTAPTIME_SPECIAL-33) &&TouchHoldTime<=(LONGTAPTIME_SPECIAL+33))
					{
						if(konb_state!=4)
						{
							if(LongTapMsgFlag == 0)
							{
								if(TouchKnobFlag == 0)
								{
									pState->Pressed = 0;
									GUI_TOUCH_StoreStateEx(pState);
								}
								send_msg = MSG_LONGTAP;
								LongTapMsgFlag = 1;
							}
							konb_state = 1;
						}
					}
					else if(konb_state!=4)
					{
						konb_state = 1;
					}				
				}
				else if(pState->Pressed == 0)
				{
                    int was_long=LongTapMsgFlag;
                    LongTapMsgFlag = 0;
					if(!was_long && (Time - first_pressed_time)< SHORTTAPTIME_SPECIAL)
					{
						first_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if(was_long || (Time - first_pressed_time) >= SHORTTAPTIME_SPECIAL)
					{
						konb_state = 0;
					}
				}
			}
			#if(TOUCH_MOVE_FUNC == 1) && !defined(AMPERO_FLEX_PRIMARY)
			else if(konb_state == 4)
			{
				if(pState->Pressed == 1)
				{
					if(x_temp < ( pState->x))
					{
						x_temp = pState->x;
					    send_msg = MSG_ADD;
					}
					else if(x_temp > ( pState->x))
					{
						x_temp =  pState->x;
						send_msg = MSG_SUB;
					}
				}
				else if(pState->Pressed == 0)
				{
                     LongTapMsgFlag = 0;
					konb_state = 0;
				}
			}
			#endif
		}
		else
		{
			if(pState->Pressed == 1)
			{
				konb_state = 1;
				x_temp = pState->x;
				first_pressed_time = GetSysTime();
			}
			else
			{
                LongTapMsgFlag = 0;
				konb_state = 0;
			}
		}
		if(send_msg!=0xff)
		{
            if(SliderEnableFlag == 1)
            {
                hItem = WM_GetDialogItem(hWinNormalWorking, ID_SLIDER_PRSET);
                WM_DisableWindow(hItem);
                SliderEnableFlag = 0;
            }
			if((pState->x>=FocusRectXY_mapped[konb_id][0])
				&&(pState->x<=FocusRectXY_mapped[konb_id][2]))
			{
				TouchUserMsg.Data.v = (pState->x-FocusRectXY_mapped[konb_id][0])*100/(FocusRectXY_mapped[konb_id][2]-FocusRectXY_mapped[konb_id][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if((pState->x < FocusRectXY_mapped[konb_id][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if((pState->x > FocusRectXY_mapped[konb_id][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_1+send_msg+konb_id*4;

			if(WM_GetActiveWindow()==hWinNormalWorking)
			{
				WM_SendMessage(hWinNormalWorking, &TouchUserMsg);
                TouchKnobFlag = 1;
			}
		}
		else
		{			
            if(SliderEnableFlag == 0)
            {
                hItem = WM_GetDialogItem(hWinNormalWorking, ID_SLIDER_PRSET);
                WM_EnableWindow(hItem);
                SliderEnableFlag = 1;
            }
		}
	}
	else
	{		
        if(SliderEnableFlag == 0)
        {
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_SLIDER_PRSET);
            WM_EnableWindow(hItem);
            SliderEnableFlag = 1;
        }
        TouchKnobFlag = 0;
	}
    if(pState->Pressed == 0)
    {
         LongTapMsgFlag = 0;
         TouchKnobFlag = 0;
    }
	konb_id_pre = konb_id;

	return 0;
}

static int _DrawSkinFlex_LOCKBTN(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	 char acBuffer[30];
	 GUI_RECT Rect;
	 switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
	GUI_SetPenSize(3);
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
		GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	}
	else
	{
		GUI_SetColor(SetUserColor(COLOR_BTN_UNPRESSED_LOCK));
		GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);		
	}
	GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_LOCK));
	GUI_DrawRoundedRect(pDrawItemInfo->x0-2, pDrawItemInfo->y0-2, pDrawItemInfo->x1+2, pDrawItemInfo->y1+2, 3);
	break;
	case WIDGET_ITEM_DRAW_TEXT:
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_DEEPDARK));
	}
	else
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_LOCK));
	}
	GUI_SetFont(&GUI_FontHotone_Ampero_Lock);
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0+9; 
	Rect.y0 = pDrawItemInfo->y0-10;
	Rect.x1 = pDrawItemInfo->x0+9+26;
	Rect.y1 = pDrawItemInfo->y1;
	GUI_DispStringInRect("0", &Rect, GUI_TA_VCENTER|GUI_TA_HCENTER);
	BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_DEEPDARK));
	}
	else
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_LOCK));
	}
	GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0
	+ 26+9
	+1;
	Rect.y0 = pDrawItemInfo->y0;
	Rect.x1 = pDrawItemInfo->x1;
	Rect.y1 = pDrawItemInfo->y1;
	GUI_DispStringInRect(acBuffer, &Rect, GUI_TA_VCENTER|GUI_TA_HCENTER);
	break;
	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static int _DrawSkinFlex_BTN(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(BUTTON_GetBkColor(pDrawItemInfo->hWin,BUTTON_CI_PRESSED));
		GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
	}
	else
	{
		GUI_SetColor(BUTTON_GetBkColor(pDrawItemInfo->hWin,BUTTON_CI_UNPRESSED));
		GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);		
	}
	break;

	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static int _DrawSkinFlex_INOUTLEVEL_PRO(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
  GUI_RECT                Rect;
  GUI_RECT                UserRect;

  switch (pDrawItemInfo->Cmd) {
  case WIDGET_ITEM_CREATE:
    return PROGBAR_DrawSkinFlex(pDrawItemInfo);
  case WIDGET_ITEM_DRAW_BACKGROUND:
    WM_GetClientRectEx(pDrawItemInfo->hWin, &Rect);
	GUI_Clear();
	GUI_SetColor(0x000e0e0e);
    GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
    Rect.x0 += 2;
    Rect.x1 -= 2;
    GUI_DrawGradientRoundedH(Rect.x0, Rect.y0, ((Rect.x1-Rect.x0)*1/2), Rect.y1,2,GUI_GREEN,0x0000FF11);
    GUI_DrawGradientH(((Rect.x1-Rect.x0)*1/2)-3, Rect.y0, ((Rect.x1-Rect.x0)*3/4), Rect.y1,0x0000FF11,0x0000FFFF);

    GUI_DrawGradientH(((Rect.x1-Rect.x0)*3/4), Rect.y0, ((Rect.x1-Rect.x0)*29/30), Rect.y1,0x0000FFFF,0x0000EEFF);
    GUI_DrawGradientRoundedH(((Rect.x1-Rect.x0)*29/30)-3, Rect.y0, Rect.x1, Rect.y1,2,0x0000EEFF,GUI_RED);
    UserRect.x0 = pDrawItemInfo->x0;
    UserRect.y0 = pDrawItemInfo->y0;
    UserRect.x1 = pDrawItemInfo->x1;
    UserRect.y1 = pDrawItemInfo->y1;
    WM_SetUserClipRect(&UserRect);
    GUI_SetColor(0x00212426);
    GUI_AA_FillRoundedRect(Rect.x0, Rect.y0, Rect.x1, Rect.y1,2);
    WM_SetUserClipRect(NULL);
    return 0;
  case WIDGET_ITEM_DRAW_FRAME:
    return 0;
  default:
    return PROGBAR_DrawSkinFlex(pDrawItemInfo);
  }
}

static int _DrawSkinFlex_SLIDER(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
    GUI_RECT Rect;
    uint8_t data[18];
	switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_TICKS:
        Rect.x0 = pDrawItemInfo->x0;
        Rect.y0 = pDrawItemInfo->y0;
        Rect.x1 = pDrawItemInfo->x1;
        Rect.y1 = pDrawItemInfo->y1;
		SLIDER_GetUserData(pDrawItemInfo->hWin,data,18);
        GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));	
        GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
        GUI_SetTextMode(GUI_TM_TRANS);
        GUI_DispStringInRect((char *)data, &Rect, GUI_TA_VCENTER|GUI_TA_HCENTER);
	break;
	case WIDGET_ITEM_DRAW_SHAFT:
	break;
	case WIDGET_ITEM_DRAW_BUTTON:
		break;
	case WIDGET_ITEM_DRAW_THUMB:
		GUI_SetColor(SetUserColor(COLOR_PRSET_SLIDER_PINCOLOR));
		GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);

		break;
	default:
	 return SLIDER_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}
char s[10];

static char * format_preset_number(int n, char s[])
{
	if (n<0)

		n = -n;

	s[0] = 'B';
	s[1] = 'P';
	s[2] = 'M';
	s[3] = ':';
	s[4] = ' ';

	if (n >= 100)
	{
		s[5] = n / 100 + '0';
		s[6] = (n / 10) % 10 + '0';
		s[7] = (n % 100) % 10 + '0';
		s[8] = '\0';
	}
	else if (n >= 10 && n < 100)
	{
		s[5] = n / 10 + '0';
		s[6] = n % 10 + '0';
		s[7] = '\0';
	}
	else if (n < 10)
	{
		s[5] = n % 10 + '0';
		s[6] = '\0';
	}
	return s;
}

void SWIPEADDITEM(uint16_t Paratype, uint16_t Effect, int ID)
{
	WM_HWIN hItem;
	int j;
	hItem = WM_GetDialogItem(hWinNormalWorking, ID);
	for (j = 0; j < GetPareNum(Paratype, Effect); j++)
	{
		SWIPELIST_AddItem(hItem, (char *)GetParaName(Paratype, Effect, j), 36);
		SWIPELIST_SetTextAlign(hItem, j, GUI_TA_VCENTER | GUI_TA_HCENTER);
	}
}
static void _cbDialog1(WM_MESSAGE * pMsg);

void CtrlStateChangeRedraw(WM_HWIN hWin)
{
	WM_HWIN hItem;
		hItem = WM_GetDialogItem(hWin, ID_TEXT_CTRL);
		if(FS_Fun == FS_L_R_CTRL1 || MIDI_CTRL1 == true)
		{
			uint16_t CTRL_TAP_Fun;
			GetCTRL_ModeLED(&CTRL_TAP_Fun);
			if(!CTRL_TAP_Fun)
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL1_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_UNPRESSED));
			}
			else
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL1_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_PRESSED));	
			}
			MIDI_CTRL1 = false;
			FS_Fun = 0xFF;
		}

		if(FS_Fun == FS_L_R_CTRL2 || MIDI_CTRL2 == true)
		{
			uint16_t CTRL2_FS_Fun;
    		GetCTRL2_FS(&CTRL2_FS_Fun);
			if(!CTRL2_FS_Fun)
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL2_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_UNPRESSED));
			}
			else
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL2_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_PRESSED));	
			}
			MIDI_CTRL2 = false;
			FS_Fun = 0xFF;
		}

		if(FS_Fun == FS_L_R_CTRL3 || MIDI_CTRL3 == true)
		{
			uint16_t CTRL3_FS_Fun;
			GetCTRL3_FS(&CTRL3_FS_Fun);
			if(!CTRL3_FS_Fun)
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL3_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_UNPRESSED));
			}
			else
			{
				TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL3_FS)); 
				TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_PRESSED));	
			}
			MIDI_CTRL3 = false;
			FS_Fun = 0xFF;
		}
}

#ifdef AMPERO_FLEX_PRIMARY
static void RefreshPrimaryQuick(WM_HWIN hWin)
{
    FlexWireChain chain;
    int ready=FlexPrimaryGetDraft(&chain)==FLEX_WIRE_OK;
    for(unsigned i=0;i<FLEX_QUICK_COUNT;++i) {
        WM_HWIN name=WM_GetDialogItem(hWin,ID_TEXT_4+i);
        WM_HWIN bar=WM_GetDialogItem(hWin,ID_PROGBAR_0+i);
        char title[64], value[12], old[64];
        unsigned slot,k,lo=0,hi=1,v=0;
        if(ready && FlexQuickResolve(&chain,i,&slot,&k)) {
            const FlexWireSlot *s=&chain.slots[slot];
            snprintf(title,sizeof title,"%u: %s",slot+1,FlexPresetKnobName(s,k));
            lo=FlexPresetKnobMin(s,k);
            hi=FlexPresetParamMax(s,k);
            if(hi>65535) hi=65535;
            if(hi<=lo) hi=lo+1;
            v=s->knobs[k];
            if(v<lo) v=lo;
            if(v>hi) v=hi;
            snprintf(value,sizeof value,"%u",v);
        } else {
            snprintf(title,sizeof title,"Quick %u",i+1);
            strcpy(value,ready?"Assign":"--");
        }
        const GUI_FONT *saved=GUI_GetFont();
        GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
        const GUI_FONT *font=&GUI_Fontmp100ENCNRegular34;
        if(GUI_GetStringDistX(title)>212) {
            font=GUI_FONT_24_ASCII;
            GUI_SetFont(font);
        }
        if(GUI_GetStringDistX(title)>212) font=GUI_FONT_16_ASCII;
        GUI_SetFont(saved);
        TEXT_SetFont(name,font);
        TEXT_GetText(name,old,sizeof old);
        if(strcmp(old,title)!=0) TEXT_SetText(name,title);
        PROGBAR_SetMinMax(bar,lo,hi);
        PROGBAR_SetValue(bar,v);
        PROGBAR_SetText(bar,value);
    }
    if(FlexPrimaryRecallFailed()) {
        WM_HWIN status=WM_GetDialogItem(hWin,ID_TEXT_5);
        TEXT_SetFont(status,GUI_FONT_24_ASCII);
        TEXT_SetText(status,"Patch load failed");
    }
}
#endif

void NameNumBigDisplay(WM_HWIN Hwin,int16_t PresetNum)
{
	WM_HWIN hItem;
	uint16_t NameNumSel;
	int16_t nameLen;

	GetNameNumSel(&NameNumSel);	
	if(NameNumSel == 0)
	{
		hItem = WM_GetDialogItem(Hwin, ID_TEXT_PRSET);
        TEXT_SetTextAlign(hItem, GUI_TA_HCENTER|GUI_TA_TOP);
		TEXT_SetFont(hItem,  &GUI_FontMP100PresetFont215);
		TEXT_SetTextColor(hItem,SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadPresetNumString(PresetNum));
		hItem = WM_GetDialogItem(Hwin, ID_SLIDER_PRSET);
        SLIDER_SetUserData(hItem,(char *)GetBankName(PresetNum),18);
	}
	else
	{
		hItem = WM_GetDialogItem(Hwin, ID_TEXT_PRSET);
		nameLen = strlen((char *)GetBankName(PresetNum));
		if( nameLen<= 8)
		{
			TEXT_SetFont(hItem, &GUI_FontExo2H100);
		}
		else if( nameLen<= 12)
		{
			TEXT_SetFont(hItem, &GUI_FontExo2H80);
		}
		else if( nameLen<= 16)
		{
			TEXT_SetFont(hItem, &GUI_FontExo2H60);
		}
		else
		{
			TEXT_SetFont(hItem, &GUI_FontExo2Bold42);
		}
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, (char *)GetBankName(PresetNum));
		hItem = WM_GetDialogItem(Hwin, ID_SLIDER_PRSET);
        SLIDER_SetUserData(hItem,(char *)LoadPresetNumString(PresetNum),18);
	}
    hItem = WM_GetDialogItem(Hwin, ID_SLIDER_PRSET);
	SLIDER_SetValue(hItem,PresetNum);
	WM_InvalidateWindow(hItem);
}

void KnobTextDisplayShow(WM_HWIN hWin,uint8_t KnobIndex)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)hWin;
    (void)KnobIndex;
    return;
#endif
    WM_HWIN hItem;
	uint16_t Paratype = 0;
	uint16_t Effect = 0;
	uint16_t ParaNum = 0;
	GetKnobControl(KnobIndex, &Paratype, &Effect, &ParaNum);
	if (Paratype < 9)
	{
		strcpy(str, AlgorithmModule[Paratype]);
		strcat(str, (char *)GetParaName(Paratype, Effect, ParaNum));
	}
	else if (Paratype == 12)
	{
		strcpy(str, LoadString(STATIC_STR_PATCHVOL));
	}
	else if (Paratype == 13)
	{
		strcpy(str, LoadString(STATIC_STR_TAPTMEPO));
	}
	else if (Paratype == 0x00ff)
	{
		strcpy(str, LoadString(STATIC_STR_OFF));
	}
	hItem = WM_GetDialogItem(hWin, ID_TEXT_4+KnobIndex);
	TEXT_SetText(hItem, str);
}

void DataChangeFunc(uint8_t DataIndex,uint8_t Flag)
{
	uint16_t Paratype = 0;
	uint16_t Effect = 0;
	uint16_t ParaNum = 0;
	uint16_t para = 0;
	uint32_t MaxVal = 0;
	uint32_t MinVal = 0;
	if ((DataIndex >= 0) && (DataIndex <= 2))
	{
		GetKnobControl(DataIndex, &Paratype, &Effect, &ParaNum);
		if (Paratype < 9)
		{
			MinVal = GetParaMainVal(Paratype, Effect, ParaNum);
			MaxVal = GetParaMaxVal(Paratype, Effect, ParaNum);
			GetPara(Paratype, Effect, ParaNum, &para);
		}
		else if (Paratype == 12)
		{
			MinVal = 0;
			MaxVal = 99;
			GetPatchVol(&para);
			para = (uint16_t)((float)para * 99 / 255 + 0.5f);
		}
		else if (Paratype == 13)
		{
			MinVal = 40;
			MaxVal = 250;
			GetTapTemmpoVal(&para);
			para = (uint16_t)((float)(60000.f / para) + 0.5f);
		}
		if (Flag == 1)
		{
			if (para > MinVal)
			{
				para--;
			}
		}
		else if (Flag == 2)
		{
			if (para < MaxVal)
			{
				para++;
			}
		}
		if (Paratype < 9)
		{
			SetPara(Paratype, Effect, ParaNum, para);
		}
		else if (Paratype == 12)
		{
			para = (uint16_t)((float)(para)*255 / 99);
			SetPatchVol(para);
		}
		else if (Paratype == 13)
		{
			para = (uint16_t)((float)(60000.f / para) + 0.5f);
			SetTapTemmpoVal(para);
		}
	}
}

static void _cbDialog1(WM_MESSAGE * pMsg)
{
	WM_HWIN hItem;
	int NCode;
	int Id;
	uint8_t i, j;
	uint16_t TepTempoTime = 0;
	uint16_t Paratype = 0;
	uint16_t Effect = 0;
	uint16_t ParaNum = 0;
	uint16_t OFFON = 0;
	uint16_t para = 0;
	uint32_t MaxVal = 0;
	uint32_t MinVal = 0;
	int TempBankNum = 0;
	uint16_t Vol = 0;
	uint8_t FocusIndex;
	uint16_t languagetype;
	int16_t PatchNum;
	uint8_t listnum;
	Getlanguagetype(&languagetype);
	switch (pMsg->MsgId)
	{
	case WM_INIT_DIALOG:{
		UiRedrawFlag = 0xff;
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));
		for (i = 0; i < 4; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0 + i);
			BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			switch (i)
			{
			case 0:
				BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_CTRL_EXP));
				break;
			case 1:
				BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_DRUM));
				break;
			case 2:
				BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_GLOBAL));
				break;
			case 3:
#ifdef AMPERO_FLEX_PRIMARY
				/* 172 px of text in the existing 180 px title button. */
				BUTTON_SetFont(hItem, &GUI_FontExo2Bold42);
				BUTTON_SetText(hItem, "Free chain");
#else
				BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_EDIT));
#endif
				break;
			default:
				break;
			}
			BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_LOCK);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_UNLOCKED));
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_LOCKBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_5);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, "<");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetBkColor(hItem, BUTTON_CI_UNPRESSED, SetUserColor(COLOR_PRSET_SLIDER_BKCOLOR));
		BUTTON_SetBkColor(hItem, BUTTON_CI_PRESSED, SetUserColor(COLOR_BTN2_PRESSED));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_BTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_6);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, ">");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetBkColor(hItem, BUTTON_CI_UNPRESSED, SetUserColor(COLOR_PRSET_SLIDER_BKCOLOR));
		BUTTON_SetBkColor(hItem, BUTTON_CI_PRESSED, SetUserColor(COLOR_BTN2_PRESSED));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_BTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_BPM);
		GetTapTemmpoVal(&TepTempoTime);
		TepTempoTime = (uint16_t)((float)(60000.f / TepTempoTime) + 0.5f);
		TEXT_SetText(hItem, format_preset_number(TepTempoTime, s));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));

        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_CTRL);
        TEXT_SetText(hItem, LoadString(STATIC_STR_CTRL1_FS)); 
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular100);
        TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN1_UNPRESSED));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
        WM_HideWindow(hItem);


		for (i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_4+i);
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
			KnobTextDisplayShow(pMsg->hWin,i);
		}
		for (i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0 + i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			PROGBAR_SetText(hItem, " ");
		}

#ifndef AMPERO_FLEX_PRIMARY
		for (i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0 + (i * 3));
			if (languagetype == 8)
			{
				SWIPELIST_SetFont(hItem, SWIPELIST_FI_SEP_ITEM, &GUI_Fontmp100ENCNRegular30);
			}
			else
			{
				SWIPELIST_SetFont(hItem, SWIPELIST_FI_SEP_ITEM, &GUI_Fontmp100ENCNRegular34);
			}
			switch (i)
			{
			case 0:
				SWIPELIST_AddSepItem(hItem, LoadString(STATIC_STR_MAIN_QAK1), 48);
				break;
			case 1:
				SWIPELIST_AddSepItem(hItem, LoadString(STATIC_STR_MAIN_QAK2), 48);
				break;
			case 2:
				SWIPELIST_AddSepItem(hItem, LoadString(STATIC_STR_MAIN_QAK3), 48);
				break;
			default:
				break;
			}
			SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_SEP_ITEM, SetUserColor(COLOR_LIST_SEL));

			hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_1 + (i * 3));

			GetKnobControl(i, &Paratype, &Effect, &ParaNum);

			for (j = 0; j < 12; j++)
			{
				GetAlgor(j, &Effect, &OFFON);

				if (j < 9)
				{
					strcpy(str, (char *)AlgorithmModule[j]);
					strcat(str, ": ");
					strcat(str, (char *)GetAlgorName(j, Effect));
				}
				else if (j == 9)
				{
					strcpy(str, LoadString(STATIC_STR_PATCHVOL));
				}
				else if (j == 10)
				{
					strcpy(str, LoadString(STATIC_STR_TAPTMEPO));
				}
				else if (j == 11)
				{
					strcpy(str, LoadString(STATIC_STR_OFF));
				}

				SWIPELIST_AddItem(hItem, str, 48);
				SWIPELIST_SetBitmap(hItem, j, SWIPELIST_BA_LEFT, bitmap[j]);
			}
			SWIPELIST_SetFont(hItem, SWIPELIST_FI_ITEM_HEADER, &GUI_Fontmp100ENCNRegular34);
			SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_UNSEL, SetUserColor(COLOR_LIST_UNSEL));
			SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_SEL, SetUserColor(COLOR_LIST_SEL));
			SWIPELIST_SetTextColor(hItem, SWIPELIST_CI_ITEM_HEADER_UNSEL, SetUserColor(COLOR_TEXT_DARK));

			hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_2 + (i * 3));

			if (Paratype < 9)
			{
				for (j = 0; j < GetPareNum(Paratype, Effect); j++)
				{
					SWIPELIST_AddItem(hItem, (char *)GetParaName(Paratype, Effect, j), 36);
					SWIPELIST_SetItemSize(hItem, j, 36);
				}
				for (j = 0; j < GetPareNum(Paratype, Effect); j++)
				{
					SWIPELIST_SetTextAlign(hItem, j, GUI_TA_VCENTER | GUI_TA_HCENTER);
				}
			}
			else
			{
				SWIPELIST_AddItem(hItem, LoadString(STATIC_STR_OFF), 36);
				SWIPELIST_SetItemSize(hItem, 0, 36);
				SWIPELIST_SetTextAlign(hItem, 0, GUI_TA_VCENTER | GUI_TA_HCENTER);
			}
			SWIPELIST_SetFont(hItem, SWIPELIST_FI_ITEM_HEADER, &GUI_Fontmp100ENCNRegular34);
			SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_UNSEL, SetUserColor(COLOR_LIST_UNSEL2));
			SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_SEL, SetUserColor(COLOR_LIST_SEL));
			SWIPELIST_SetTextColor(hItem, SWIPELIST_CI_ITEM_HEADER_UNSEL, SetUserColor(COLOR_TEXT_DARK));
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_1);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_2);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_3);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_4);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_5);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_6);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_7);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_8);
		WM_HideWindow(hItem);
#else
        for(i=0;i<9;++i) WM_HideWindow(WM_GetDialogItem(pMsg->hWin,ID_SWIPELIST_0+i));
        ListBox_index=0;
        RefreshPrimaryQuick(pMsg->hWin);
#endif
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_IN);
		TEXT_SetText(hItem, LoadString(STATIC_STR_INPUT));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_OUT);
		TEXT_SetText(hItem, LoadString(STATIC_STR_OUTPUT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
        for(i=0	; i<3 ;	i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_INPUT+i);
            BUTTON_SetBitmap(hItem,BUTTON_BI_UNPRESSED,&bmhome_icon_INOUT_overload);
            BUTTON_SetBitmap(hItem,BUTTON_BI_PRESSED,&bmhome_icon_INOUT_overload);
            BUTTON_SetBitmap(hItem,BUTTON_BI_DISABLED,&bmhome_icon_INOUT_unoverload);
            WM_DisableWindow(hItem);
		}

		for(i=0	; i<3 ;	i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_IN+i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			PROGBAR_SetSkin(hItem, _DrawSkinFlex_INOUTLEVEL_PRO);
			PROGBAR_SetMinMax(hItem, 0, 100);
			PROGBAR_SetText(hItem, " ");
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_SLIDER_PRSET);
		SLIDER_SetWidth(hItem,40);
		PatchNum = GetBankNum();
		SLIDER_SetRange(hItem,0,TOTAL_BANK_NUM-1);
		SLIDER_SetValue(hItem,PatchNum);
		SLIDER_SetSkin(hItem, _DrawSkinFlex_SLIDER);    

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_PRSET);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetBkColor(hItem,SetUserColor(COLOR_PRSET_BKCOLOR));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));    
		NameNumBigDisplay(pMsg->hWin,PatchNum);}
		break;
	case WM_TIMER:

		break;

	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRoundedRect(Rect1XY[0][0],Rect1XY[0][1],Rect1XY[0][2],Rect1XY[0][3],3);
		GUI_DrawRoundedRect(Rect1XY[1][0],Rect1XY[1][1],Rect1XY[1][2],Rect1XY[1][3],3);
		GUI_SetColor(SetUserColor(COLOR_PRSET_SLIDER_BKCOLOR));
		GUI_FillRect(Rect1XY[2][0],Rect1XY[2][1],Rect1XY[2][2],Rect1XY[2][3]);
		GUI_SetPenSize(2);
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawLine(Line1XY[0][0], Line1XY[0][1], Line1XY[0][2], Line1XY[0][3]);
		GUI_DrawLine(Line1XY[1][0], Line1XY[1][1], Line1XY[1][2], Line1XY[1][3]);
		GUI_DrawLine(Line1XY[2][0], Line1XY[2][1], Line1XY[2][2], Line1XY[2][3]);

		for (int i = 2; i < 5; i++)
		{
			GUI_DrawRoundedRect(FocusRectXY[i][0], FocusRectXY[i][1], FocusRectXY[i][2], FocusRectXY[i][3], 3);
		}
		GUI_DrawRoundedRect(FocusRectXY[0][0], FocusRectXY[0][1], FocusRectXY[0][2], FocusRectXY[0][3], 3);
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;

		if (Id != ID_BUTTON_LOCK)
		{
			Btn4TapFlag = 0;
		}

		if ((Id <= ID_SWIPELIST_8) && (Id >= ID_SWIPELIST_0))
		{
            switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				is_SWIPELIST_scrolling = 1;
				break;
			default:
                is_SWIPELIST_scrolling = 0;
				break;
			}
		}
		switch (Id)
		{
		case ID_BUTTON_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if (ListBox_index != 0)
				{
					ListBox_index = 0;
				}
				else
				{
					Normal_BackState = CTLR_EXP_SET_STATE;
				}
				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if (ListBox_index != 0)
				{
					ListBox_index = 0;
				}
				else
				{
					Normal_BackState = DRUM_WORK_STATE;
				}
				break;
			}
			break;
		case ID_BUTTON_2:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if (ListBox_index != 0)
				{
					ListBox_index = 0;
				}
				else
				{
					Normal_BackState = GLOBAL_WORK_STATE;
				}
				break;
			}
			break;
		case ID_BUTTON_3:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if (ListBox_index != 0)
				{
					ListBox_index = 0;
				}
				else
				{
					Normal_BackState = EDAT_WORK_STATE;
				}
				break;
			}
			break;
		case ID_BUTTON_LOCK:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				Btn4TapTime = 0;
				Btn4TapFlag = 1;

				break;
			case WM_NOTIFICATION_RELEASED:
				Btn4TapFlag = 0;
				break;
			}
			break;
		case ID_BUTTON_5:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				ListBox_index = 0;
				break;
			case WM_NOTIFICATION_RELEASED:
				TempBankNum = GetBankNum();
				TempBankNum--;
				if (TempBankNum < USER_BANK_NUM_MIN)
				{
					TempBankNum = SYS_BANK_NUM_MAX;
				}
				ReadParaSet(TempBankNum, 1, (PresetPara_t *)&HardwareParamter.PresetPara);

				break;
			}
			break;
		case ID_BUTTON_6:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				ListBox_index = 0;
				break;
			case WM_NOTIFICATION_RELEASED:

				TempBankNum = GetBankNum();
				TempBankNum++;
				if (TempBankNum > SYS_BANK_NUM_MAX)
				{
					TempBankNum = USER_BANK_NUM_MIN;
				}
				ReadParaSet(TempBankNum, 1, (PresetPara_t *)&HardwareParamter.PresetPara);
				break;
			}
			break;
		case ID_SLIDER_PRSET:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				SliderClickFlag = 1;
				break;
			case WM_NOTIFICATION_RELEASED:
				hItem = WM_GetDialogItem(pMsg->hWin, ID_SLIDER_PRSET);
				#ifdef AMPERO_FLEX_PRIMARY
                if(ReadParaSet(SLIDER_GetValue(hItem),1,(PresetPara_t *)&HardwareParamter.PresetPara))
                    NameNumBigDisplay(pMsg->hWin,GetBankNum());
#else
                ReadParaSet(SLIDER_GetValue(hItem),1,(PresetPara_t *)&HardwareParamter.PresetPara);
#endif
                SliderClickFlag = 0;
			break;
			case WM_NOTIFICATION_VALUE_CHANGED:
				hItem = WM_GetDialogItem(pMsg->hWin, ID_SLIDER_PRSET);
				SetPreBankVal(SLIDER_GetValue(hItem));
			break;
			}
			break;

		case ID_SWIPELIST_1:
		case ID_SWIPELIST_4:
		case ID_SWIPELIST_7:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				hItem = WM_GetDialogItem(pMsg->hWin, Id + 1);
				listnum = SWIPELIST_GetNumItems(hItem);
				for (int n = 0; n < listnum; n++)
				{
					SWIPELIST_DeleteItem(hItem, 0);
				}
				hItem = WM_GetDialogItem(pMsg->hWin, Id);
				Paratype = SWIPELIST_GetSelItem(hItem);
				hItem = WM_GetDialogItem(pMsg->hWin, Id + 1);
				GetAlgor(Paratype, &Effect, &OFFON);

				SWIPEADDITEM(Paratype, Effect, Id + 1);
				switch (Paratype)
				{
				case 9:
					Paratype = 12;
					break;
				case 10:
					Paratype = 13;
					break;
				case 11:
					Paratype = 0XFF;
					break;
				default:
					break;
				}
				if (Id == ID_SWIPELIST_1)
				{
					SetKnobControl(0, Paratype, Effect, 0);
				}
				else if (Id == ID_SWIPELIST_4)
				{
					SetKnobControl(1, Paratype, Effect, 0);
				}
				else if (Id == ID_SWIPELIST_7)
				{
					SetKnobControl(2, Paratype, Effect, 0);
				}
				break;
			case WM_NOTIFICATION_RELEASED:
				if (Id == ID_SWIPELIST_1)
				{
					GetKnobControl(0, &Paratype, &Effect, &ParaNum);
				}
				else if (Id == ID_SWIPELIST_4)
				{
					GetKnobControl(1, &Paratype, &Effect, &ParaNum);
				}
				else if (Id == ID_SWIPELIST_7)
				{
					GetKnobControl(2, &Paratype, &Effect, &ParaNum);
				}

				if (Paratype == 12 || Paratype == 13 || Paratype == 0xff)
				{
					ListBox_index = 0;
				}
				break;
			case WM_NOTIFICATION_SEL_CHANGED:
				break;

			case WM_NOTIFICATION_MOVED_OUT:

				break;
			}
			break;

		case ID_SWIPELIST_2:
		case ID_SWIPELIST_5:
		case ID_SWIPELIST_8:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				if (Id == ID_SWIPELIST_2)
				{
					GetKnobControl(0, &Paratype, &Effect, &ParaNum);
				}
				else if (Id == ID_SWIPELIST_5)
				{
					GetKnobControl(1, &Paratype, &Effect, &ParaNum);
				}
				else if (Id == ID_SWIPELIST_8)
				{
					GetKnobControl(2, &Paratype, &Effect, &ParaNum);
				}

				if (Paratype >= 9)
				{
					break;
				}
				else
				{
					hItem = WM_GetDialogItem(pMsg->hWin, Id);
					j = SWIPELIST_GetSelItem(hItem);
					if (j >= GetPareNum(Paratype, Effect))
					{
						j = GetPareNum(Paratype, Effect) - 1;
					}
					if (Id == ID_SWIPELIST_2)
					{
						SetKnobControl(0, Paratype, Effect, j);
					}
					else if (Id == ID_SWIPELIST_5)
					{
						SetKnobControl(1, Paratype, Effect, j);
					}
					else if (Id == ID_SWIPELIST_8)
					{
						SetKnobControl(2, Paratype, Effect, j);
					}
				}

				break;
			case WM_NOTIFICATION_RELEASED:
				ListBox_index = 0;
				break;
			}
			break;
		}
		break;

	case MY_MESSAGE_1:
	case MY_MESSAGE_5:
	case MY_MESSAGE_9:
#ifdef AMPERO_FLEX_PRIMARY
        if(Normal_BackState==NORMAL_WORKING_STATE) {
            FlexScreenRequestHome((pMsg->MsgId-MY_MESSAGE_1)/4,0);
            Normal_BackState=EDAT_WORK_STATE;
        }
        break;
#endif
		if (ListBox_index == 0)
		{
			if (pMsg->MsgId == MY_MESSAGE_1)
			{
				FocusIndex = 0;
				Normal_touchClickMsg.leftPointX = 33;
			}
			if (pMsg->MsgId == MY_MESSAGE_5)
			{
				FocusIndex = 1;
				Normal_touchClickMsg.leftPointX = 290;
			}
			if (pMsg->MsgId == MY_MESSAGE_9)
			{
				FocusIndex = 2;
				Normal_touchClickMsg.leftPointX = 545;
			}

			Normal_touchClickMsg.curPlaceX = State.x;
			Normal_touchClickMsg.touchLength = 220;
			uint8_t touchClickChangeSta;
			if ((Normal_touchClickMsg.curPlaceX - Normal_touchClickMsg.leftPointX) > (Normal_touchClickMsg.touchLength / 2)){
				touchClickChangeSta = 2;
			} else {
				touchClickChangeSta = 1;
			}
			DataChangeFunc(FocusIndex, touchClickChangeSta);
		}
		else
		{
			ListBox_index = 0;
		}

		break;

	case MY_MESSAGE_2:
	case MY_MESSAGE_6:
	case MY_MESSAGE_10:
#ifdef AMPERO_FLEX_PRIMARY
        if(Normal_BackState==NORMAL_WORKING_STATE) {
            FlexScreenRequestHome((pMsg->MsgId-MY_MESSAGE_2)/4,1);
            Normal_BackState=EDAT_WORK_STATE;
        }
        break;
#endif
		if (pMsg->MsgId == MY_MESSAGE_2)
		{
			if (ListBox_index == 1)
			{
				ListBox_index = 0;
			}
			else
			{
				ListBox_index = 1;
			}
		}
		else if (pMsg->MsgId == MY_MESSAGE_6)
		{
			if (ListBox_index == 2)
			{
				ListBox_index = 0;
			}
			else
			{
				ListBox_index = 2;
			}
		}
		else if (pMsg->MsgId == MY_MESSAGE_10)
		{
			if (ListBox_index == 3)
			{
				ListBox_index = 0;
			}
			else
			{
				ListBox_index = 3;
			}
		}
		break;
#if (TOUCH_MOVE_FUNC == 1)
	case MY_MESSAGE_3:
	case MY_MESSAGE_4:
	case MY_MESSAGE_7:
	case MY_MESSAGE_8:
	case MY_MESSAGE_11:
	case MY_MESSAGE_12:
#ifdef AMPERO_FLEX_PRIMARY
        break;
#endif
		if ((pMsg->MsgId == MY_MESSAGE_3) || (pMsg->MsgId == MY_MESSAGE_4))
		{
			FocusIndex = 0;
		}
		if ((pMsg->MsgId == MY_MESSAGE_7) || (pMsg->MsgId == MY_MESSAGE_8))
		{
			FocusIndex = 1;
		}
		if ((pMsg->MsgId == MY_MESSAGE_11) || (pMsg->MsgId == MY_MESSAGE_12))
		{
			FocusIndex = 2;
		}

		GetKnobControl(FocusIndex, &Paratype, &Effect, &ParaNum);
		if (Paratype < 9)
		{
			GetAlgor(Paratype, &Effect, &OFFON);
			MinVal = GetParaMainVal(Paratype, Effect, ParaNum);
			MaxVal = GetParaMaxVal(Paratype, Effect, ParaNum);
			GetPara(Paratype, Effect, ParaNum, &para);
			if ((MaxVal - MinVal) > 1)
			{
				para = (MaxVal - MinVal) * pMsg->Data.v / 100 + MinVal;
			}
			else
			{
				if (pMsg->Data.v < 50)
				{
					para = MinVal;
				}
				else
				{
					para = MaxVal;
				}
			}
			SetPara(Paratype, Effect, ParaNum, para);
		}
		else if (Paratype == 12)
		{
			Vol = 255 * pMsg->Data.v / 100;
			SetPatchVol(Vol);
		}
		else if (Paratype == 13)
		{
			TepTempoTime = (250 - 40) * pMsg->Data.v / 100 + 40;
			TepTempoTime = (uint16_t)((float)(60000.f / TepTempoTime) + 0.5f);
			SetTapTemmpoVal(TepTempoTime);
		}

		break;
#endif
	default:
		WM_DefaultProc(pMsg);
		break;
	}
}

static WM_HWIN CreateNormalWorkingWindow(void) {
#ifdef AMPERO_FLEX_PRIMARY
    home_swipe.state=FLEX_SWIPE_IDLE;
    home_dirty=0;
#endif
	GUI_UC_SetEncodeUTF8();
    SliderClickFlag = 0;
	hWinNormalWorking = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog1, WM_HBKWIN, 0, 0);
	return hWinNormalWorking;
}

uint8_t ParaChange_cnt[3] = {0,0,0};
int16_t InLevel = 50;
int16_t OutLevel_L = 50;
int16_t OutLevel_R = 50;

int16_t InLevel_pre;
int16_t OutLevel_L_pre;
int16_t OutLevel_R_pre;

void NormalWorking1ms(void)
{
	WM_HWIN hItem;
	uint32_t MaxVal = 0;
	uint32_t MinVal = 0;
	uint16_t para = 0;
	uint16_t OFFON = 0;
	uint16_t TepTempoTime = 0;
	static uint16_t TepTempoTime_pre = 0;	
	char TepTempoTimeval[10];
	uint16_t Effect_Knob;	
	uint16_t Paratype = 0;
	uint16_t Effect = 0;
	uint16_t ParaNum = 0;
	static uint16_t Paratype_pre[3] = {0,0,0};
	static uint16_t Effect_pre[3] = {0,0,0};
	static uint16_t ParaNum_pre[3]  = {0,0,0};

	static 	uint16_t Vol_pre[3] = {0,0,0};
	static uint16_t TepTempoTime_pre123[3] = {0,0,0};
	static int Para_pre[3]  = {0,0,0};	
	uint16_t Vol = 0;
	uint16_t TempVol=0;
	char vol[10];
	uint16_t PreBankVal;
	static uint16_t PreBankVal_pre = 0;
	uint16_t NameNumSel;
	uint16_t BankNum = 0;
	static uint16_t BankNum_pre = 0;
	uint8_t i,j;
	static uint8_t bankname_pre[17];
	uint8_t listnum;
	static uint8_t display_cnt = 0;
    uint8_t Level[3];

	GetNameNumSel(&NameNumSel);	
	WM_SelectWindow(hWinNormalWorking);
    if(SliderClickFlag == 0)
    {
		if (is_SWIPELIST_scrolling == 0)
        	TouchUserFunc(&State);
		display_cnt++;		
    }
    else
    {
        TouchKnobFlag = 0;
    }
    if(KnobChangePatchFlag == 1)
    {
        PatchChangeDelay++; 
        if(PatchChangeDelay > 4)
        {
			GetPreBankVal(&PreBankVal);
            ReadParaSet(PreBankVal,1,(PresetPara_t *)&HardwareParamter.PresetPara);
            KnobChangePatchFlag = 0;
        }
    }
    else
    {
        PatchChangeDelay = 0; 
    }
	if(ListBox_index_pre != ListBox_index)
	{
		if(ListBox_index!=0)
		{
			scrolling_SWIPELIST_item = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_1 + 3 * (ListBox_index - 1));
			WM_GetWindowRectEx(scrolling_SWIPELIST_item, &scrolling_SWIPELIST_rect);

			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_1+(ListBox_index-1)*3);
			for (int n = 0; n < 12; n++)
			{
				SWIPELIST_DeleteItem(hItem, 0);
			}
			for (j = 0; j < 12; j++)
			{
				GetAlgor(j, &Effect, &OFFON);

				if (j<9)
				{
					strcpy(str, (char *)AlgorithmModule[j]);
					strcat(str, ": ");
					strcat(str, (char *)GetAlgorName(j, Effect));
				}
				else if(j == 9)
				{
					strcpy(str, LoadString(STATIC_STR_PATCHVOL));
				}
				else if(j == 10)
				{
					strcpy(str, LoadString(STATIC_STR_TAPTMEPO));
				}
				else if(j == 11)
				{
					strcpy(str, LoadString(STATIC_STR_OFF));
				}

				SWIPELIST_AddItem(hItem, str, 48);
				SWIPELIST_SetBitmap(hItem, j, SWIPELIST_BA_LEFT, bitmap[j]);
			}

			GetKnobControl(ListBox_index-1, &Paratype, &Effect, &ParaNum);
			if (Paratype < 9)
			{
				SWIPELIST_SetScrollPosItem(hItem,Paratype);
			}
			else
			{
				SWIPELIST_SetScrollPosItem(hItem,9);
			}
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_2+(ListBox_index-1)*3);
			listnum = SWIPELIST_GetNumItems(hItem);
			for (int n = 0; n < listnum; n++)
			{
				SWIPELIST_DeleteItem(hItem, 0);
			}

			if (Paratype < 9)
			{
				for (j = 0; j < GetPareNum(Paratype, Effect); j++)
				{
					SWIPELIST_AddItem(hItem, (char *)GetParaName(Paratype, Effect, j), 36);
					SWIPELIST_SetItemSize(hItem, j, 36);
				}
				for (j = 0; j < GetPareNum(Paratype, Effect); j++)
				{
					SWIPELIST_SetTextAlign(hItem, j, GUI_TA_VCENTER | GUI_TA_HCENTER);
				}
			}
			else
			{
				SWIPELIST_AddItem(hItem, LoadString(STATIC_STR_OFF), 36);
				SWIPELIST_SetItemSize(hItem, 0, 36);
				SWIPELIST_SetTextAlign(hItem, 0, GUI_TA_VCENTER | GUI_TA_HCENTER);
			}
		}
		else
		{
			is_SWIPELIST_scrolling = 0;
		}

		if(ListBox_index == 1)
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_0);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_1);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_2);
			WM_ShowWindow(hItem);
		}
		else
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_0);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_1);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_2);
			WM_HideWindow(hItem);
		}
		if(ListBox_index == 2)
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_3);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_4);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_5);
			WM_ShowWindow(hItem);
		}
		else
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_3);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_4);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_5);
			WM_HideWindow(hItem);
		}

		if(ListBox_index == 3)
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_6);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_7);
			WM_ShowWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_8);
			WM_ShowWindow(hItem);
		}
		else
		{
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_6);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_7);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_SWIPELIST_8);
			WM_HideWindow(hItem);
		}
		ListBox_index_pre = ListBox_index;
	}

#ifdef AMPERO_FLEX_PRIMARY
    unsigned done=FlexPrimaryLearnUpdate(home_swipe.state==FLEX_SWIPE_IDLE?NULL:&home_draft,home_learn_seen);
    if(done&(1u<<home_slot)) {
        if(home_knob==FlexLearnKnob(home_draft.slots[home_slot].category,home_draft.slots[home_slot].model)) {
            home_dirty=0;
            if(home_swipe.state!=FLEX_SWIPE_IDLE) home_swipe.state=FLEX_SWIPE_IGNORE;
        }
    }
    HomeSwipeTick(GetSysTime(),0);
    if(done || UiRedrawFlag==0xff || GetBankNum()!=BankNum_pre)
        RefreshPrimaryQuick(hWinNormalWorking);
    else if (FlexPrimaryRecallFailed()) {
        WM_HWIN status=WM_GetDialogItem(hWinNormalWorking,ID_TEXT_5);
        char shown[24];
        TEXT_GetText(status,shown,sizeof shown);
        if(strcmp(shown,"Patch load failed")!=0) {
            TEXT_SetFont(status,GUI_FONT_24_ASCII);
            TEXT_SetText(status,"Patch load failed");
        }
    }
#endif
	BankNum = GetBankNum();
	if(BankNum_pre == PreBankVal_pre)
    {
        if(strcmp((const char *)GetBankName(BankNum),(const char *)bankname_pre) != 0)
        {	
            if(strlen((char *)GetBankName(BankNum)) <= NAME_SIZE)
            {
                NameNumBigDisplay(hWinNormalWorking,BankNum);	
				memset(bankname_pre, 0, 17);			
				strcpy((char *)bankname_pre,(char *)GetBankName(BankNum));
            }
        }
    }

    if (NormalWorkDisplayCnt > 0) {
        NormalWorkDisplayCnt--;
        if (NormalWorkDisplayCnt > 198) {
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_CTRL);
            WM_ShowWindow(hItem);            
        } 
		else if (NormalWorkDisplayCnt < 2) {
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_CTRL);
            WM_HideWindow(hItem);            
        }
    }

		CtrlStateChangeRedraw(hWinNormalWorking);

    if (BankNum == BankNum_pre ) {
		GetPreBankVal(&PreBankVal);
        if (PreBankVal != PreBankVal_pre) {
			PatchChangeDelay = 0;
			NameNumBigDisplay(hWinNormalWorking,PreBankVal);	
			PreBankVal_pre = PreBankVal;
        }
    } 

	if (BankNum == BankNum_pre )
	{
		GetPreBankVal(&PreBankVal);

		if(PreBankVal != PreBankVal_pre)
		{
			 PatchChangeDelay = 0;
			NameNumBigDisplay(hWinNormalWorking,PreBankVal);
			PreBankVal_pre = PreBankVal;
		}		
	}
	else
	{
        GetPreBankVal(&PreBankVal_pre);
		NameNumBigDisplay(hWinNormalWorking,BankNum);
		if(ListBox_index!=0)
		{
			ListBox_index = 0;
		}
	}
#ifndef AMPERO_FLEX_PRIMARY
    for(i = 0;i<3;i++)
    {
        GetKnobControl(i, &Paratype, &Effect, &ParaNum);
		if (Paratype != Paratype_pre[i] || Effect != Effect_pre[i] || ParaNum != ParaNum_pre[i]||(BankNum != BankNum_pre)||UiRedrawFlag == 0xff)
		{
			KnobTextDisplayShow(hWinNormalWorking,i);

			Effect_pre[i] = Effect;
			ParaNum_pre[i] = ParaNum;
			Para_pre[i] = 0xffffffff;
			UiRedrawFlag = 0xff;
			if(Paratype == Paratype_pre[i] && Effect != Effect_pre[i])
			{
				if(ListBox_index!=0)
				{
					ListBox_index = 0;
				}
			}
		}

		hItem = WM_GetDialogItem(hWinNormalWorking, ID_PROGBAR_0+i);
		GetKnobControl(i, &Paratype, &Effect_Knob, &ParaNum);
		if (Paratype < 9)
		{
			GetAlgor(Paratype, &Effect, &OFFON);
			if(Effect_Knob != Effect)
			{
				SetKnobControl(i, Paratype, Effect, 0);
				GetKnobControl(i, &Paratype, &Effect, &ParaNum);
			}
			MinVal = GetParaMainVal(Paratype, Effect, ParaNum);
			MaxVal = GetParaMaxVal(Paratype, Effect, ParaNum);
			GetPara(Paratype, Effect, ParaNum, &para);

			if (para != Para_pre[i])
			{
				ParaChange_cnt[i]++;
			}
			else
			{
				ParaChange_cnt[i] = 0;
			}
			{
				if (para>MaxVal)
				{
					para = MaxVal;
				}
				if (para <= 0)
				{
					para = MinVal;
				}
				hItem = WM_GetDialogItem(hWinNormalWorking, ID_PROGBAR_0+i);
				PROGBAR_SetMinMax(hItem, MinVal, MaxVal); 
				PROGBAR_SetValue(hItem, para);
				PROGBAR_SetText(hItem, (char *)GetParaValDisplay(Paratype, Effect, ParaNum, para));
				Para_pre[i] = para;
				ParaChange_cnt[i] = 0;
			}
		}
		else if (Paratype == 12)
		{
			GetPatchVol(&Vol);

			TempVol = (uint16_t)((float)Vol*99/255+0.5f);
			if((Vol != Vol_pre[i])||UiRedrawFlag == 0xff)
			{					
				myitoa(TempVol, vol, 10);
				PROGBAR_SetMinMax(hItem, 0, 99);
				PROGBAR_SetValue(hItem, TempVol);
				PROGBAR_SetText(hItem, vol);
				Vol_pre[i] = Vol;
			}
		}
		else if(Paratype == 13)
		{
			GetTapTemmpoVal(&TepTempoTime);
			if((TepTempoTime != TepTempoTime_pre123[i])||UiRedrawFlag == 0xff)
			{	
				TepTempoTime_pre123[i] = TepTempoTime;
				TepTempoTime = (uint16_t)((float)(60000.f/TepTempoTime)+0.5f);
				if(TepTempoTime < 40)
				{
					TepTempoTime=40;
				}
				myitoa(TepTempoTime, TepTempoTimeval, 10);
				strcat(TepTempoTimeval, "BPM");
				PROGBAR_SetMinMax(hItem, 40, 250);
				PROGBAR_SetValue(hItem, TepTempoTime);
				PROGBAR_SetText(hItem, TepTempoTimeval);		
			}				
		}
		else 
		{
			if((Paratype != Paratype_pre[i])||UiRedrawFlag == 0xff)
			{
				PROGBAR_SetValue(hItem, 0);
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
				Paratype_pre[i]=Paratype;
			}
		}
		Paratype_pre[i] = Paratype;
	}
#endif
    BankNum_pre = GetBankNum();
    UiRedrawFlag = 0;
	if(Btn4TapFlag == 1)
	{
		Btn4TapTime++;
		if(Btn4TapTime>LOCKTAPTIME_SPECIAL)
		{
			Btn4TapFlag = 0;
			Btn4TapTime = 0;
			Normal_BackState = LOCKED_STATE;
		}
	}
	else
	{
		Btn4TapTime = 0;
	}
    if(display_cnt >= 2)
    {   
		GetTapTemmpoVal(&TepTempoTime);
		if (TepTempoTime != TepTempoTime_pre)
		{
			TepTempoTime_pre = TepTempoTime;
			TepTempoTime = (uint16_t)((float)(60000.f/TepTempoTime)+0.5f);
			if(TepTempoTime < 40)
			{
				TepTempoTime=40;
			}
			hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_BPM);
			TEXT_SetText(hItem, format_preset_number(TepTempoTime, s));
		}		

        GetGainDetector(Level);
        InLevel = Level[0];
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_PROGBAR_IN);
        PROGBAR_SetValue(hItem,InLevel);
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_BUTTON_INPUT);
        if(InLevel >= 100)
        {
            WM_EnableWindow(hItem);
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_IN);
            TEXT_SetTextColor(hItem, GUI_RED); 
        }
        else
        {
            WM_DisableWindow(hItem);
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_IN);
            TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT)); 
        }

        OutLevel_L = Level[1];
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_PROGBAR_OUTLEFT);
        PROGBAR_SetValue(hItem,OutLevel_L);
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_BUTTON_OUTPUT_LEFT);
        if(OutLevel_L >= 100)
        {
            WM_EnableWindow(hItem);
        }
        else
        {
            WM_DisableWindow(hItem);
        }

        OutLevel_R = Level[2];
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_PROGBAR_OUTRIGHT);
        PROGBAR_SetValue(hItem,OutLevel_R);
        hItem = WM_GetDialogItem(hWinNormalWorking, ID_BUTTON_OUTPUT_RIGHT);
        if(OutLevel_R >= 100)
        {
            WM_EnableWindow(hItem);
        }
        else
        {
            WM_DisableWindow(hItem);
        }
        if((OutLevel_R >= 100)||(OutLevel_L >= 100))
        {
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_OUT);
            TEXT_SetTextColor(hItem, GUI_RED); 
        }
        else
        {
            hItem = WM_GetDialogItem(hWinNormalWorking, ID_TEXT_OUT);
            TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));     
        }
        display_cnt  = 0;       
    }
	Wah_ONOFF();
	GUI_Exec1();

	if(Normal_BackState != NORMAL_WORKING_STATE)
	{
		StateSele(Normal_BackState);
		Normal_BackState = NORMAL_WORKING_STATE;
	}
}

void NormalWorkingInit(void)
{
	uint16_t SkinType;
	GetSkin(&SkinType);
	SetSkin(SkinType);
	ChangeSkin(SkinType);
	CreateNormalWorkingWindow();
	GUI_Exec();
}

void NormalWorkingDeInit(void)
{
	GUI_EndDialog(hWinNormalWorking, 0);
}

uint16_t Paratype;
uint16_t Effect ;
uint16_t ParaNum ;

uint32_t NormalWorkingProcess(void * Message, uint8_t flag)
{
	t_msg  *msg = (t_msg *)Message;

	if (msg->u64.type == TOUCH_TYPE )
	{
		State.x = ((int)(msg->u64.time & 0x0000ffff));
		State.y = 480 - (int)(msg->u64.time >> 16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;

#ifdef AMPERO_FLEX_PRIMARY
        if(SliderClickFlag==0) TouchUserFunc(&State);
#endif
        if(TouchKnobFlag == 0)
		{
			if (is_SWIPELIST_scrolling)
			{
				force_point_locate_in_rect((uint32_t *)&(State.x), (uint32_t *)&(State.y), scrolling_SWIPELIST_rect.x0, scrolling_SWIPELIST_rect.y0, scrolling_SWIPELIST_rect.x1, scrolling_SWIPELIST_rect.y1);
			}
			GUI_TOUCH_StoreStateEx(&State);
		}	
	}
	else if (msg->u64.type == ADC_TYPE )
	{
		if (msg->u64.id == EXPADC2_4)
		{
#ifdef AMPERO_FLEX_PRIMARY
            if(home_swipe.state!=FLEX_SWIPE_IDLE) return 1;
#endif
			EXPProcess(msg->u64.spec, 1);
		}
		else if (msg->u64.id == VOL_ADC0_3)
		{
			SetGlobalVol(msg->u64.spec);
		}
		else
		{
			return 0;
		}
		return 1;
	}

	if (msg->u64.type == KEY_TYPE )
	{
#ifdef AMPERO_FLEX_PRIMARY
        if(msg->u64.id==KEY_FS_ID_1 && msg->u64.val==key_short_held) {
            uint16_t f;
            GetFS_Fun(FSNUM_FS1TAP,&f);
            if(f==FS_PATCH_DEC) {
                FS_Process(msg);
                WM_HWIN h=WM_GetDialogItem(hWinNormalWorking,ID_TEXT_CTRL);
                TEXT_SetFont(h,&GUI_Fontmp100ENCNRegular60);
                TEXT_SetText(h,HardwareParamter.FsMode[0]?"Left: CTRL 1":"Left: Patch");
                TEXT_SetBkColor(h,SetUserColor(COLOR_BTN1_UNPRESSED));
                NormalWorkDisplayCnt=200;
                return 1;
            }
        }
#endif
		if (msg->u64.id == KEY_EXP_ID_L)
		{
			if (msg->u64.val == key_pressed)
			{
				GetFS_Fun(FSNUM_LFSTAP, &FS_Fun);
				if(FS_Fun==FS_L_R_CTRL1||FS_Fun==FS_L_R_CTRL2||FS_Fun==FS_L_R_CTRL3)
				{
					NormalWorkDisplayCnt = 200;
				}
			}
		}
		else if (msg->u64.id == KEY_EXP_ID_R)
		{
			if (msg->u64.val == key_pressed)
			{
				GetFS_Fun(FSNUM_RFSTAP, &FS_Fun);
				if(FS_Fun==FS_L_R_CTRL1||FS_Fun==FS_L_R_CTRL2||FS_Fun==FS_L_R_CTRL3)
				{
					NormalWorkDisplayCnt = 200;
				}
			}
		}
	}
	FS_Process(msg);
	EXP_Process(msg);
	return 0;
}

uint16_t CtrlControlValue;

void CTRL_CCControlDeal(MidiCmd_t *midiCmd)
{
	uint8_t CtrlControllerNumber = midiCmd->MidiCmdData_p[1];
	CtrlControlValue = midiCmd->MidiCmdData_p[2];
	switch(CtrlControllerNumber)
	{
		case MIDI_CTRL1_SWITCH:
		{
			uint16_t CTRL1_Fun;
#ifdef AMPERO_FLEX_PRIMARY
            if(!CtrlControlValue || FlexPrimaryRunCtrl(0)!=FLEX_WIRE_OK) break;
#else
            CTRL_FUNC(0);
#endif
			GetCTRL_ModeLED(&CTRL1_Fun);
			SetCTRL_ModeLED(!CTRL1_Fun);
			MIDI_CTRL1 = true;
			NormalWorkDisplayCnt = 200;
		}
		break;
		case MIDI_CTRL2_SWITCH:
		{
			uint16_t CTRL2_Fun;
#ifdef AMPERO_FLEX_PRIMARY
            if(!CtrlControlValue || FlexPrimaryRunCtrl(1)!=FLEX_WIRE_OK) break;
#else
            CTRL_FUNC(1);
#endif
			GetCTRL2_FS(&CTRL2_Fun);
			SetCTRL2_FS(!CTRL2_Fun);
			MIDI_CTRL2 = true;
			NormalWorkDisplayCnt = 200;
		}
		break;
		case MIDI_CTRL3_SWITCH:
		{
			uint16_t CTRL3_Fun;
#ifdef AMPERO_FLEX_PRIMARY
            if(!CtrlControlValue || FlexPrimaryRunCtrl(2)!=FLEX_WIRE_OK) break;
#else
            CTRL_FUNC(2);
#endif
			GetCTRL3_FS(&CTRL3_Fun);
			SetCTRL3_FS(!CTRL3_Fun);
			MIDI_CTRL3 = true;
			NormalWorkDisplayCnt = 200;
		}
		break;
		case MIDI_CTRL4_SWITCH:
		{
		}
		break;
		default :break;
	}
}
