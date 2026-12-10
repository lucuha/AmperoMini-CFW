/*
 * 控制循环录音、播放、半速、倒放和鼓机同步。
 * Controls loop recording, playback, half speed, reverse, and drum synchronization.
 */

#include "looper_screen.h"
#include "key.h"

static uint8_t is_para_slide = 0;
static GUI_RECT para_rect;

#define ID_WINDOW_0 (GUI_ID_USER + 0x01)

#define ID_BUTTON_0 (GUI_ID_USER + 0x02)
#define ID_BUTTON_1 (GUI_ID_USER + 0x03)
#define ID_BUTTON_2 (GUI_ID_USER + 0x04)
#define ID_BUTTON_3 (GUI_ID_USER + 0x05)
#define ID_BUTTON_4 (GUI_ID_USER + 0x06)
#define ID_BUTTON_5 (GUI_ID_USER + 0x07)
#define ID_BUTTON_6 (GUI_ID_USER + 0x08)
#define ID_BUTTON_7 (GUI_ID_USER + 0x09)
#define ID_BUTTON_8 (GUI_ID_USER + 0x0A)
#define ID_BUTTON_9 (GUI_ID_USER + 0x0B)
#define ID_BUTTON_10 (GUI_ID_USER + 0x0C)
#define ID_BUTTON_11 (GUI_ID_USER + 0x0D)

#define ID_TEXT_0 (GUI_ID_USER + 0x11)
#define ID_TEXT_1 (GUI_ID_USER + 0x12)
#define ID_TEXT_2 (GUI_ID_USER + 0x13)
#define ID_TEXT_3 (GUI_ID_USER + 0x14)
#define ID_TEXT_4 (GUI_ID_USER + 0x15)
#define ID_TEXT_5 (GUI_ID_USER + 0x16)
#define ID_TEXT_6 (GUI_ID_USER + 0x17)
#define ID_TEXT_7 (GUI_ID_USER + 0x18)
#define ID_TEXT_8 (GUI_ID_USER + 0x19)

#define ID_PROGBAR_0 (GUI_ID_USER + 0x21)
#define ID_PROGBAR_1 (GUI_ID_USER + 0x22)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x23)
#define ID_PROGBAR_3 (GUI_ID_USER + 0x24)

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

static void Looper_RECPLAY(void);
static void Looper_12SPD(void);
static void Looper_REV(void);
static void Looper_CLEAR(void);
static void Looper_STOP(void);
static void Looper_Exit(void);
static void Looper_DRUM_ONOFF(void);
static void Looper_DRUMLOOPER_PLAY(void);
static void Looper_DRUMLOOPER_STOP(void);
typedef void (*LOOPERFS_t)(void);
extern GUI_CONST_STORAGE GUI_FONT GUI_Fontmp100ENCNRegular30;
extern GUI_CONST_STORAGE GUI_FONT GUI_Fontmp100ENCNRegular34;
extern GUI_CONST_STORAGE GUI_BITMAP bmcircle;
extern GUI_CONST_STORAGE GUI_BITMAP bmdiamonds;
extern GUI_CONST_STORAGE GUI_BITMAP bmDrumSync;

extern GUI_CONST_STORAGE GUI_BITMAP bmplay;
extern GUI_CONST_STORAGE GUI_BITMAP bmstop;
extern GUI_CONST_STORAGE GUI_BITMAP bmplayred;
extern GUI_CONST_STORAGE GUI_BITMAP bmstopred;
extern GUI_CONST_STORAGE GUI_BITMAP bmplayblue;
extern GUI_CONST_STORAGE GUI_BITMAP bmstopblue;
extern GUI_CONST_STORAGE GUI_BITMAP bmplayorange;
extern GUI_CONST_STORAGE GUI_BITMAP bmstoporange;
extern GUI_CONST_STORAGE GUI_BITMAP bmplaycyan;
extern GUI_CONST_STORAGE GUI_BITMAP bmstopcyan;
extern GUI_CONST_STORAGE GUI_BITMAP bmplaygreen;
extern GUI_CONST_STORAGE GUI_BITMAP bmstopgreen;
extern GUI_CONST_STORAGE GUI_BITMAP bmplaypurple;
extern GUI_CONST_STORAGE GUI_BITMAP bmstoppurple;

LOOPERFS_t LOOPER_FS_FUNC[LOOPER_FS_MAX_FUN] = 
{
	Looper_RECPLAY,
	Looper_DRUMLOOPER_PLAY,
	Looper_STOP,
	Looper_DRUMLOOPER_STOP,
	Looper_12SPD,
	Looper_12SPD,
	Looper_REV,	
	Looper_DRUM_ONOFF,
	Looper_Exit,	
};

static uint8_t original_cnt_value;

void get_original_cnt_value(void)
{
	original_cnt_value = get_cnt_value();
}

void reset_cnt_value(void)
{
	set_cnt_value(original_cnt_value);
}

uint32_t LoopClear_led_flash_start_time = 0;

static const uint16_t LoopRectXY[3][4] = 
{
	{103,368,103+192, 476},
	{304,368,304+192,476},
	{505,368,505+192,476},
};
static const uint16_t LoopStaticRectXY[4]=
{
	20, 149, 779, 188
};
WM_HWIN  hWin_Loop;
uint8_t Loop12SPDFlag = 0;
uint8_t LoopPage = 0;
uint8_t LoopReDrawFlag = 0;
uint8_t LoopClearFlag = 0;

TouchClickMessage 	Looper_touchClickMsg;
GUI_PID_STATE Looper_State;

static int _DrawSkinFlex_LOOPBTN(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	 char acBuffer[20];
	 GUI_RECT Rect;
	 switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:

	GUI_SetColor(SetUserColor(COLOR_BK));
	GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);		

	break;
	case WIDGET_ITEM_DRAW_TEXT:
	BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
	GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_SPECIAL2));
	GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0 ;
	Rect.y0 = pDrawItemInfo->y0-48;
	Rect.x1 = pDrawItemInfo->x1;
	Rect.y1 = pDrawItemInfo->y1;
	GUI_DispStringInRect(acBuffer, &Rect,GUI_TA_HCENTER| GUI_TA_VCENTER);
	break;
	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static int _DrawSkinFlex_BtnOn(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
	GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
	GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
	GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);		
	break;

	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static int _DrawSkinFlex_BtnOff(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
		GUI_SetColor(SetUserColor(GUI_BLACK));
		GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	break;

	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static int _DrawSkinFlex_SYNCON(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	 char acBuffer[20];
	 GUI_RECT Rect;
	 switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
	GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
	GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
	GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);	
	break;
	case WIDGET_ITEM_DRAW_TEXT:
	GUI_DrawBitmap(&bmDrumSync, pDrawItemInfo->x0+10, pDrawItemInfo->y0+12);
	BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_DARK));
	}
	else
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
	}
	GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0
	+ bmDrumSync.XSize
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

static int _DrawSkinFlex_SYNCOFF(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	 char acBuffer[20];
	 GUI_RECT Rect;
	 switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:
	GUI_SetColor(SetUserColor(GUI_BLACK));
	GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
	GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	break;
	case WIDGET_ITEM_DRAW_TEXT:
	GUI_DrawBitmap(&bmDrumSync, pDrawItemInfo->x0+10, pDrawItemInfo->y0+12);
	BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
	if (BUTTON_IsPressed(pDrawItemInfo->hWin))
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_DARK));
	}
	else
	{
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
	}
	GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0
	+ bmDrumSync.XSize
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
uint32_t Loopfirst_pressed_time;
uint32_t Loopfirst_unpressed_time;

uint8_t  LoopTouchUserFunc(const GUI_PID_STATE * pState)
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

	if(konb_state != 4)
	{
		for(i = 0; i<3 ; i++)
		{
			if((pState->x>=LoopRectXY[i][0])
				&&(pState->x<=LoopRectXY[i][2])
				&&(pState->y>=LoopRectXY[i][1])
				&&(pState->y<=LoopRectXY[i][3]))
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
				if(pState->Pressed == 1)
				{
					konb_state = 1;
					x_temp = pState->x;
					Loopfirst_pressed_time = GetSysTime();
				}
			}
			else if(konb_state == 1)
			{
				if(pState->Pressed == 1)
				{				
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
					else if((Time - Loopfirst_pressed_time) == LONGTAPTIME)
					{
						send_msg = MSG_LONGTAP;
						konb_state = 1;
					}
					else
					{
						konb_state = 1;
					}				
				}
				else if(pState->Pressed == 0)
				{
					if((Time - Loopfirst_pressed_time)< SHORTTAPTIME)
					{
						Loopfirst_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if((Time - Loopfirst_pressed_time) > LONGTAPTIME)
					{
						konb_state = 0;
					}
				}
			}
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
					is_para_slide = 1;
				}
				else if(pState->Pressed == 0)
				{
					konb_state = 0;
					is_para_slide = 0;
				}
			}
		}
		else
		{
			if(pState->Pressed == 1)
			{
				konb_state = 1;
				x_temp = pState->x;
				Loopfirst_pressed_time = GetSysTime();
			}
			else
			{
				konb_state = 0;
			}
		}
		if(send_msg!=0xff)
		{
			if((pState->x>=LoopRectXY[konb_id][0])
				&&(pState->x<=LoopRectXY[konb_id][2]))
			{
				TouchUserMsg.Data.v = (pState->x-LoopRectXY[konb_id][0])*100/(LoopRectXY[konb_id][2]-LoopRectXY[konb_id][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if((pState->x < LoopRectXY[konb_id][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if((pState->x > LoopRectXY[konb_id][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_1+send_msg+konb_id*4;
			if(WM_GetActiveWindow()==hWin_Loop)
			{
				WM_SendMessage(hWin_Loop, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;

	return 0;
}
static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] =
{
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_0,20, 0, 146,80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_1, 99,90,50,50, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_2,618,90,50,50, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_3, 21, 200, 120,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_4, 145,200, 120,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_5, 269,200,120,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_6, 393,200,140,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_7, 632, 200, 148, 68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "<", ID_BUTTON_8,581,290,100,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, ">", ID_BUTTON_9, 680,290,100,68, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, " ", ID_BUTTON_10, 11, 369,86,106, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, " ", ID_BUTTON_11, 703, 369,86,106, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "Text", ID_TEXT_0,326, 12,148,60, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_1, 22, 90, 70, 50, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_2, 697, 123, 59, 22, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_3,20,290,130,66, 0, 0x64, 0 },
{ TEXT_CreateIndirect, ":", ID_TEXT_4,150,290,20,66, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_5,170,290,395,66, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_6, 98, 370, 200, 50, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_7, 300, 370, 200, 50, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_8, 512, 370, 180, 50, 0, 0x64, 0 },

{ PROGBAR_CreateIndirect, "", ID_PROGBAR_0,24,151,752, 36, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_1,  109, 420, 180, 50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_2,  310, 420, 180, 50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_3,  512, 420, 180, 50, 0, 0x0, 0 },
};

void LoopDataChangeFunc(uint8_t DataIndex,uint8_t Flag)
{
    uint16_t FS_FUN;
    uint16_t LoopRecVol = 0;
	uint16_t LoopVol = 0;

	WM_HWIN hItem;

    switch(DataIndex)
    {
        case 0:
            if(LoopPage == 0)
            {
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_1);
				LoopRecVol = PROGBAR_GetValue(hItem);

                if(Flag == 1)
                {
                    if(LoopRecVol > 0)
                    {
                        LoopRecVol -= 1;
                    }
                }
                else if(Flag == 2)
                {
                    if(LoopRecVol < 99)
                    {
                        LoopRecVol += 1;
                    }
                }

				LoopRecVol = 255*LoopRecVol/99;
                SetLoopRecVol(LoopRecVol);
            }
            else if(LoopPage == 1)
            {
                GetLooperFS_Fun(0,&FS_FUN);
                if(Flag == 1)
                {
                    if(FS_FUN > 0)
                    {
                        FS_FUN--;
                    }
                }
                else if(Flag == 2)
                {
                    if(FS_FUN < (LOOPER_FS_MAX_FUN-1))
                    {
                        FS_FUN++;
                    }
                }
                SetLooperFS_Fun(0,FS_FUN);
            }
            break;
        case 1:
            if(LoopPage == 0)
            {									
            }
            else if(LoopPage == 1)
            {
                GetLooperFS_Fun(1,&FS_FUN);
                if(Flag == 1)
                {
                    if(FS_FUN > 0)
                    {
                        FS_FUN--;
                    }
                }
                else if(Flag == 2)
                {
                    if(FS_FUN < (LOOPER_FS_MAX_FUN-1))
                    {
                        FS_FUN++;
                    }
                }
                SetLooperFS_Fun(1,FS_FUN);
            }
            break;
        case 2:
            if(LoopPage == 0)
            {
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_3);
				LoopVol = PROGBAR_GetValue(hItem);

                if(Flag == 1)
                {
                    if(LoopVol > 0)
                    {
                        LoopVol -= 1;
                    }
                }
                else if(Flag == 2)
                {
                    if(LoopVol < 99)
                    {
                        LoopVol += 1;
                    }
                }

				LoopVol = 255*LoopVol/99;
                SetLoopPlayVol(LoopVol);
            }
            else if(LoopPage == 1)
            {
            }
            break;
        default:
            break;
    }
}

static  char s[6];

static char * format_loop_number(int n, char s[])
{
	if (n<0)

		n = -n;

	if(n >= 1000)
	{
		s[0] = n / 1000 + '0';
		s[1] = (n / 100) % 10 + '0';
		s[2] = (n / 10) % 10 + '0';
		s[3] = '.';
		s[4] = (n % 10) + '0';
		s[5] = '\0';
	}
	else if (n >= 100 && n<= 999)
	{
		s[0] = n / 100 + '0';
		s[1] = (n / 10) % 10 + '0';
		s[2] = '.';
		s[3] = (n % 100) % 10 + '0';
		s[4] = '\0';
	}
	else if (n >= 10 && n < 100)
	{
		s[0] = n / 10 + '0';
		s[1] = '.';
		s[2] = n % 10 + '0';
		s[3] = '\0';
	}
	else if (n < 10)
	{
		s[0] = '0';
		s[1] = '.';
		s[2] = n % 10 + '0';
		s[3] = '\0';
	}
	return s;
}

static void _cbDialog(WM_MESSAGE * pMsg)
{
	WM_HWIN hItem;
	int     NCode;
	int     Id;
	uint16_t  LoopRecVol;
	uint16_t LoopVol;
	uint16_t PRE_POST;
	uint16_t State;
	uint16_t Time;
	uint8_t      BankNum;
	uint8_t     *BankName = "";
	uint16_t LoopSpeed;
	uint16_t Order;
	uint8_t  Drumonoff;
	uint16_t  synconoff;
	uint8_t i;
	uint16_t FS_FUN;
	uint8_t FocusIndex;
    uint16_t languagetype;
	Getlanguagetype(&languagetype);
	switch (pMsg->MsgId)
	{
	case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, 0x000E0E0D);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_LOOPER));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
        if(languagetype == 8)
        {
            TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
        }
        else
        {
            TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
        }

		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_PLAY));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
		GetLoopRecTime(&Time);
		format_loop_number(Time, s);
		strcat(s, "S");
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, s);

		BankNum = GetBankNum();
		BankName = GetBankName(BankNum);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_3);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		TEXT_SetText(hItem, (char*)LoadPresetNumString(BankNum));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_4);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_5);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		TEXT_SetText(hItem, (char*)BankName);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_6);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_RECVOL));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_7);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_PREPOST));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_8);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_LOOPVOL));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
		BUTTON_SetFont(hItem, &GUI_FontHotone_Ampero_Looper_play);
		BUTTON_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_LOOPBTN);

		if(State == LOOPSTATE_REC|| State == LOOPSTATE_SUP)
		{	
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
			BUTTON_SetText(hItem, "4");

			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmdiamonds);
		}
		else if(State == LOOPSTATE_PLAY )
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
			BUTTON_SetText(hItem, "5");

			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);
		}
		else
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
			BUTTON_SetText(hItem, "4");

			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);
		}

		GetLoopPlaySpeed(&LoopSpeed);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_3);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem,LoadString(STATIC_STR_1_2SPD));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		if (LoopSpeed == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (LoopSpeed == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}

		GetLoopPlayOrder(&Order);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_4);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_REV));
		if (Order == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (Order == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}

		GetDrumONOFF(&Drumonoff);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_5);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_DRUM));
		if (Drumonoff == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (Drumonoff == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}

		GetDreamLoopSync(&synconoff);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_6);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_SYNC));
		if (synconoff == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_SYNCON);
		}
		else if (synconoff == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_SYNCOFF);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_7);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_CLEAR));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_8);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_9);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_10);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, " ");

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_11);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, ">");

		for(i=0	; i<4 ;	i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0+i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
			PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			PROGBAR_SetTextColor(hItem, 1, SetUserColor(COLOR_TEXT_LIGHT));
            PROGBAR_SetMinMax(hItem, 0, 1);
            PROGBAR_SetValue(hItem, 0);
            PROGBAR_SetText(hItem, "");
		}
		break;
	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRect(LoopStaticRectXY[0],LoopStaticRectXY[1],LoopStaticRectXY[2],LoopStaticRectXY[3]);
        for(i = 0;i<3;i++)
        {
            GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
            GUI_DrawRect(LoopRectXY[i][0], LoopRectXY[i][1], LoopRectXY[i][2], LoopRectXY[i][3]);
        }

		break;
	case WM_TIMER:

		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;

		switch (Id)
		{
		case ID_BUTTON_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					StateSele(NORMAL_WORKING_STATE);
					break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					GetLoopState(&State, 1);
					if (State == LOOPSTATE_REC)
					{
						State = LOOPSTATE_PLAY;
					}
					else if (State == LOOPSTATE_PLAY)
					{
						State = LOOPSTATE_STOP;
					}
					else if (State == LOOPSTATE_SUP)
					{
						State = LOOPSTATE_PLAY;
					}
					else if (State == LOOPSTATE_STOP)
					{
						State = LOOPSTATE_PLAY;
					}
					SetLoopState(State);
					break;
			}
			break;
		case ID_BUTTON_2:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					GetLoopState(&State, 1);
					if (State == LOOPSTATE_OFF)
					{
						State = LOOPSTATE_REC;
					}
					else if (State == LOOPSTATE_REC)
					{
						State = LOOPSTATE_PLAY;
					}
					else if (State == LOOPSTATE_PLAY)
					{
						State = LOOPSTATE_SUP;
					}
					else if (State == LOOPSTATE_SUP)
					{
						State = LOOPSTATE_PLAY;
					}
					else if (State == LOOPSTATE_STOP)
					{
						State = LOOPSTATE_SUP;
					}
					else if (State == LOOPSTATE_CLEAR)
					{
						State = LOOPSTATE_REC;
					}
					SetLoopState(State);
					break;
			}
			break;
		case ID_BUTTON_3:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					GetLoopPlaySpeed(&LoopSpeed);
					if (LoopSpeed == 0)
					{
						LoopSpeed = 1;
						SetLoopPlaySpeed(LoopSpeed);
					}
					else if (LoopSpeed == 1)
					{
						LoopSpeed = 0;
						SetLoopPlaySpeed(LoopSpeed);
					}
					break;
			}
			break;
		case ID_BUTTON_4:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					GetLoopState(&State, 1);
					if (State == LOOPSTATE_REC || State == LOOPSTATE_SUP)
					{
						SetLoopState(LOOPSTATE_PLAY);
					}
					H_Delay(10);
					GetLoopPlayOrder(&Order);
					if (Order == 0)
					{
						Order = 1;
						SetLoopPlayOrder(Order);
					}
					else if (Order == 1)
					{
						Order = 0;
						SetLoopPlayOrder(Order);
					}
					break;
			}
			break;
		case ID_BUTTON_5:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
					break;
			case WM_NOTIFICATION_RELEASED:
					GetDrumONOFF(&Drumonoff);
					if (Drumonoff == 1)
					{
						Drumonoff = 0;
					}
					else if (Drumonoff == 0)
					{
						Drumonoff = 1;
					}
					DrumONOFF(Drumonoff);
					break;
			}
			break;
		case ID_BUTTON_6:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					GetDrumONOFF(&Drumonoff);
					GetLoopState(&State, 1);
					if ((State == LOOPSTATE_OFF) && (Drumonoff == 1))
					{
						GetDreamLoopSync(&synconoff);
						if (synconoff == 1)
						{
						synconoff = 0;
						}
						else if (synconoff == 0)
						{
						synconoff = 1;
						}
						SetDreamLoopSync(synconoff);
					}
					break;
			}
			break;
		case ID_BUTTON_7:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					SetLoopState(LOOPSTATE_CLEAR);
					break;
			}
			break;
		case ID_BUTTON_8:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					BankNum = GetBankNum();
					if (BankNum == 0)
					{
						BankNum = 197;
					}
					else
					{
						BankNum = BankNum - 1;
					}
					ReadParaSet(BankNum, 1, (PresetPara_t *)&HardwareParamter.PresetPara);

					break;
			}
			break;
		case ID_BUTTON_9:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					BankNum = GetBankNum();
					if (BankNum == 197)
					{
						BankNum = 0;
					}
					else
					{
						BankNum = BankNum + 1;
					}
					ReadParaSet(BankNum, 1, (PresetPara_t *)&HardwareParamter.PresetPara);
			}
			break;
		case ID_BUTTON_10:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					if (LoopPage == 1)
					{
						LoopPage = 0;
					}

					break;
			}
			break;
		case ID_BUTTON_11:
			switch (NCode)
			{
			case WM_NOTIFICATION_RELEASED:
					if (LoopPage == 0)
					{
						LoopPage = 1;
					}
					break;
			}
			break;
		}
		break;

		case MY_MESSAGE_1:
		case MY_MESSAGE_5:
		case MY_MESSAGE_9:

			if (pMsg->MsgId == MY_MESSAGE_1)
			{
				FocusIndex = 0;
				Looper_touchClickMsg.leftPointX = 109;
			}
			if (pMsg->MsgId == MY_MESSAGE_5)
			{
				FocusIndex = 1;
				Looper_touchClickMsg.leftPointX = 310;
			}
			if (pMsg->MsgId == MY_MESSAGE_9)
			{
				FocusIndex = 2;
				Looper_touchClickMsg.leftPointX = 512;
			}

			Looper_touchClickMsg.curPlaceX = Looper_State.x;
			Looper_touchClickMsg.touchLength = 180;
			uint8_t touchClickChangeSta;
			if ((Looper_touchClickMsg.curPlaceX - Looper_touchClickMsg.leftPointX) > (Looper_touchClickMsg.touchLength / 2)){
				touchClickChangeSta = 2;
			} else {
				touchClickChangeSta = 1;
			}
			LoopDataChangeFunc(FocusIndex, touchClickChangeSta);

			if((FocusIndex == 1)&&(LoopPage == 0))
            {
                GetLoopPRE_POST(&PRE_POST);
                if(PRE_POST == 0)
                {
                    SetLoopState(LOOPSTATE_CLEAR);	
                    PRE_POST = 1;
                    SetLoopPRE_POST(PRE_POST);
                }
                else if(PRE_POST == 1)
                {
                    SetLoopState(LOOPSTATE_CLEAR);
                    PRE_POST = 0;
                    SetLoopPRE_POST(PRE_POST);
                }
            }
			break;
		case MY_MESSAGE_2:
		case MY_MESSAGE_6:
		case MY_MESSAGE_10:	
			break;
		case MY_MESSAGE_3:
		case MY_MESSAGE_4:
		case MY_MESSAGE_7:
		case MY_MESSAGE_8:
		case MY_MESSAGE_11:
		case MY_MESSAGE_12:
			if((pMsg->MsgId == MY_MESSAGE_3)||(pMsg->MsgId == MY_MESSAGE_4))
			{
				FocusIndex = 0;
			}
			if((pMsg->MsgId == MY_MESSAGE_7)||(pMsg->MsgId == MY_MESSAGE_8))
			{
				FocusIndex = 1;
			}
			if((pMsg->MsgId == MY_MESSAGE_11)||(pMsg->MsgId == MY_MESSAGE_12))
			{
				FocusIndex = 2;
			}
			switch(FocusIndex)
			{
				case 0:
					if(LoopPage == 0)
					{
						LoopRecVol=255*pMsg->Data.v/100;
						SetLoopRecVol(LoopRecVol);
					}
					else if(LoopPage == 1)
					{
						FS_FUN = (LOOPER_FS_MAX_FUN-1)*pMsg->Data.v/100;
						SetLooperFS_Fun(0,FS_FUN);
					}
					break;
				case 1:
					if(LoopPage == 0)
					{									
						GetLoopPRE_POST(&PRE_POST);
						if ((PRE_POST == 0)&&(pMsg->Data.v>=50))
						{
							SetLoopState(LOOPSTATE_CLEAR);	
							PRE_POST = 1;
							SetLoopPRE_POST(PRE_POST);
						}
						else if ((PRE_POST == 1)&&(pMsg->Data.v<50))
						{
							SetLoopState(LOOPSTATE_CLEAR);
							PRE_POST = 0;
							SetLoopPRE_POST(PRE_POST);
						}
					}
					else if(LoopPage == 1)
					{
						FS_FUN = (LOOPER_FS_MAX_FUN-1)*pMsg->Data.v/100;
						SetLooperFS_Fun(1,FS_FUN);
					}
					break;
				case 2:
					if(LoopPage == 0)
					{
						LoopVol=255*pMsg->Data.v/100;
						SetLoopPlayVol(LoopVol);
					}
					else if(LoopPage == 1)
					{
					}
					break;
				default:
					break;
			}
		break;
	default:
		WM_DefaultProc(pMsg);
		break;
	}
}

void LoopWork1ms(void)
{
	WM_HWIN hItem;
	uint8_t BankNum;
	uint16_t PRE_POST;
	uint16_t Time;
	static uint16_t DspLoopState=0;
	uint8_t     *BankName = "";
	uint16_t Progress;
	char ch[5];
	static uint16_t LoopRevVol_pre = 0xffff;
	static uint16_t LoopVol_pre = 0xffff;
	static uint16_t PRE_POST_pre = 0xffff;
	static uint16_t PlayBack_pre = 0xffff;
	static uint16_t Loop12Speed_pre = 0xffff;
	static uint16_t Progress_pre1 = 0xffff;
	static uint16_t Progress_pre2 = 0xffff;
	static uint16_t time_pre = 0;
	static uint8_t Drumonoff_pre = 0;
	static uint16_t SYNConoff_pre = 0;
	static uint8_t BankNum_pre = 0;
	static uint8_t LoopPage_pre = 0;
	uint16_t LoopRevVol;
	uint16_t LoopVol;
	uint16_t Loop12Speed;
	uint16_t PlayBack;
	uint8_t Drumonoff;
	uint16_t SYNConoff;
	static char RecLevel[20], LoopLevel[20];
	static uint16_t FS_FUN_pre[3];
	uint16_t FS_FUN;
	static uint16_t State_pre=0xff;
	uint8_t i;
	WM_SelectWindow(hWin_Loop);	
	LoopTouchUserFunc(&Looper_State);
	BankNum = GetBankNum();
	if(LoopClearFlag == 1)
	{
		if(GetSysTime() - LoopClear_led_flash_start_time > 500)
		{
			LoopClearFlag = 0;
		}
	}
	if(BankNum_pre != BankNum)
	{
		hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_3);
		TEXT_SetText(hItem, (char*)LoadPresetNumString(BankNum));
		hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_5);
		BankName = GetBankName(BankNum);
		TEXT_SetText(hItem, (char*)BankName);
		BankNum_pre = BankNum;
	}
	GetDreamLoopSync(&SYNConoff);
	if(SYNConoff_pre != SYNConoff)
	{
		hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_6);
		if (SYNConoff == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_SYNCON);
		}
		else if (SYNConoff == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_SYNCOFF);
		}
		SYNConoff_pre = SYNConoff;
	}
	GetDrumONOFF(&Drumonoff);
	if(Drumonoff_pre != Drumonoff)
	{
		hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_5);
		if (Drumonoff == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (Drumonoff == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}
		Drumonoff_pre = Drumonoff;
	}
	GetLoopPlaySpeed(&Loop12Speed);
	if(Loop12Speed_pre != Loop12Speed)
	{
		hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_3);
		if (Loop12Speed == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (Loop12Speed == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}
		Loop12Speed_pre = Loop12Speed;
	}
	GetLoopPlayOrder(&PlayBack);
	if(PlayBack_pre != PlayBack)
	{
		hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_4);
		if (PlayBack == 1)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOn);
		}
		else if (PlayBack == 0)
		{
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BtnOff);
		}
		PlayBack_pre = PlayBack;
	}
	if(LoopPage_pre != LoopPage)
	{
		LoopReDrawFlag = 1;
		if(LoopPage == 0)
		{
			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_10);
			BUTTON_SetText(hItem, " ");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_11);
			BUTTON_SetText(hItem, ">");

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_6);
			TEXT_SetText(hItem, LoadString(STATIC_STR_RECVOL));

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_7);
			TEXT_SetText(hItem, LoadString(STATIC_STR_PREPOST));

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_8);
			TEXT_SetText(hItem, LoadString(STATIC_STR_LOOPVOL));
		}
		else if(LoopPage == 1)
		{
            hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_3);
            PROGBAR_SetMinMax(hItem, 0, (LOOPER_FS_MAX_FUN-1));
            PROGBAR_SetValue(hItem, 0);
            PROGBAR_SetText(hItem, " ");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_10);
			BUTTON_SetText(hItem, "<");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_11);
			BUTTON_SetText(hItem, " ");

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_6);
			TEXT_SetText(hItem, LoadString(STATIC_STR_FS1FUNC));

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_7);
			TEXT_SetText(hItem, LoadString(STATIC_STR_FS2FUNC));

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_8);
			TEXT_SetText(hItem, "");
		}		
	}
	if(LoopPage == 0)
	{
		GetLoopRecVol(&LoopRevVol);
		if((LoopRevVol != LoopRevVol_pre)||(LoopReDrawFlag ==1))
		{			
			LoopRevVol_pre = LoopRevVol;
			LoopRevVol = (uint16_t)((float)LoopRevVol*99/255+0.5f);
			myitoa(LoopRevVol, RecLevel, 10);
			hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_1);
			PROGBAR_SetMinMax(hItem, 0, 99);
			PROGBAR_SetValue(hItem, LoopRevVol);
			PROGBAR_SetText(hItem, RecLevel);			
		}

		GetLoopPlayVol(&LoopVol);
		if((LoopVol != LoopVol_pre)||(LoopReDrawFlag ==1))
		{
			LoopVol_pre = LoopVol;
			LoopVol = (uint16_t)((float)LoopVol*99/255+0.5f);
			myitoa(LoopVol, LoopLevel, 10);
			hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_3);
			PROGBAR_SetMinMax(hItem, 0, 99);
			PROGBAR_SetValue(hItem, LoopVol);
			PROGBAR_SetText(hItem, LoopLevel);			
		}
		GetLoopPRE_POST(&PRE_POST);
		if((PRE_POST_pre != PRE_POST)||(LoopReDrawFlag ==1))
		{
			PRE_POST_pre = PRE_POST;
			hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_2);
			PROGBAR_SetMinMax(hItem, 0, 1);
			PROGBAR_SetValue(hItem, PRE_POST);
			if(PRE_POST == 0)
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_POST));	
			}
			else
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_PRE));
			}
		}
	}
	else if(LoopPage == 1)
	{
		for(i=0;i<2;i++)
		{
			GetLooperFS_Fun(i,&FS_FUN);
			if((FS_FUN_pre[i] != FS_FUN)||(LoopPage_pre != LoopPage))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_1+i);
				PROGBAR_SetMinMax(hItem, 0, (LOOPER_FS_MAX_FUN-1));
				PROGBAR_SetValue(hItem, FS_FUN);
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_LOOPER_RECPLAY+FS_FUN));
				FS_FUN_pre[i] = FS_FUN;			
			}
		}
	}
	LoopPage_pre = LoopPage;
	GetLoopState(&DspLoopState, 1);
	GetLoopRecTime(&Time);
	GetLoopPRE_POST(&PRE_POST);
	if(DspLoopState != State_pre)
	{
		Progress_pre1 = 0xffff;
		Progress_pre2 = 0xffff;
		time_pre = 0xffff;
		if(DspLoopState == LOOPSTATE_REC|| DspLoopState == LOOPSTATE_SUP)
		{	
			if (DspLoopState == LOOPSTATE_SUP)
			{
				set_cnt_value(10);
			}
			else
			{
				reset_cnt_value();
			}
			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_1);
			BUTTON_SetText(hItem, "4");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmdiamonds);
		}
		else if(DspLoopState == LOOPSTATE_PLAY )
		{
			set_cnt_value(10);
			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_1);
			BUTTON_SetText(hItem, "5");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);
		}
		else
		{
			reset_cnt_value();

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_1);
			BUTTON_SetText(hItem, "4");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);
		}
	}
	if(PRE_POST == 1)
	{
		if((DspLoopState == LOOPSTATE_OFF)&&((DspLoopState != State_pre)||(LoopReDrawFlag ==1)))
		{
			hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
			PROGBAR_SetMinMax(hItem, 0, 1000);
			PROGBAR_SetValue(hItem, 0);
			PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);

			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 1000)
			{
				format_loop_number(Time, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
		else if(DspLoopState == LOOPSTATE_REC)
		{
			if((time_pre != Time)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, 1000);
				PROGBAR_SetValue(hItem, Time);
				PROGBAR_SetBarColor(hItem, 0, GUI_RED);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);

				hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
				if(Time <= 1000)
				{
					format_loop_number(Time, ch);
					strcat(ch, "S");
					TEXT_SetText(hItem, ch);
				}
				time_pre = Time;
			}
		}
		else if(DspLoopState == LOOPSTATE_PLAY)
		{
			if ((DspLoopState != State_pre)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_1);
				BUTTON_SetText(hItem, "5");

				hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_2);
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);
			}

			GetLoopPlayProgress(&Progress, 1);
			Progress += 1;
			if(Progress >=Time)
			{
				Progress = Time;
			}
			if((Progress != Progress_pre1)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, Time);
				PROGBAR_SetValue(hItem, Progress);
				PROGBAR_SetBarColor(hItem, 0, GUI_GREEN);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);
				Progress_pre1 = Progress;
			}
			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 1000)
			{
				format_loop_number(Progress, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
		else if(DspLoopState == LOOPSTATE_SUP|| DspLoopState == LOOPSTATE_STOP)
		{
			GetLoopPlayProgress(&Progress, 1);
			if((Progress != Progress_pre2)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, Time);
				PROGBAR_SetValue(hItem, Progress);
				PROGBAR_SetBarColor(hItem, 0, GUI_RED);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);
				Progress_pre2 = Progress;
			}
			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 1000)
			{
				format_loop_number(Progress, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
	}
	else
	{
		if((DspLoopState == LOOPSTATE_OFF)&&((DspLoopState != State_pre)||(LoopReDrawFlag ==1)))
		{
			hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
			PROGBAR_SetMinMax(hItem, 0, 500);
			PROGBAR_SetValue(hItem, 0);
			PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);
			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 500)
			{
				format_loop_number(Time, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
		else if(DspLoopState == LOOPSTATE_REC)
		{
			if((time_pre != Time)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, 500);
				PROGBAR_SetValue(hItem, Time);
				PROGBAR_SetBarColor(hItem, 0, GUI_RED);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);

				hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
				if(Time <= 500)
				{
					format_loop_number(Time, ch);
					strcat(ch, "S");					
					TEXT_SetText(hItem, ch);
				}
				time_pre = Time;
			}
		}
		else if(DspLoopState == LOOPSTATE_PLAY)
		{
			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_1);
			BUTTON_SetText(hItem, "5");

			hItem = WM_GetDialogItem(hWin_Loop, ID_BUTTON_2);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcircle);

			GetLoopPlayProgress(&Progress, 1);
			Progress += 1;
			if(Progress >=Time)
			{
				Progress = Time;
			}
			if((Progress != Progress_pre1)||(LoopReDrawFlag ==1))
			{
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, Time);
				PROGBAR_SetValue(hItem, Progress);
				PROGBAR_SetBarColor(hItem, 0, GUI_GREEN);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);
				Progress_pre1 = Progress;
			}
			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 500)
			{
				format_loop_number(Progress, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
		else if((DspLoopState == LOOPSTATE_SUP || DspLoopState == LOOPSTATE_STOP))
		{
			if((Progress != Progress_pre2)||(LoopReDrawFlag ==1))
			{
				GetLoopPlayProgress(&Progress, 1);
				hItem = WM_GetDialogItem(hWin_Loop, ID_PROGBAR_0);
				PROGBAR_SetSkinClassic(hItem);
				PROGBAR_SetMinMax(hItem, 0, Time);
				PROGBAR_SetValue(hItem, Progress);
				PROGBAR_SetBarColor(hItem, 0, GUI_RED);
				PROGBAR_SetBarColor(hItem, 1, GUI_BLACK);
				Progress_pre2 = Progress;
			}
			hItem = WM_GetDialogItem(hWin_Loop, ID_TEXT_2);
			if(Time <= 500)
			{
				format_loop_number(Progress, ch);
				strcat(ch, "S");
				TEXT_SetText(hItem, ch);
			}
		}
	}	
	LoopReDrawFlag = 0;
	State_pre = DspLoopState;
	Wah_ONOFF();
	GUI_Exec();
}

void LoopWorkInit(void)
{
	get_original_cnt_value();

	para_rect.x0 = LoopRectXY[0][0];
	para_rect.y0 = LoopRectXY[0][1];
	para_rect.x1 = LoopRectXY[2][2];
	para_rect.y1 = LoopRectXY[2][3];

	LoopClearFlag = 0;
	LoopReDrawFlag = 1;
	LoopPage = 0;
	hWin_Loop = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	GUI_Exec();
}

void LoopWorkDeInit(void)
{
	LoopClearFlag = 0;
	GUI_EndDialog(hWin_Loop, 0);
	reset_cnt_value();
	GUI_Exec();
}

static void Looper_RECPLAY(void)
{
	uint16_t State;
	GetLoopState(&State, 1);
	if (State == LOOPSTATE_OFF)
	{
		SetLoopState(LOOPSTATE_REC);
	}
	else if (State == LOOPSTATE_REC)
	{
		SetLoopState(LOOPSTATE_PLAY);
	}
	else if (State == LOOPSTATE_PLAY)
	{
		SetLoopState(LOOPSTATE_SUP);
	}
	else if (State == LOOPSTATE_SUP)
	{
		SetLoopState(LOOPSTATE_PLAY);	
	}
	else if (State == LOOPSTATE_STOP)
	{
		SetLoopState(LOOPSTATE_PLAY);
	}
	else if(State == LOOPSTATE_CLEAR)
	{
		SetLoopState(LOOPSTATE_REC);	
	}
}

static void Looper_STOP(void)
{
	uint16_t State;
	GetLoopState(&State, 1);	
	SetLoopState(LOOPSTATE_STOP);
}

static void Looper_CLEAR(void)
{
	if (LoopClearFlag == 0)
	{
		LoopClearFlag = 1;
		LoopClear_led_flash_start_time = GetSysTime();
		SetLoopState(LOOPSTATE_CLEAR);
	}
}

static void Looper_12SPD(void)
{
	uint16_t Speed;
	GetLoopPlaySpeed(&Speed);
	if (Speed == 0)
	{
		Speed = 1;
		SetLoopPlaySpeed(Speed);
	}
	else if (Speed == 1)
	{
		Speed = 0;
		SetLoopPlaySpeed(Speed);
	}
}

static void Looper_REV(void)
{
	uint16_t Order;
	uint16_t State;
	GetLoopState(&State, 1);
	if (State == LOOPSTATE_REC || State == LOOPSTATE_SUP)
	{
		SetLoopState(LOOPSTATE_PLAY);
	}
	H_Delay(10);
	GetLoopPlayOrder(&Order);
	if (Order == 0)
	{
		Order = 1;
		SetLoopPlayOrder(Order);
	}
	else if (Order == 1)
	{
		Order = 0;
		SetLoopPlayOrder(Order);
	}
}

static void Looper_Exit(void)
{
	StateSele(NORMAL_WORKING_STATE);
}

static void Looper_DRUM_ONOFF(void)
{
	uint8_t  Drumonoff;
	GetDrumONOFF(&Drumonoff);
	if(Drumonoff==0)
	{
		Drumonoff=1;
	}
	else
	{
		Drumonoff=0;
	}
	DrumONOFF(Drumonoff);
}

static void Looper_DRUMLOOPER_PLAY(void)
{
	uint16_t State;
	uint8_t  Drumonoff;
	GetDrumONOFF(&Drumonoff);
	if(Drumonoff == 0)
	{
		DrumONOFF(1);
	}
	GetLoopState(&State, 1);
	if (State == LOOPSTATE_OFF)
	{
		SetLoopState(LOOPSTATE_REC);
	}
	else if (State == LOOPSTATE_REC)
	{
		SetLoopState(LOOPSTATE_PLAY);
	}
	else if (State == LOOPSTATE_PLAY)
	{
		SetLoopState(LOOPSTATE_SUP);
	}
	else if (State == LOOPSTATE_SUP)
	{
		SetLoopState(LOOPSTATE_PLAY);	
	}
	else if (State == LOOPSTATE_STOP)
	{
		SetLoopState(LOOPSTATE_PLAY);
	}
	else if(State == LOOPSTATE_CLEAR)
	{
		SetLoopState(LOOPSTATE_REC);	
	}
}

static void Looper_DRUMLOOPER_STOP(void)
{
	uint16_t State;
	GetLoopState(&State, 1);
	uint8_t  Drumonoff;
	GetDrumONOFF(&Drumonoff);
	if(Drumonoff == 1)
	{
		DrumONOFF(0);
	}	
	SetLoopState(LOOPSTATE_STOP);
}

uint32_t LoopWorkProcess(void * Message, uint8_t flag)
{
	uint16_t FS_FUN;
	t_msg *msg = ((t_msg *)Message);
	if (msg->u64.type == TOUCH_TYPE)
	{
		Looper_State.x = ((int)(msg->u64.time & 0x0000ffff));
		Looper_State.y = 480 - (int)(msg->u64.time >> 16);
		Looper_State.Pressed = msg->u64.val;
		Looper_State.Layer = msg->u64.spec;

		if (is_para_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(Looper_State.x), (uint32_t *)&(Looper_State.y), para_rect.x0, para_rect.y0, para_rect.x1, para_rect.y1);
		}

		GUI_TOUCH_StoreStateEx(&Looper_State);
		GUI_Exec();
	}
	else if (msg->u64.type == ADC_TYPE && flag == 0)
	{
		if (msg->u64.id == EXPADC2_4)
		{
			EXPProcess(GetADVal(EXPADC2_4), 1);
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
    else if (msg->u64.type == KEY_TYPE)
	{
		if ((msg->u64.id == KEY_FS_ID_1)||(msg->u64.id == KEY_FS_ID_2))
		{
			GetLooperFS_Fun((msg->u64.id),&FS_FUN);

			if (msg->u64.val == key_pressed)
			{	
				if (LOOPER_FS_FUNC[FS_FUN] != Looper_Exit)
					LOOPER_FS_FUNC[FS_FUN]();				
			}
			else if (msg->u64.val == key_pressed_released)
			{
				if (LOOPER_FS_FUNC[FS_FUN] == Looper_Exit)
					LOOPER_FS_FUNC[FS_FUN]();
			}
			else if (msg->u64.val == key_short_held)
			{
				if(FS_FUN == LOOPER_FS_FX)
				{
					Looper_12SPD();
					Looper_REV();
				}
				if(FS_FUN == LOOPER_FS_STOPCLEAR)
				{
					Looper_CLEAR();
				}
				else if(FS_FUN == LOOPER_FS_DRUMLOOPER_STOP)
				{
					uint8_t  Drumonoff;
					GetDrumONOFF(&Drumonoff);
					if(Drumonoff == 1)
					{
						DrumONOFF(0);
					}
					Looper_CLEAR();
				}
			}
			else if (msg->u64.val == key_long_held)
			{
			}
		}
		else
		{
			FS_Process(msg);
		}
	}
	else if (msg->u64.type == DOUBLE_KEY_TYPE)
	{
		FS_Process(msg);
	}
	EXP_Process(msg);
	return 0;
}
