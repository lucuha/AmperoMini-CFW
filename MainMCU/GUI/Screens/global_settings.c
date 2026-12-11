/*
 * 显示全局设置菜单并处理设备设置的调整。
 * Displays the global settings menu and handles changes to device settings.
 */

#include "global_settings.h"
#include "WM.h"
#ifdef AMPERO_FLEX_CHAIN
#include <stdio.h>
#include "flexible_wire.h"
#endif

static uint8_t is_para_slide = 0;
static GUI_RECT para_rect;

static WM_HWIN CreateGlobalWorkWindow(void);
static WM_HWIN hWinGlobalWork;

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_2 (GUI_ID_USER + 0x03)
#define ID_BUTTON_3 (GUI_ID_USER + 0x04)
#define ID_BUTTON_4 (GUI_ID_USER + 0x05)
#define ID_BUTTON_5 (GUI_ID_USER + 0x06)
#define ID_BUTTON_6 (GUI_ID_USER + 0x07)

#define ID_BUTTON_11 (GUI_ID_USER + 0x0C)
#define ID_BUTTON_12 (GUI_ID_USER + 0x0D)
#define ID_BUTTON_13 (GUI_ID_USER + 0x0E)

#define ID_TEXT_0 (GUI_ID_USER + 0x10)
#define ID_TEXT_1 (GUI_ID_USER + 0x11)
#define ID_TEXT_2 (GUI_ID_USER + 0x12)
#define ID_TEXT_3 (GUI_ID_USER + 0x13)
#define ID_PROGBAR_0 (GUI_ID_USER + 0x14)
#define ID_PROGBAR_1 (GUI_ID_USER + 0x15)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x16)
#define ID_TEXT_7 (GUI_ID_USER + 0x17)
#define ID_TEXT_8 (GUI_ID_USER + 0x18)
#define ID_TEXT_USAGE (GUI_ID_USER + 0x19)
#ifdef AMPERO_AUDIO_PROFILE
#define ID_TEXT_TRIP (GUI_ID_USER + 0x1a)
#define ID_TEXT_LEARN (GUI_ID_USER + 0x1b)
#endif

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

extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_io;
extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_usbaudio;
extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_factoryreset;
extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_exp2fs;
extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_display;
extern GUI_CONST_STORAGE GUI_BITMAP bmglobal_Icon_about;
extern GUI_CONST_STORAGE GUI_BITMAP bmcopyright_sign;

GUI_CONST_STORAGE GUI_BITMAP *GlobalBitmap[] =
{
	&bmglobal_Icon_io,&bmglobal_Icon_usbaudio,&bmglobal_Icon_exp2fs,
	&bmglobal_Icon_display,&bmglobal_Icon_about,&bmglobal_Icon_factoryreset
};

const uint8_t GlobalText[6] = 
{
	STATIC_STR_GLOBAL_IO, STATIC_STR_GLOBAL_USB, STATIC_STR_GLOBAL_EXP2FS,
	STATIC_STR_GLOBAL_DISPLAY, STATIC_STR_GLOBAL_ABOUT, STATIC_STR_GLOBAL_FRESET
};

#define IO_INDEX 0
#define USB_INDEX 1
#define EXP2FS_INDEX 2
#define DISPLAY_INDEX 3
#define ABOUT_INDEX 4
#define FACTORY_RST_INDEX 5

#define KONB1_INDEX		0
#define KONB2_INDEX		1
#define KONB3_INDEX		2

const char *ch[] = {"Omni", "1","2","3","4","5","6","7","8","9","10","11","12","13","14","15","16" };
const char *dB[] = {"-20dB","-19dB","-18dB","-17dB","-16dB","-15dB","-14dB","-13dB",
					"-12dB","-11dB","-10dB","-9dB", "-8dB", "-7dB", "-6dB", "-5dB",
					"-4dB", "-3dB", "-2dB", "-1dB", "0dB",  "+1dB", "+2dB", "+3dB",
					"+4dB", "+5dB", "+6dB", "+7dB", "+8dB", "+9dB", "+10dB", "+11dB",
					"+12dB", "+13dB", "+14dB", "+15dB", "+16dB", "+17dB", "+18dB", "+19dB", 
					"+20dB"};
const char *TimeStr[] = {"", "1", "5", "10","20","30","40","50","60",};

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] =
{
	{WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_0, 20, 0, 146, 80, 0, 0x0, 0},

	{BUTTON_CreateIndirect, "Button", ID_BUTTON_1, 60, 92, 180, 124, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_2, 310, 92, 180, 124, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_3, 560, 92, 180, 124, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_4, 60, 228, 180, 124, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_5, 310, 228, 180, 124, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "Button", ID_BUTTON_6, 560, 228, 180, 124, 0, 0x0, 0},

	{BUTTON_CreateIndirect, "<", ID_BUTTON_11, 11, 369, 86, 106, 0, 0x0, 0},
	{BUTTON_CreateIndirect, ">", ID_BUTTON_12, 703, 369, 86, 106, 0, 0x0, 0},
#ifdef AMPERO_FLEX_CHAIN
    {BUTTON_CreateIndirect, "Button", ID_BUTTON_13, 108, 452, 22, 20, 0, 0x0, 0},
#else
    {BUTTON_CreateIndirect, "Button", ID_BUTTON_13, 108, 437, 22, 20, 0, 0x0, 0},
#endif

	{TEXT_CreateIndirect, "GLOBAL", ID_TEXT_0, 323, 30, 154, 22, 0, 0x64, 0},
	{TEXT_CreateIndirect, "Text", ID_TEXT_1, 98, 370, 200, 50, 0, 0x64, 0},
	{TEXT_CreateIndirect, "Text", ID_TEXT_2, 300, 370, 200, 50, 0, 0x64, 0},
	{TEXT_CreateIndirect, "Text", ID_TEXT_3, 512, 370, 180, 50, 0, 0x64, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_0, 109, 420, 180, 50, 0, 0x0, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_1, 310, 420, 180, 50, 0, 0x0, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_2, 512, 420, 180, 50, 0, 0x0, 0},
#ifdef AMPERO_FLEX_CHAIN
    {TEXT_CreateIndirect, " ", ID_TEXT_7, 108, 369, 580, 30, 0, 0x0, 0},
    {TEXT_CreateIndirect, " ", ID_TEXT_USAGE, 108, 399, 584, 16, 0, 0x0, 0},
#ifdef AMPERO_AUDIO_PROFILE
    {TEXT_CreateIndirect, " ", ID_TEXT_TRIP, 108, 415, 584, 16, 0, 0x0, 0},
    {TEXT_CreateIndirect, " ", ID_TEXT_LEARN, 108, 431, 584, 16, 0, 0x0, 0},
#endif
    {TEXT_CreateIndirect, " ", ID_TEXT_8, 130, 447, 570, 30, 0, 0x0, 0},
#else
    {TEXT_CreateIndirect, " ", ID_TEXT_7, 108, 369, 502, 51, 0, 0x0, 0},
	{TEXT_CreateIndirect, " ", ID_TEXT_8, 130, 420, 570, 55, 0, 0x0, 0},
#endif
};

static const uint16_t GlobalRectXY[11][4] =
{
	{58, 91, 184 + 58, 216},
	{308, 91, 184 + 308, 216},
	{558, 91, 184 + 558, 216},
	{58, 227, 184 + 58, 352},
	{308, 227, 184 + 308, 352},
	{558, 227, 184 + 558, 352},
	{11, 369, 11 + 86, 369 + 106},
	{103, 368, 103 + 192, 476},
	{304, 368, 304 + 192, 476},
	{505, 368, 505 + 192, 476},
	{703, 369, 703 + 86, 369 + 106},
};

uint8_t GlobalMainSelIndex_pre = 0;
uint8_t GlobalMainSelIndex = 0;
uint8_t GlobalSecondPage = 0;
uint8_t GlobalSecondPage_pre = 0;
uint32_t GLOBAL_BackState = GLOBAL_WORK_STATE;
uint8_t GlobalRedrawFlag = 0;
GUI_PID_STATE GlobalState;
TouchClickMessage Global_touchClickMsg;

static int _DrawSkinFlex_BTN(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	char acBuffer[30];
	GUI_RECT Rect;
	switch (pDrawItemInfo->Cmd)
	{
	case WIDGET_ITEM_DRAW_TEXT:
		BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
		GUI_SetTextMode(GUI_TM_TRANS);
		Rect.x0 = pDrawItemInfo->x0;
		Rect.y0 = pDrawItemInfo->y0 + 80;
		Rect.x1 = pDrawItemInfo->x1;
		Rect.y1 = pDrawItemInfo->y1;
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_SPECIAL));
		GUI_SetFont(&GUI_Fontmp100ENCNRegular30);
		GUI_DispStringInRect(acBuffer, &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		break;
	case WIDGET_ITEM_DRAW_BACKGROUND:
		GUI_SetPenSize(3);
		GUI_SetColor(SetUserColor(COLOR_BK));
		GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
		break;
	default:
		return BUTTON_DrawSkinFlex(pDrawItemInfo);
	}
	return 0;
}

void GlobalFocusFunc(uint8_t  MainSelIndex)
{
	uint8_t i = 0;

	GUI_SetPenSize(1);

	GUI_SetColor(SetUserColor(COLOR_SEL_LINE));	
	GUI_DrawRoundedRect(GlobalRectXY[MainSelIndex][0], GlobalRectXY[MainSelIndex][1], GlobalRectXY[MainSelIndex][2], GlobalRectXY[MainSelIndex][3],3);

	if (MainSelIndex < ABOUT_INDEX)
	{
		for (i = 7; i < 10; i++)
		{
			GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
			GUI_DrawRoundedRect(GlobalRectXY[i][0], GlobalRectXY[i][1], GlobalRectXY[i][2], GlobalRectXY[i][3], 3);
		}
	}
	else if(MainSelIndex == ABOUT_INDEX)
	{
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRoundedRect(103, 368, 505 + 192, 476, 3);
	}
}

uint32_t Globalfirst_pressed_time;
uint32_t Globalfirst_unpressed_time;

static uint8_t  GlobalTouchUserFunc(const GUI_PID_STATE * pState)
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

	if (konb_state != 4)
	{
		for (i = 0; i < 3; i++)
		{
			if ((pState->x >= GlobalRectXY[i + 7][0]) &&
				(pState->x <= GlobalRectXY[i + 7][2]) &&
				(pState->y >= GlobalRectXY[i + 7][1]) &&
				(pState->y <= GlobalRectXY[i + 7][3]))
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
	if (konb_id != 0xff)
	{
		if (konb_id_pre == konb_id)
		{
			if (konb_state == 0)
			{
				if (pState->Pressed == 1)
				{
					konb_state = 1;
					x_temp = pState->x;
					Globalfirst_pressed_time = GetSysTime();
				}
			}
			else if (konb_state == 1)
			{
				if (pState->Pressed == 1)
				{
					if ((x_temp + Filter_data) < pState->x)
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_ADD;
					}
					else if ((x_temp - Filter_data) > (pState->x))
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_SUB;
					}
					else if ((Time - Globalfirst_pressed_time) == LONGTAPTIME)
					{
						send_msg = MSG_LONGTAP;
						konb_state = 1;
					}
					else
					{
						konb_state = 1;
					}
				}
				else if (pState->Pressed == 0)
				{
					if ((Time - Globalfirst_pressed_time) < SHORTTAPTIME)
					{
						Globalfirst_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if ((Time - Globalfirst_pressed_time) > LONGTAPTIME)
					{
						konb_state = 0;
					}
				}
			}
			else if (konb_state == 4)
			{
				if (pState->Pressed == 1)
				{
					if (x_temp < (pState->x))
					{
						x_temp = pState->x;
						send_msg = MSG_ADD;
					}
					else if (x_temp > (pState->x))
					{
						x_temp = pState->x;
						send_msg = MSG_SUB;
					}
					is_para_slide = 1;
				}
				else if (pState->Pressed == 0)
				{
					konb_state = 0;
					is_para_slide = 0;
				}
			}
		}
		else
		{
			if (pState->Pressed == 1)
			{
				konb_state = 1;
				x_temp = pState->x;
				Globalfirst_pressed_time = GetSysTime();
			}
			else
			{
				konb_state = 0;
			}
		}
		if (send_msg != 0xff)
		{
			if ((pState->x >= GlobalRectXY[konb_id + 7][0]) &&
				(pState->x <= GlobalRectXY[konb_id + 7][2]))
			{
				TouchUserMsg.Data.v = (pState->x - GlobalRectXY[konb_id + 7][0]) * 100 / (GlobalRectXY[konb_id + 7][2] - GlobalRectXY[konb_id + 7][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if ((pState->x < GlobalRectXY[konb_id + 7][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if ((pState->x > GlobalRectXY[konb_id + 7][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_1 + send_msg + konb_id * 4;
			if (WM_GetActiveWindow() == hWinGlobalWork)
			{
				WM_SendMessage(hWinGlobalWork, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;

	return 0;
}

static uint16_t Gain_pre;
static uint16_t GainIn_pre;
static uint16_t GainOut_pre;
static uint16_t NoCAB_Isolate_pre;
static uint16_t FS_Fun_pre[16];
static uint16_t RecSelectL_pre;
static uint16_t RecSelectR_pre;
static uint16_t BankPreSele_pre;
static uint16_t EXP2ConnectType_pre;
static uint16_t NameNumSel_pre;
static uint16_t language_pre;
static uint16_t SkinType_pre;
static uint16_t sleeptime_pre;

void GlobalDataChangeFunc(uint8_t DataIndex,uint8_t Flag)
{
	uint16_t FS_Fun;
	uint16_t Gain;
	uint16_t EXP2ConnectType;
	uint16_t SkinType;
	uint16_t sleeptime;
	uint16_t language;
	uint16_t NoCAB_Isolate;
	uint16_t NameNumSel;
	uint16_t RecSelect;

	switch (GlobalMainSelIndex)
	{
	case IO_INDEX:
	{
		if (DataIndex == KONB1_INDEX)
		{
			GetInputGain(&Gain);
			if (Flag == 1)
			{
				if (Gain > 0)
				{
					Gain--;
				}
			}
			else if (Flag == 2)
			{
				if (Gain < 40)
				{
					Gain++;
				}
			}
			SetInputGain(Gain);
		}
		else if (DataIndex == KONB2_INDEX)
		{
			GetNoCAB_Isolate(&NoCAB_Isolate);
			if (((NoCAB_Isolate >> 8) & 0x00ff) == 0)
			{
				NoCAB_Isolate |= (1 << 8);
			}
			else
			{
				NoCAB_Isolate &= ~(1 << 8);
			}
			SetNoCAB_Isolate(NoCAB_Isolate);
		}
		else if (DataIndex == KONB3_INDEX)
		{
			GetNoCAB_Isolate(&NoCAB_Isolate);
			if ((NoCAB_Isolate & 0x00ff) == 0)
			{
				NoCAB_Isolate |= (1 << 0);
			}
			else
			{
				NoCAB_Isolate &= ~(1 << 0);
			}
			SetNoCAB_Isolate(NoCAB_Isolate);
		}
		break;
	}
	case USB_INDEX:
		if (DataIndex == KONB1_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				GetUSBAudioRecSelect(0, &RecSelect);
				SetUSBAudioRecSelect(0, !RecSelect);
			}
			else
			{
				GetUSBOut_Gain(&Gain);
				if (Flag == 1)
				{
					if (Gain > 0)
					{
						Gain--;
					}
				}
				else if (Flag == 2)
				{
					if (Gain < 26)
					{
						Gain++;
					}
				}
				SetUSBOut_Gain(Gain);
			}
		}
		else if (DataIndex == KONB2_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				GetUSBAudioRecSelect(1, &RecSelect);
				SetUSBAudioRecSelect(1, !RecSelect);
			}
		}
		else if (DataIndex == KONB3_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				GetUSB_INGain(&Gain);
				if (Flag == 1)
				{
					if (Gain > 0)
					{
						Gain--;
					}
				}
				else if (Flag == 2)
				{
					if (Gain < 40)
					{
						Gain++;
					}
				}
				SetUSB_INGain(Gain);
			}
		}
		break;
	case EXP2FS_INDEX:
		GetEXP2ConnectType(&EXP2ConnectType);
		if (DataIndex == KONB1_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				if (Flag == 1)
				{
					if (EXP2ConnectType > 0)
					{
						EXP2ConnectType--;
					}
				}
				else if (Flag == 2)
				{
					if (EXP2ConnectType < 2)
					{
						EXP2ConnectType++;
					}
				}
				SetEXP2ConnectType(EXP2ConnectType);
			}
			else if (GlobalSecondPage == 1)
			{
				if (EXP2ConnectType != 0)
				{
				}
			}
		}
		else if (DataIndex == KONB2_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				if (EXP2ConnectType != 0)
				{
					GetFS_Fun(FSNUM_LFSTAP, &FS_Fun);
					if (Flag == 1)
					{
						if (FS_Fun > 0)
						{
							FS_Fun--;
						}
					}
					else if (Flag == 2)
					{
						if (FS_Fun < (FS_MAX_FUN - 1))
						{
							FS_Fun++;
						}
					}
					SetFS_Fun(FSNUM_LFSTAP, FS_Fun);
				}
			}
		}
		else if (DataIndex == KONB3_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				if (EXP2ConnectType == 2)
				{
					GetFS_Fun(FSNUM_RFSTAP, &FS_Fun);
					if (Flag == 1)
					{
						if (FS_Fun > 0)
						{
							FS_Fun--;
						}
					}
					else if (Flag == 2)
					{
						if (FS_Fun < (FS_MAX_FUN - 1))
						{
							FS_Fun++;
						}
					}
					SetFS_Fun(FSNUM_RFSTAP, FS_Fun);
				}
			}
		}
		break;
	case DISPLAY_INDEX:
		if (DataIndex == KONB1_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				GetNameNumSel(&NameNumSel);
				if (NameNumSel == 0)
				{
					NameNumSel = 1;
				}
				else
				{
					NameNumSel = 0;
				}
				SetNameNumSel(NameNumSel);
			}
			else
			{
				sleeptime = GetSleepTime();
				if (Flag == 1)
				{
					if (sleeptime > 0)
					{
						sleeptime--;
					}
				}
				else if (Flag == 2)
				{
					if (sleeptime < 8)
					{
						sleeptime++;
					}
				}
				SetSleepTime(sleeptime);
			}
		}
		else if (DataIndex == KONB2_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				uint8_t languageNum = GetCurrentLanguageNum();
				Getlanguagetype(&language);

				if (Flag == 1)
				{
					if (language > 0)
					{
						language--;
					}
				}
				else if (Flag == 2)
				{
					if (language < (LANGUAGE_NUM - 1))
					{
						language++;
					}
				}

				if (language >= languageNum)
				{
					language = languageNum-1;
				}
				Setlanguagetype(language);
			}
		}
		else if (DataIndex == KONB3_INDEX)
		{
			if (GlobalSecondPage == 0)
			{
				GetSkin(&SkinType);
				if (Flag == 1)
				{
					if (SkinType > 0)
					{
						SkinType--;
					}
				}
				else if (Flag == 2)
				{
					if (SkinType < (SKINCOLOR_NUM - 1))
					{
						SkinType++;
					}
				}
				SetSkin(SkinType);
			}
		}
		break;
	default:
		break;
	}
}

void GlobalLanguageLockAreaRefreshFunc(void)
{
	uint16_t language;
	Getlanguagetype(&language);
	uint8_t languageNum = GetCurrentLanguageNum();

	if (language >= languageNum)
	{
		language = languageNum-1;
	}
	Setlanguagetype(language);
}

static void _cbDialog(WM_MESSAGE * pMsg)
{
	WM_HWIN hItem;
	int NCode;
	int Id;
	uint8_t i;
	uint8_t *Versions;
	uint16_t EXP2ConnectType;
	uint16_t NoCAB_Isolate;
	uint16_t NameNumSel;
	uint16_t FS_Fun;
	uint16_t RecSelect;
	uint16_t Gain;
	uint16_t skintypenum;
	uint16_t sleeptime;
	uint8_t FocusIndex;
	uint16_t language;

	switch (pMsg->MsgId)
	{
	case WM_INIT_DIALOG:
	{
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_11);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, "");
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_12);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, "");

		for (i = 0; i < 6; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1 + i);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, GlobalBitmap[i]);
			BUTTON_SetBitmap(hItem, BUTTON_BI_PRESSED, GlobalBitmap[i]);
			BUTTON_SetText(hItem, LoadString(GlobalText[i]));
			BUTTON_SetSkin(hItem, _DrawSkinFlex_BTN);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_13);
		BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmcopyright_sign);
		BUTTON_SetBitmap(hItem, BUTTON_BI_PRESSED, &bmcopyright_sign);
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_MAIN_GLOBAL));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		for (i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1 + i);
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		}
		for (i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0 + i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		}

#ifdef AMPERO_FLEX_CHAIN
        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_USAGE);
        TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_VCENTER);
        TEXT_SetFont(hItem, GUI_FONT_16_ASCII);
        WM_HideWindow(hItem);
#ifdef AMPERO_AUDIO_PROFILE
        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_TRIP);
        TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_VCENTER);
        TEXT_SetFont(hItem, GUI_FONT_16_ASCII);
        WM_HideWindow(hItem);
        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_LEARN);
        TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_VCENTER);
        TEXT_SetFont(hItem, GUI_FONT_16_ASCII);
        WM_HideWindow(hItem);
#endif
#endif
        char str[120];
        Versions = GetVersions1();

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_7);
		TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		strcpy(str, LoadString(STATIC_STR_GLOBAL_ABOUT_FIRMWARE));
		strcat(str, (char *)Versions);
		TEXT_SetText(hItem, str);
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_8);
		TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		strcpy(str, LoadString(STATIC_STR_GLOBAL_ABOUT_1));
		strcat(str, (char *)LoadString(STATIC_STR_GLOBAL_ABOUT_2));
		strcat(str, (char *)LoadString(STATIC_STR_GLOBAL_ABOUT_3));
		TEXT_SetText(hItem, str);
		WM_HideWindow(hItem);
	}
	break;
	case WM_PAINT:
		GlobalFocusFunc(GlobalMainSelIndex);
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
				GLOBAL_BackState = NORMAL_WORKING_STATE;
				break;
			}
			break;
		case ID_BUTTON_1:
		case ID_BUTTON_2:
		case ID_BUTTON_3:
		case ID_BUTTON_4:
		case ID_BUTTON_5:
		case ID_BUTTON_6:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GlobalSecondPage = 0;
				GlobalMainSelIndex = Id - ID_BUTTON_1;
				if (GlobalMainSelIndex == FACTORY_RST_INDEX)
				{
					GLOBAL_BackState = FACTORY_RESET_STATE;
				}
				break;
			}
			break;
		case ID_BUTTON_11:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if (GlobalSecondPage > 0)
				{
					GlobalSecondPage--;
				}
				break;
			}
			break;
		case ID_BUTTON_12:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
			{
				switch (GlobalMainSelIndex)
				{
				case USB_INDEX:
					if (GlobalSecondPage == 0)
					{
						GlobalSecondPage++;
					}
					break;
				case DISPLAY_INDEX:
					if (GlobalSecondPage == 0)
					{
						GlobalSecondPage++;
					}
					break;
				default:
					break;
				}
			}
			break;
			}
			break;
		}
		break;

	case MY_MESSAGE_1:
	case MY_MESSAGE_5:
	case MY_MESSAGE_9:
		if ((GlobalMainSelIndex == ABOUT_INDEX) || (GlobalMainSelIndex == FACTORY_RST_INDEX))
		{
			break;
		}
		if (pMsg->MsgId == MY_MESSAGE_1)
		{
			FocusIndex = KONB1_INDEX;
			Global_touchClickMsg.leftPointX = 109;
		}
		else if (pMsg->MsgId == MY_MESSAGE_5)
		{
			FocusIndex = KONB2_INDEX;
			Global_touchClickMsg.leftPointX = 310;
		}
		else if (pMsg->MsgId == MY_MESSAGE_9)
		{
			FocusIndex = KONB3_INDEX;
			Global_touchClickMsg.leftPointX = 512;
		}

		Global_touchClickMsg.curPlaceX = GlobalState.x;
		Global_touchClickMsg.touchLength = 180;
		uint8_t touchClickChangeSta;
		if ((Global_touchClickMsg.curPlaceX - Global_touchClickMsg.leftPointX) > (Global_touchClickMsg.touchLength / 2)){
			touchClickChangeSta = 2;
		} else {
			touchClickChangeSta = 1;
		}
		GlobalDataChangeFunc(FocusIndex, touchClickChangeSta);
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
		if ((GlobalMainSelIndex == ABOUT_INDEX) || (GlobalMainSelIndex == FACTORY_RST_INDEX))
		{
			break;
		}
		if ((pMsg->MsgId == MY_MESSAGE_3) || (pMsg->MsgId == MY_MESSAGE_4))
		{
			FocusIndex = KONB1_INDEX;
		}
		if ((pMsg->MsgId == MY_MESSAGE_7) || (pMsg->MsgId == MY_MESSAGE_8))
		{
			FocusIndex = KONB2_INDEX;
		}
		if ((pMsg->MsgId == MY_MESSAGE_11) || (pMsg->MsgId == MY_MESSAGE_12))
		{
			FocusIndex = KONB3_INDEX;
		}
		switch (GlobalMainSelIndex)
		{
		case IO_INDEX:
		{
			if (FocusIndex == KONB1_INDEX)
			{
				Gain = 40 * pMsg->Data.v / 100;
				SetInputGain(Gain);
			}
			else if (FocusIndex == KONB2_INDEX)
			{
				GetNoCAB_Isolate(&NoCAB_Isolate);
				if (pMsg->Data.v > 50)
				{
					NoCAB_Isolate |= (1 << 8);
				}
				else
				{
					NoCAB_Isolate &= ~(1 << 8);
				}
				SetNoCAB_Isolate(NoCAB_Isolate);
			}
			else if (FocusIndex == KONB3_INDEX)
			{
				GetNoCAB_Isolate(&NoCAB_Isolate);
				if (pMsg->Data.v > 50)
				{
					NoCAB_Isolate |= (1 << 0);
				}
				else
				{
					NoCAB_Isolate &= ~(1 << 0);
				}
				SetNoCAB_Isolate(NoCAB_Isolate);
			}
			break;
		}
		case USB_INDEX:
			if (FocusIndex == KONB1_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (pMsg->Data.v > 50)
					{
						RecSelect = 1;
					}
					else
					{
						RecSelect = 0;
					}
					SetUSBAudioRecSelect(0, RecSelect);
				}
				else
				{
					Gain = 26 * pMsg->Data.v / 100;
					SetUSBOut_Gain(Gain);
				}
			}
			else if (FocusIndex == KONB2_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (pMsg->Data.v > 50)
					{
						RecSelect = 1;
					}
					else
					{
						RecSelect = 0;
					}
					SetUSBAudioRecSelect(1, RecSelect);
				}
			}
			else if (FocusIndex == KONB3_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					Gain = 40 * pMsg->Data.v / 100;
					SetUSB_INGain(Gain);
				}
			}
			break;
		case EXP2FS_INDEX:
			GetEXP2ConnectType(&EXP2ConnectType);
			FS_Fun = (FS_L_R_MAX - 1) * pMsg->Data.v / 100;
			if (FocusIndex == KONB1_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (pMsg->Data.v < 25)
					{
						EXP2ConnectType = 0;
					}
					else if (pMsg->Data.v < 75)
					{
						EXP2ConnectType = 1;
					}
					else
					{
						EXP2ConnectType = 2;
					}
					SetEXP2ConnectType(EXP2ConnectType);
				}
				else if (GlobalSecondPage == 1)
				{
				}
			}
			else if (FocusIndex == KONB2_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (EXP2ConnectType != 0)
					{
						SetFS_Fun(FSNUM_LFSTAP, FS_Fun);
					}
				}
			}
			else if (FocusIndex == KONB3_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (EXP2ConnectType == 2)
					{
						SetFS_Fun(FSNUM_RFSTAP, FS_Fun);
					}
				}
			}
			break;
		case DISPLAY_INDEX:
			if (FocusIndex == KONB1_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					if (pMsg->Data.v > 50)
					{
						NameNumSel = 1;
					}
					else
					{
						NameNumSel = 0;
					}
					SetNameNumSel(NameNumSel);
				}
				else
				{
					sleeptime = pMsg->Data.v * (8) / 100;
					SetSleepTime(sleeptime);
				}
			}
			else if (FocusIndex == KONB2_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					uint8_t languageNum = GetCurrentLanguageNum();
					language = pMsg->Data.v*(languageNum-1)/100;
					Setlanguagetype(language);
				}
			}
			else if (FocusIndex == KONB3_INDEX)
			{
				if (GlobalSecondPage == 0)
				{
					skintypenum = pMsg->Data.v * (SKINCOLOR_NUM - 1) / 100;
					SetSkin(skintypenum);
				}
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

static WM_HWIN CreateGlobalWorkWindow(void)
{
	GUI_UC_SetEncodeUTF8();
	hWinGlobalWork = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	return hWinGlobalWork;
}

#ifdef AMPERO_FLEX_CHAIN
static void UsagePercent(char text[5], uint8_t percent)
{
    if (percent > 100u) strcpy(text, "--");
    else snprintf(text, 5, "%u%%", (unsigned)percent);
}

#ifdef AMPERO_AUDIO_PROFILE
static unsigned UsageKCycles(uint32_t cycles)
{
    return (unsigned)(cycles / 1000u + (cycles % 1000u >= 500u));
}

static void GlobalUsageRefresh(void)
{
    static uint32_t last_poll;
    static FlexUsage last_usage;
    static uint8_t last_trip_available;
    static FlexTripTiming last_trip;
    static FlexLearnWindow last_window;
    static uint8_t last_window_available, last_peak_available;
    static FlexLearnPeak last_peak;
    static uint8_t last_capture_available;
    static FlexLearnCapture last_capture;
    const uint8_t entered = GlobalMainSelIndex_pre != ABOUT_INDEX;
    if (GlobalMainSelIndex != ABOUT_INDEX) {
        if (!entered) {
            WM_HideWindow(WM_GetDialogItem(hWinGlobalWork, ID_TEXT_USAGE));
            WM_HideWindow(WM_GetDialogItem(hWinGlobalWork, ID_TEXT_TRIP));
            WM_HideWindow(WM_GetDialogItem(hWinGlobalWork, ID_TEXT_LEARN));
        }
        return;
    }
    uint32_t now = GetSysTime();
    if (!entered && now - last_poll < 1000u) return;
    last_poll = now;

    const uint8_t na = FLEX_USAGE_UNAVAILABLE;
    FlexUsage usage = {.audio=na, .code=na, .state=na, .history=na};
    const uint8_t available = ADSP_FlexUsage(&usage);
    FlexTripTiming timing = {0};
    uint8_t have_trip = 0;
    if (available && usage.trip_timing && usage.trip) {
        if (last_trip_available && usage.trip == last_usage.trip &&
            usage.trip_generation == last_usage.trip_generation) {
            timing = last_trip;
            have_trip = 1;
        } else
            have_trip = ADSP_FlexTripTiming(usage.trip, usage.trip_generation, &timing);
    }
    FlexLearnWindow window = {0};
    const uint8_t have_window = available && usage.learn_window && ADSP_FlexLearnWindow(&window);
    FlexLearnPeak peak = {0};
    uint8_t have_peak = 0;
    if (!usage.trip && have_window && window.peak_run && window.peak) {
        if (last_peak_available && window.peak_run==last_window.peak_run &&
            window.peak==last_window.peak && window.learned_at==last_window.learned_at &&
            window.slot==last_window.slot) {
            peak=last_peak;
            have_peak=1;
        } else
            have_peak=ADSP_FlexLearnPeak(&window,&peak);
    }
    FlexLearnCapture capture = {0};
    uint8_t have_capture=0;
    if (!usage.trip && have_window && window.capture_available && window.peak_run &&
        window.learned_at>=2 && window.learned_at<=window.blocks) {
        if (last_capture_available && window.peak_run==last_window.peak_run &&
            window.learned_at==last_window.learned_at && window.slot==last_window.slot) {
            capture=last_capture;
            have_capture=1;
        } else
            have_capture=ADSP_FlexLearnCapture(&window,&capture);
    }
    if (!entered && usage.audio==last_usage.audio && usage.code==last_usage.code &&
        usage.state==last_usage.state && usage.history==last_usage.history &&
        usage.diagnostics==last_usage.diagnostics && usage.load==last_usage.load &&
        usage.nam==last_usage.nam && usage.other==last_usage.other && usage.trip==last_usage.trip &&
        usage.trip_timing==last_usage.trip_timing && usage.trip_generation==last_usage.trip_generation &&
        have_trip==last_trip_available && have_window==last_window_available &&
        have_peak==last_peak_available && (!have_peak || peak.block==last_peak.block) &&
        have_capture==last_capture_available &&
        (!have_window || (window.state==last_window.state && window.slot==last_window.slot &&
                           window.peak_run==last_window.peak_run &&
                           window.peak==last_window.peak && window.period==last_window.period &&
                           window.blocks==last_window.blocks && window.busy==last_window.busy &&
                           window.trip_at==last_window.trip_at && window.learned_at==last_window.learned_at)))
        return;
    last_usage = usage;
    last_trip_available = have_trip;
    last_trip = timing;
    last_window_available = have_window;
    last_peak_available = have_peak;
    last_peak = peak;
    last_capture_available=have_capture;
    last_capture=capture;
    last_window = window;
    char cpu[5], code[5], state[5], history[5], line[90];
    UsagePercent(cpu, usage.audio);
    UsagePercent(code, usage.code);
    UsagePercent(state, usage.state);
    UsagePercent(history, usage.history);
    if (usage.diagnostics) {
        static const char *const trip_names[] = {"-", "Other", "Load", "NAM", "Denoise", "Msg", "Pre", "Post", "Capture"};
        snprintf(line, sizeof line, "DSP %s  Miss: %u/%u/%u  Trip: %s",
                 cpu, (unsigned)usage.load, (unsigned)usage.nam, (unsigned)usage.other,
                 trip_names[usage.trip <= FLEX_TRIP_CAPTURE ? usage.trip : FLEX_TRIP_NONE]);
    } else
        snprintf(line, sizeof line, "DSP %s   Chain RAM: Code %s / State %s / Delay %s",
                 cpu, code, state, history);
    WM_HWIN item = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_USAGE);
    TEXT_SetTextColor(item, SetUserColor(COLOR_TEXT_LIGHT));
    TEXT_SetText(item, line);
    if (entered) WM_ShowWindow(item);
    item = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_TRIP);
    if (have_trip || have_peak) {
        if (have_peak) {
            const char *phase = !peak.done || peak.block < peak.done ? "Learn" :
                                peak.block == peak.done ? "Done" : "Tail";
            snprintf(line, sizeof line, "PkB%lu %s  W%u N%u D%u P%u O%u X%u T%u/%u kcy",
                     (unsigned long)peak.block, phase,
                     UsageKCycles(peak.cycles[FLEX_TIME_WAIT]),
                     UsageKCycles(peak.cycles[FLEX_TIME_NAM]),
                     UsageKCycles(peak.cycles[FLEX_TIME_DEN]),
                     UsageKCycles(peak.cycles[FLEX_TIME_POST]),
                     UsageKCycles(peak.cycles[FLEX_TIME_OUT]),
                     UsageKCycles(peak.cycles[FLEX_TIME_OTHER]),
                     UsageKCycles(peak.cycles[FLEX_TIME_TOTAL]), UsageKCycles(window.period));
        } else
            snprintf(line, sizeof line, "kcy  W%u N%u D%u P%u O%u X%u  T%u/%u",
                 UsageKCycles(timing.cycles[FLEX_TIME_WAIT]),
                 UsageKCycles(timing.cycles[FLEX_TIME_NAM]),
                 UsageKCycles(timing.cycles[FLEX_TIME_DEN]),
                 UsageKCycles(timing.cycles[FLEX_TIME_POST]),
                 UsageKCycles(timing.cycles[FLEX_TIME_OUT]),
                 UsageKCycles(timing.cycles[FLEX_TIME_OTHER]),
                 UsageKCycles(timing.cycles[FLEX_TIME_TOTAL]),
                 UsageKCycles(timing.period));
        TEXT_SetTextColor(item, SetUserColor(COLOR_TEXT_LIGHT));
        const GUI_FONT *saved_font = GUI_GetFont();
        GUI_SetFont(GUI_FONT_16_ASCII);
        TEXT_SetFont(item, GUI_GetStringDistX(line) <= 584 ? GUI_FONT_16_ASCII : GUI_FONT_13_ASCII);
        GUI_SetFont(saved_font);
        TEXT_SetText(item, line);
        WM_ShowWindow(item);
    } else {
        WM_HideWindow(item);
    }
    item = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_LEARN);
    if (have_window && window.state != FLEX_LEARN_IDLE) {
        static const char *const states[] = {"-", "Run", "Tail", "OK", "Trip", "Stop"};
        char done[13], trip[13];
        if (window.learned_at) snprintf(done, sizeof done, "%lu", (unsigned long)window.learned_at);
        else strcpy(done, "-");
        if (window.trip_at) snprintf(trip, sizeof trip, "%lu", (unsigned long)window.trip_at);
        else strcpy(trip, "-");
        if (have_capture)
            snprintf(line, sizeof line, "L%u %s  Busy%lu Done%s  C%u/%u X%u/%u T%u/%u kcy",
                     window.slot+1u, states[window.state], (unsigned long)window.busy, done,
                     UsageKCycles(capture.capture), UsageKCycles(capture.previous_capture),
                     UsageKCycles(capture.other), UsageKCycles(capture.previous_other),
                     UsageKCycles(capture.total), UsageKCycles(capture.previous_total));
        else
            snprintf(line, sizeof line, "L%u %s  Pk %u/%u kcy  B%lu  Busy%lu  Done%s  Trip%s",
                     window.slot + 1u, states[window.state], UsageKCycles(window.peak),
                     UsageKCycles(window.period), (unsigned long)window.blocks,
                     (unsigned long)window.busy, done, trip);
        TEXT_SetTextColor(item, SetUserColor(COLOR_TEXT_LIGHT));
        const GUI_FONT *saved_font = GUI_GetFont();
        GUI_SetFont(GUI_FONT_16_ASCII);
        TEXT_SetFont(item, GUI_GetStringDistX(line) <= 584 ? GUI_FONT_16_ASCII : GUI_FONT_13_ASCII);
        GUI_SetFont(saved_font);
        TEXT_SetText(item, line);
        WM_ShowWindow(item);
    } else {
        WM_HideWindow(item);
    }
}
#else
static void GlobalUsageRefresh(void)
{
    static uint32_t last_poll;
    static FlexUsage last_usage;
    const uint8_t entered = GlobalMainSelIndex_pre != ABOUT_INDEX;
    if (GlobalMainSelIndex != ABOUT_INDEX) {
        if (!entered)
            WM_HideWindow(WM_GetDialogItem(hWinGlobalWork, ID_TEXT_USAGE));
        return;
    }
    uint32_t now = GetSysTime();
    if (!entered && now - last_poll < 1000u) return;
    last_poll = now;

    const uint8_t na = FLEX_USAGE_UNAVAILABLE;
    FlexUsage usage = {.audio=na, .code=na, .state=na, .history=na};
    (void)ADSP_FlexUsage(&usage);
    if (!entered && usage.audio==last_usage.audio && usage.code==last_usage.code &&
        usage.state==last_usage.state && usage.history==last_usage.history)
        return;
    last_usage = usage;
    char cpu[5], code[5], state[5], history[5], line[64];
    UsagePercent(cpu, usage.audio);
    UsagePercent(code, usage.code);
    UsagePercent(state, usage.state);
    UsagePercent(history, usage.history);
    snprintf(line, sizeof line, "DSP %s   Chain RAM: Code %s / State %s / Delay %s",
             cpu, code, state, history);
    WM_HWIN item = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_USAGE);
    TEXT_SetTextColor(item, SetUserColor(COLOR_TEXT_LIGHT));
    TEXT_SetText(item, line);
    if (entered) WM_ShowWindow(item);
}
#endif
#endif

void GlobalWork1ms(void)
{
	WM_HWIN hItem;
	uint8_t i;
	uint16_t Gain;
	uint16_t NoCAB_Isolate;
	uint16_t FS_Fun;
	uint16_t RecSelect;
	uint16_t EXP2ConnectType;
	uint16_t NameNumSel;
	uint16_t language;
	uint16_t SkinType;
	char str[120];
	uint8_t *Versions;
	uint16_t sleeptime;

	WM_SelectWindow(hWinGlobalWork);
	GlobalTouchUserFunc(&GlobalState);

	if (GlobalMainSelIndex != GlobalMainSelIndex_pre)
	{
		GlobalRedrawFlag = 1;
		WM_InvalidateWindow(hWinGlobalWork);
	}
	if (GlobalMainSelIndex == IO_INDEX)
	{
		GetInputGain(&Gain);
		if ((Gain_pre != Gain))
		{
			Gain_pre = Gain;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		GetNoCAB_Isolate(&NoCAB_Isolate);
		if ((NoCAB_Isolate_pre != NoCAB_Isolate))
		{
			NoCAB_Isolate_pre = NoCAB_Isolate;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
	}
	if (GlobalMainSelIndex == USB_INDEX)
	{
		GetUSBAudioRecSelect(0, &RecSelect);
		if (RecSelectL_pre != RecSelect)
		{
			RecSelectL_pre = RecSelect;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		GetUSBAudioRecSelect(1, &RecSelect);
		if (RecSelectR_pre != RecSelect)
		{
			RecSelectR_pre = RecSelect;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		GetUSB_INGain(&Gain);
		if ((GainIn_pre != Gain))
		{
			GainIn_pre = Gain;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		GetUSBOut_Gain(&Gain);
		if ((GainOut_pre != Gain))
		{
			GainOut_pre = Gain;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 1;
		}
	}
	if (GlobalMainSelIndex == EXP2FS_INDEX)
	{
		GetEXP2ConnectType(&EXP2ConnectType);
		if ((EXP2ConnectType_pre != EXP2ConnectType))
		{
			EXP2ConnectType_pre = EXP2ConnectType;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}

		GetFS_Fun(11, &FS_Fun);
		if (FS_Fun_pre[11] != FS_Fun)
		{
			FS_Fun_pre[11] = FS_Fun;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		GetFS_Fun(13, &FS_Fun);
		if (FS_Fun_pre[13] != FS_Fun)
		{
			FS_Fun_pre[13] = FS_Fun;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
	}
	if (GlobalMainSelIndex == DISPLAY_INDEX)
	{
		GetNameNumSel(&NameNumSel);
		if ((NameNumSel_pre != NameNumSel))
		{
			NameNumSel_pre = NameNumSel;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		Getlanguagetype(&language);
		if ((language_pre != language))
		{
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 0;
		}
		sleeptime = GetSleepTime();
		if (sleeptime_pre != sleeptime)
		{
			sleeptime_pre = sleeptime;
			GlobalRedrawFlag = 1;
			GlobalSecondPage = 1;
		}
	}
	if (GlobalSecondPage != GlobalSecondPage_pre)
	{
		GlobalRedrawFlag = 1;
	}
	Getlanguagetype(&language);
	if (language != language_pre)
	{
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_0);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_0);
		TEXT_SetText(hItem, LoadString(STATIC_STR_MAIN_GLOBAL));

		Versions = GetVersions1();

		hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_7);
		strcpy(str, LoadString(STATIC_STR_GLOBAL_ABOUT_FIRMWARE));
		strcat(str, (char *)Versions);
		TEXT_SetText(hItem, str);

		hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_8);
		strcpy(str, LoadString(STATIC_STR_GLOBAL_ABOUT_1));
		strcat(str, (char *)LoadString(STATIC_STR_GLOBAL_ABOUT_2));
		strcat(str, (char *)LoadString(STATIC_STR_GLOBAL_ABOUT_3));
		TEXT_SetText(hItem, str);

		language_pre = language;
		GlobalRedrawFlag = 1;
	}
	GetSkin(&SkinType);
	if (SkinType != SkinType_pre)
	{
		ChangeSkin(SkinType);
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_0);
		WM_SetFocus(hItem);
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
		WM_SetFocus(hItem);
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
		WM_SetFocus(hItem);
		hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_1);
		WM_SetFocus(hItem);
		SkinType_pre = SkinType;
		GlobalRedrawFlag = 1;
	}
	if (GlobalRedrawFlag == 1)
	{
		for (i = 0; i < 6; i++)
		{
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_1 + i);
			BUTTON_SetText(hItem, LoadString(GlobalText[i]));
		}
		switch (GlobalMainSelIndex)
		{
		case IO_INDEX:
		{
			GetInputGain(&Gain);
			GetNoCAB_Isolate(&NoCAB_Isolate);

			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
			BUTTON_SetText(hItem, "");
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
			BUTTON_SetText(hItem, "");

			hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
			TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_IO_INPUT));
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
			PROGBAR_SetMinMax(hItem, 0, 40);
			PROGBAR_SetValue(hItem, Gain);
			PROGBAR_SetText(hItem, (char *)dB[Gain]);
			PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

			hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
			TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_NOCABL));
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
			PROGBAR_SetMinMax(hItem, 0, 1);
			PROGBAR_SetValue(hItem, ((NoCAB_Isolate >> 8) & 0x00ff));
			if (((NoCAB_Isolate >> 8) & 0x00ff) == 0)
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
			}
			else
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_ON));
			}

			PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

			hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);
			TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_NOCABR));
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);
			PROGBAR_SetMinMax(hItem, 0, 1);
			PROGBAR_SetValue(hItem, (NoCAB_Isolate & 0x00ff));
			if ((NoCAB_Isolate & 0x00ff) == 0)
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
			}
			else
			{
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_ON));
			}
			PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		}
		break;
		case USB_INDEX:
		{
			if (GlobalSecondPage == 0)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
				BUTTON_SetText(hItem, ">");

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_LEFT));
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
				GetUSBAudioRecSelect(0, &RecSelect);
				PROGBAR_SetMinMax(hItem, 0, 1);
				PROGBAR_SetValue(hItem, RecSelect);
				if (RecSelect == 0)
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_DRY));
				else
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_EFFECTE));
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_RIGHT));
				GetUSBAudioRecSelect(1, &RecSelect);

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
				PROGBAR_SetMinMax(hItem, 0, 1);
				PROGBAR_SetValue(hItem, RecSelect);
				if (RecSelect == 0)
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_DRY));
				else
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_EFFECTE));
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_USB_LEVEL));
				GetUSB_INGain(&Gain);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);
				PROGBAR_SetMinMax(hItem, 0, 40);
				PROGBAR_SetValue(hItem, Gain);
				PROGBAR_SetText(hItem, dB[Gain]);
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			}
			else
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
				BUTTON_SetText(hItem, "<");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_MONITOR_LEVEL));
				GetUSBOut_Gain(&Gain);

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
				PROGBAR_SetMinMax(hItem, 0, 26);
				PROGBAR_SetValue(hItem, Gain);
				PROGBAR_SetText(hItem, dB[Gain]);
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
				TEXT_SetText(hItem, " ");

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
				PROGBAR_SetValue(hItem, 0);
				PROGBAR_SetText(hItem, "");

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);
				TEXT_SetText(hItem, " ");

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);
				PROGBAR_SetValue(hItem, 0);
				PROGBAR_SetText(hItem, "");
			}
		}
		break;
		case EXP2FS_INDEX:
		{
			GetEXP2ConnectType(&EXP2ConnectType);
			if (GlobalSecondPage == 0)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_EXP2_MODE));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
				PROGBAR_SetMinMax(hItem, 0, 2);
				PROGBAR_SetValue(hItem, EXP2ConnectType);
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_EXP + EXP2ConnectType));
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_FS_3TAP));
				GetFS_Fun(FSNUM_LFSTAP, &FS_Fun);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
				if (EXP2ConnectType == 0)
				{
					PROGBAR_SetValue(hItem, 0);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_NONE));
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
				}
				else
				{
					PROGBAR_SetMinMax(hItem, 0, FS_L_R_MAX - 1);
					PROGBAR_SetValue(hItem, FS_Fun);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_EXP2FS_CTRL1 + FS_Fun));
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
				}

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);

				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_FS_4TAP));

				GetFS_Fun(FSNUM_RFSTAP, &FS_Fun);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);
				if (EXP2ConnectType != 2)
				{
					PROGBAR_SetValue(hItem, 0);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_NONE));
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
				}
				else
				{
					PROGBAR_SetMinMax(hItem, 0, FS_L_R_MAX - 1);
					PROGBAR_SetValue(hItem, FS_Fun);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_EXP2FS_CTRL1 + FS_Fun));
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
				}
			}
		}
		break;
		case DISPLAY_INDEX:
		{
			if (GlobalSecondPage == 0)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
				BUTTON_SetText(hItem, ">");

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_DISPLAYMODE));
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
				GetNameNumSel(&NameNumSel);
				PROGBAR_SetMinMax(hItem, 0, 1);
				PROGBAR_SetValue(hItem, NameNumSel);
				if (NameNumSel == 0)
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_MODE1));
				else
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_MODE2));
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
				TEXT_SetText(hItem, LoadString(STATIC_STR_LANGUAGE));
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
				Getlanguagetype(&language);
				uint8_t languageNum = GetCurrentLanguageNum();

				PROGBAR_SetMinMax(hItem, 0, LANGUAGE_NUM - 1);
				PROGBAR_SetValue(hItem, language);
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_LANGUAGETYPE));

				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);
				TEXT_SetText(hItem, LoadString(STATIC_STR_COLOR));
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);

				GetSkin(&SkinType);
				PROGBAR_SetText(hItem, LoadString(STATIC_STR_COLOR_GOLD + SkinType));
				PROGBAR_SetMinMax(hItem, 0, SKINCOLOR_NUM - 1);
				PROGBAR_SetValue(hItem, SkinType);
				PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			}
			else
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
				BUTTON_SetText(hItem, "<");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_DISPLAYTIME));
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0);
				PROGBAR_SetMinMax(hItem, 0, 8);
				sleeptime = GetSleepTime();
				PROGBAR_SetValue(hItem, sleeptime);
				strcpy(str, TimeStr[sleeptime]);
				if (sleeptime == 0)
				{
					strcat(str, LoadString(STATIC_STR_GLOBAL_ALWAYSON));
				}
				else
				{
					strcat(str, LoadString(STATIC_STR_GLOBAL_MIN));
				}

				PROGBAR_SetText(hItem, str);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_2);
				TEXT_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_1);
				PROGBAR_SetValue(hItem, 0);
				PROGBAR_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_3);
				TEXT_SetText(hItem, " ");
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_2);
				PROGBAR_SetValue(hItem, 0);
				PROGBAR_SetText(hItem, "");
			}
		}
		break;
		case ABOUT_INDEX:
		case FACTORY_RST_INDEX:
		{
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_11);
			BUTTON_SetText(hItem, "");
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_12);
			BUTTON_SetText(hItem, "");
		}
		break;
		default:
			break;
		}
	}

	if ((GlobalMainSelIndex != GlobalMainSelIndex_pre))
	{
		if ((GlobalMainSelIndex == ABOUT_INDEX) || (GlobalMainSelIndex == FACTORY_RST_INDEX))
		{
			for (i = 0; i < 3; i++)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1 + i);
				WM_HideWindow(hItem);
			}
			for (i = 0; i < 3; i++)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0 + i);
				WM_HideWindow(hItem);
			}
			if (GlobalMainSelIndex == ABOUT_INDEX)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_7);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_8);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_13);
				WM_ShowWindow(hItem);
			}
			else
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_7);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_8);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_13);
				WM_HideWindow(hItem);
			}
		}
		else
		{
			for (i = 0; i < 3; i++)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_1 + i);
				WM_ShowWindow(hItem);
			}
			for (i = 0; i < 3; i++)
			{
				hItem = WM_GetDialogItem(hWinGlobalWork, ID_PROGBAR_0 + i);
				WM_ShowWindow(hItem);
			}
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_BUTTON_13);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_7);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWinGlobalWork, ID_TEXT_8);
			WM_HideWindow(hItem);
		}
	}

#ifdef AMPERO_FLEX_CHAIN
    GlobalUsageRefresh();
#endif
    GlobalRedrawFlag = 0;
    GlobalMainSelIndex_pre = GlobalMainSelIndex;
	GlobalSecondPage_pre = GlobalSecondPage;

	Wah_ONOFF();
	GUI_Exec();

	if (GLOBAL_BackState != GLOBAL_WORK_STATE)
	{
		StateSele(GLOBAL_BackState);
		GLOBAL_BackState = GLOBAL_WORK_STATE;
	}
}

void GlobalWorkInit(void)
{
	uint8_t i;

	GlobalMainSelIndex = 0;
	GlobalMainSelIndex_pre = 0;
	GlobalSecondPage = 0;
	GlobalRedrawFlag = 1;

	para_rect.x0 = GlobalRectXY[7][0];
	para_rect.y0 = GlobalRectXY[7][1];
	para_rect.x1 = GlobalRectXY[9][2];
	para_rect.y1 = GlobalRectXY[9][3];

	for (i = 0; i < 16; i++)
	{
		GetFS_Fun(i, &FS_Fun_pre[i]);
	}

	Getlanguagetype(&language_pre);
	GetInputGain(&Gain_pre);
	GetNoCAB_Isolate(&NoCAB_Isolate_pre);
	GetUSBAudioRecSelect(0, &RecSelectL_pre);
	GetUSBAudioRecSelect(1, &RecSelectR_pre);
	GetUSB_INGain(&GainIn_pre);
	GetUSBOut_Gain(&GainOut_pre);
	GetEXP2ConnectType(&EXP2ConnectType_pre);
	GetBankPreSeleFlag(&BankPreSele_pre);
	GetNameNumSel(&NameNumSel_pre);
	Getlanguagetype(&language_pre);
	GlobalLanguageLockAreaRefreshFunc();

	sleeptime_pre = GetSleepTime();
	CreateGlobalWorkWindow();
	GUI_Exec();
}

void GlobalWorkDeInit(void)
{
	GUI_EndDialog(hWinGlobalWork, 0);
}

uint32_t GlobalWorkProcess(void * Message, uint8_t flag)
{
	t_msg *msg = ((t_msg *)Message);

	if (msg->u64.type == TOUCH_TYPE)
	{
		GlobalState.x = ((int)(msg->u64.time & 0x0000ffff));
		GlobalState.y = 480 - (int)(msg->u64.time >> 16);
		GlobalState.Pressed = msg->u64.val;
		GlobalState.Layer = msg->u64.spec;

		if (is_para_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(GlobalState.x), (uint32_t *)&(GlobalState.y), para_rect.x0, para_rect.y0, para_rect.x1, para_rect.y1);
		}

		GUI_TOUCH_StoreStateEx(&GlobalState);
	}
	else if (msg->u64.type == ADC_TYPE)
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

	EXP_Process(msg);
	FS_Process(msg);

	return 0;
}
