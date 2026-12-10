/*
 * 显示锁屏界面并处理解锁操作。
 * Displays the lock screen and handles unlocking.
 */

#include "lock_screen.h"

WM_HWIN LOCKED;
#define ID_WINDOW_0     (GUI_ID_USER + 0x00)
#define ID_BUTTON_7 (GUI_ID_USER + 0x08)

#define ID_TEXT_7 (GUI_ID_USER + 0x18)
#define ID_TEXT_8 (GUI_ID_USER + 0x19)
#define ID_TEXT_9 (GUI_ID_USER + 0x1A)
#define ID_TEXT_10 (GUI_ID_USER + 0x1b)

uint16_t LockRect[4]={20,70,780,348};
uint32_t Locked_BackState = LOCKED_STATE;
uint32_t Btn7TapTime;
uint32_t Btn7TapFlag;
static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] = {
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x64, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_7, 180, 377, 440, 75, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_7, 364, 24, 200, 40, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_8, 31, 281, 738, 55, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_9, 20, 70, 760, 278, 0, 0, 0  },
{ TEXT_CreateIndirect, "", ID_TEXT_10, 329, 24, 32, 40, 0, 0, 0  },
};

static int _DrawSkinFlex_BTN3(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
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
		GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
		GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);		
	}
	GUI_SetColor(SetUserColor(COLOR_BTN2_PRESSED));
	GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
	break;

	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

static void _cbDialog1(WM_MESSAGE * pMsg);

static void _cbDialog1(WM_MESSAGE * pMsg) {
	WM_HWIN hItem;
	int NCode;
	int Id;
	uint16_t NameNumSel;
	uint16_t preset_name_bytes;
    int label_width_px,icon_width_px;
    int title_left_px;

	switch (pMsg->MsgId) {
		case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_7);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_HOLDTOUNLOCKED));
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_BTN3);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_7);
		TEXT_SetText(hItem, LoadString(STATIC_STR_MAIN_LOCKED));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_LEFT | GUI_TA_BASELINE);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT_SPECIAL2));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_10);
		TEXT_SetText(hItem, "1");
		TEXT_SetFont(hItem, &GUI_FontHotone_Ampero_Lock);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT_SPECIAL2));

        GUI_SetFont(&GUI_FontHotone_Ampero_Lock);
        icon_width_px = GUI_GetStringDistX("1")+10;
        GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
        label_width_px = GUI_GetStringDistX(LoadString(STATIC_STR_MAIN_LOCKED))+10;
        title_left_px = (800-icon_width_px-label_width_px)/2;
        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_10);
        WM_SetWindowPos(hItem,title_left_px,24,icon_width_px,40);
        hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_7);
        WM_SetWindowPos(hItem,(title_left_px+icon_width_px),24,label_width_px,40);

		GetNameNumSel(&NameNumSel);	
		if(NameNumSel == 0)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_9);
			TEXT_SetText(hItem, (char*)LoadPresetNumString(GetBankNum()));
			TEXT_SetFont(hItem, &GUI_FontMP100PresetFont255);
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));

			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_8);
			TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}
		else
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_9);
			TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			preset_name_bytes = strlen((char *)GetBankName(GetBankNum()));
			if( preset_name_bytes<= 10)
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H100);
			}
			else if( preset_name_bytes<= 14)
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H80);
			}
			else 
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H60);
			}
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);

			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_8);
			TEXT_SetText(hItem, (char*)LoadPresetNumString(GetBankNum()));
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}

		break;
	case WM_TIMER:

		break;

	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRoundedRect(LockRect[0],LockRect[1],LockRect[2],LockRect[3],3);
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) {
		case ID_BUTTON_7:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				Btn7TapTime = 0;
				Btn7TapFlag = 1;				
				break;
			case WM_NOTIFICATION_RELEASED:
				Btn7TapFlag = 0;	
				break;
			}
			break;
		}
		break;			
		default:
			WM_DefaultProc(pMsg);
			break;
	}
}

GUI_PID_STATE Locked_State;

void Locked1ms(void)
{
	WM_HWIN hItem;
	uint16_t PreBankVal;
	static uint16_t PreBankVal_pre = 0;
	uint16_t NameNumSel;
	static uint16_t BankNum_pre = 0;
	static uint8_t bankname_pre[17];
	uint8_t preset_name_bytes; 
	GetNameNumSel(&NameNumSel);	

	WM_SelectWindow(LOCKED);	

	if(BankNum_pre == PreBankVal_pre)
	{
		if(strcmp((const char *)GetBankName(GetBankNum()),(const char *)bankname_pre) != 0)
		{	
			if(strlen((char *)GetBankName(GetBankNum())) <= 17)
			{
				if(NameNumSel == 0 )
				{
					hItem = WM_GetDialogItem(LOCKED, ID_TEXT_8);
					TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));
				}
				else
				{
					hItem = WM_GetDialogItem(LOCKED, ID_TEXT_9);
					preset_name_bytes = strlen((char *)GetBankName(GetBankNum()));
					if( preset_name_bytes<= 10)
					{
						TEXT_SetFont(hItem, &GUI_FontExo2H100);
					}
					else if( preset_name_bytes<= 14)
					{
						TEXT_SetFont(hItem, &GUI_FontExo2H80);
					}
					else 
					{
						TEXT_SetFont(hItem, &GUI_FontExo2H60);
					}
					TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));					
				}											
			}
			memset(bankname_pre, 0, 17);			
			strcpy((char *)bankname_pre,(char *)GetBankName(GetBankNum()));
		}		
	}
	if (GetBankNum() == BankNum_pre )
	{
		GetPreBankVal(&PreBankVal);

		if(PreBankVal != PreBankVal_pre)
		{
			if(NameNumSel == 0 )
			{
				hItem = WM_GetDialogItem(LOCKED, ID_TEXT_8);
				TEXT_SetText(hItem, (char *)GetBankName(PreBankVal));
				hItem = WM_GetDialogItem(LOCKED, ID_TEXT_9);
				TEXT_SetFont(hItem, &GUI_FontMP100PresetFont255);
				TEXT_SetText(hItem, (char*)LoadPresetNumString(PreBankVal));
			}
			else
			{
				hItem = WM_GetDialogItem(LOCKED, ID_TEXT_9);
				preset_name_bytes = strlen((char *)GetBankName(PreBankVal));
				if( preset_name_bytes<= 10)
				{
					TEXT_SetFont(hItem, &GUI_FontExo2H100);
				}
				else if( preset_name_bytes<= 14)
				{
					TEXT_SetFont(hItem, &GUI_FontExo2H80);
				}
				else 
				{
					TEXT_SetFont(hItem, &GUI_FontExo2H60);
				}
				TEXT_SetText(hItem, (char *)GetBankName(PreBankVal));
				hItem = WM_GetDialogItem(LOCKED, ID_TEXT_8);
				TEXT_SetText(hItem, (char*)LoadPresetNumString(PreBankVal));
			}		
			PreBankVal_pre = PreBankVal;
		}		
	}
	else
	{			
		if(NameNumSel == 0 )
		{
			hItem = WM_GetDialogItem(LOCKED, ID_TEXT_8);
			TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));
			hItem = WM_GetDialogItem(LOCKED, ID_TEXT_9);
			TEXT_SetFont(hItem, &GUI_FontMP100PresetFont255);
			TEXT_SetText(hItem, (char*)LoadPresetNumString(GetBankNum()));
		}
		else
		{
			hItem = WM_GetDialogItem(LOCKED, ID_TEXT_9);
			preset_name_bytes = strlen((char *)GetBankName(GetBankNum()));
			if( preset_name_bytes<= 10)
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H100);
			}
			else if( preset_name_bytes<= 14)
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H80);
			}
			else 
			{
				TEXT_SetFont(hItem, &GUI_FontExo2H60);
			}
			TEXT_SetText(hItem, (char *)GetBankName(GetBankNum()));
			hItem = WM_GetDialogItem(LOCKED, ID_TEXT_8);
			TEXT_SetText(hItem, (char*)LoadPresetNumString(GetBankNum()));
		}			
	}
	BankNum_pre = GetBankNum();
	if(Btn7TapFlag == 1)
	{
		Btn7TapTime++;
		if(Btn7TapTime>LONGTAPTIME)
		{
			Btn7TapFlag = 0;
			Btn7TapTime = 0;
			Locked_BackState = GetPageUpState();	
		}
	}
	else
	{
		Btn7TapTime = 0;
	}
Wah_ONOFF();
GUI_Exec1();

	if(Locked_BackState != LOCKED_STATE)
	{
		StateSele(Locked_BackState);
		Locked_BackState = LOCKED_STATE;
	}
}
static WM_HWIN CreateLockedWindow(void) {
	LOCKED = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog1, WM_HBKWIN, 0, 0);
	return LOCKED;
}

void LockedInit(void)
{
	CreateLockedWindow();
	GUI_Exec();
}

void LockedDeInit(void)
{
	GUI_EndDialog(LOCKED, 0);
}

uint32_t LockedProcess(void * Message, uint8_t flag)
{
	t_msg  *msg = (t_msg *)Message;

	if (msg->u64.type == TOUCH_TYPE )
	{
		Locked_State.x = ((int)(msg->u64.time & 0x0000ffff));
		Locked_State.y = 480 - (int)(msg->u64.time >> 16);
		Locked_State.Pressed = msg->u64.val;
		Locked_State.Layer = msg->u64.spec;
		GUI_TOUCH_StoreStateEx(&Locked_State);
	}
	else if (msg->u64.type == ADC_TYPE )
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

	FS_Process(msg);
	EXP_Process(msg);
	return 0;
}
