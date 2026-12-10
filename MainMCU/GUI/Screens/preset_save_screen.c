/*
 * 处理预设命名、目标槽位选择和保存操作。
 * Handles preset naming, destination slot selection, and saving.
 */

#include "preset_save_screen.h"

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)

#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_2 (GUI_ID_USER + 0x03)
#define ID_BUTTON_3 (GUI_ID_USER + 0x04)
#define ID_BUTTON_4 (GUI_ID_USER + 0x05)
#define ID_BUTTON_5 (GUI_ID_USER + 0x24)

#define ID_BUTTON_6 (GUI_ID_USER + 0x06)
#define ID_BUTTON_7 (GUI_ID_USER + 0x07)
#define ID_BUTTON_8 (GUI_ID_USER + 0x08)
#define ID_BUTTON_9 (GUI_ID_USER + 0x09)
#define ID_BUTTON_10 (GUI_ID_USER + 0x0a)
#define ID_BUTTON_11 (GUI_ID_USER + 0x0b)
#define ID_BUTTON_12 (GUI_ID_USER + 0x0c)
#define ID_BUTTON_13 (GUI_ID_USER + 0x0d)
#define ID_BUTTON_14 (GUI_ID_USER + 0x0e)
#define ID_BUTTON_15 (GUI_ID_USER + 0x0f)
#define ID_BUTTON_16 (GUI_ID_USER + 0x10)
#define ID_BUTTON_17 (GUI_ID_USER + 0x11)
#define ID_BUTTON_18 (GUI_ID_USER + 0x12)
#define ID_BUTTON_19 (GUI_ID_USER + 0x13)
#define ID_BUTTON_20 (GUI_ID_USER + 0x14)
#define ID_BUTTON_21 (GUI_ID_USER + 0x15)
#define ID_BUTTON_22 (GUI_ID_USER + 0x16)
#define ID_BUTTON_23 (GUI_ID_USER + 0x17)
#define ID_BUTTON_24 (GUI_ID_USER + 0x18)
#define ID_BUTTON_25 (GUI_ID_USER + 0x19)
#define ID_BUTTON_26 (GUI_ID_USER + 0x1a)
#define ID_BUTTON_27 (GUI_ID_USER + 0x1b)
#define ID_BUTTON_28 (GUI_ID_USER + 0x1c)
#define ID_BUTTON_29 (GUI_ID_USER + 0x1d)
#define ID_BUTTON_30 (GUI_ID_USER + 0x1e)
#define ID_BUTTON_31 (GUI_ID_USER + 0x1f)
#define ID_BUTTON_32 (GUI_ID_USER + 0x20)
#define ID_BUTTON_33 (GUI_ID_USER + 0x21)
#define ID_BUTTON_34 (GUI_ID_USER + 0x22)
#define ID_BUTTON_35 (GUI_ID_USER + 0x23)

#define ID_TEXT_0 (GUI_ID_USER + 0x31)
#define ID_TEXT_1 (GUI_ID_USER + 0x32)

#define ID_MULTIEDIT_0 (GUI_ID_USER + 0x33)

extern GUI_CONST_STORAGE GUI_BITMAP bmsave;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_1;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressed;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1blue;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2blue;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedblue;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1red;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2red;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedred;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1orange;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2orange;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedorange;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1cyan;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2cyan;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedcyan;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1purple;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2purple;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedpurple;
extern GUI_CONST_STORAGE GUI_BITMAP bmboard_1green;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboard_2green;
extern GUI_CONST_STORAGE GUI_BITMAP bmkeyboardpressedgreen;

GUI_CONST_STORAGE GUI_BITMAP *Bmkey1[] =
{
	&bmkeyboard_2,&bmboard_1red,&bmboard_1blue,&bmboard_1purple,&bmboard_1cyan,&bmboard_1green,&bmboard_1orange,
};
GUI_CONST_STORAGE GUI_BITMAP *Bmkey2[] =
{
	&bmkeyboard_1,&bmkeyboard_2red,&bmkeyboard_2blue,&bmkeyboard_2purple,&bmkeyboard_2cyan,&bmkeyboard_2green,&bmkeyboard_2orange,
};
GUI_CONST_STORAGE GUI_BITMAP *Bmkeypressde[] =
{
	&bmkeyboardpressed,&bmkeyboardpressedred,&bmkeyboardpressedblue,&bmkeyboardpressedpurple,&bmkeyboardpressedcyan,&bmkeyboardpressedgreen,&bmkeyboardpressedorange,
};

static const char *keyboard1[] =
{	
	"Q","W","E","R","T","Y","U","I","O","P",
	"A","S","D","F","G","H","J","K","L",
	"Z","X","C","V","B","N","M",
	"abc","123"," 㲁 ","粑"
};
static const char *keyboard2[] =
{	
	"q","w","e","r","t","y","u","i","o","p",
	"a","s","d","f","g","h","j","k","l",
	"z","x","c","v","b","n","m",
	"ABC","123"," 㲁 ","粑"
};
static const char *keyboard3[] =
{	
	"0","1","2","3","4","5","6","7","8","9",
	"~","!","@","#","%","^","&","*","/",
	".",",","?","-","+","'","\x22" ,
	"+_=","ABC"," 㲁 ","粑"
};
static const char *keyboard4[] =
{	
	"(",")",":",";","<","=",">","[","\x5C","]",
	"_","\x60","{","|","}","~","!","^","/",
	".",",","?","-","+","'","\x22" ,
	"123","ABC"," 㲁 ","粑"
};

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] =
{
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_0,20, 0, 146,80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_1, 633, 0,146,80, 0, 0x0, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_2, 116, 96,60,90, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_3, 624, 96,60,90, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_4, 180, 86,60,100, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_5, 560, 86,60,100, 0, 0x0, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_6, 23,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_7, 99,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_8, 175,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_9, 251,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_10, 327,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_11, 403,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_12, 479,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_13, 555,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_14, 631,256,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_15, 707,256,70,64, 0, 0x0, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_16, 99,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_17, 175,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_18, 251,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_19, 327,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_20, 403,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_21, 479,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_22, 555,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_23, 631,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_24, 707,326,70,64, 0, 0x0, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_25, 175,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_26, 251,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_27, 327,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_28, 403,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_29, 479,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_30, 555,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_31, 631,396,70,64, 0, 0x0, 0 },

{ BUTTON_CreateIndirect, "", ID_BUTTON_32, 23,326,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_33, 23,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_34, 99,396,70,64, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_35, 707,396,70,64, 0, 0x0, 0 },

{ MULTIEDIT_CreateIndirect, "", ID_MULTIEDIT_0, 40,196,720,50, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_0, 360, 20,140,40, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_1, 250, 86,300,100, 0, 0x0, 0},
};
static const uint16_t SaveDataRectXY[4]={249,85,249+302,85+102};
WM_HWIN hWin_Save;
uint32_t     BankNum = 0;
uint32_t     BankNum_pre = 0;
uint8_t     Name[] = "00000000000000000";
uint32_t Save_BackState=SAVE_WORK_STATE;
uint8_t SaveCharNum = 0;
uint8_t SaveCharNum_pre = 0;
uint8_t KeyBoardState = 0;
uint8_t KeyBoardState_pre = 0;
uint8_t DelFlag = 0;
uint16_t DelCnt =0;
uint8_t MaxCharFlag = 0;
uint16_t MaxCnt =0;
uint16_t DelSpeed =150;

static int _DrawSkin_BUTTON(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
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
			GUI_SetColor(SetUserColor(COLOR_BTN2_UNPRESSED));
			GUI_FillRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);		
		}
		GUI_SetColor(SetUserColor(COLOR_BTN2_LINE));
		GUI_DrawRoundedRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1, 3);
		break;
	default:
		return BUTTON_DrawSkinFlex(pDrawItemInfo);
	}
	return 0;
}

static void _cbDialog(WM_MESSAGE * pMsg) {
	WM_HWIN hDlg;
	WM_HWIN hMulti;
	WM_HWIN hItem;
	hDlg = pMsg->hWin;
	uint8_t i;
	hMulti = WM_GetDialogItem(hDlg, GUI_ID_MULTIEDIT0);
	int          NCode;
	int          Id;
	uint8_t     *BankName = "";
	int charnum;
	uint16_t SkinType;

	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_OK));
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, "<<");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkin_BUTTON);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_3);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, ">>");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkin_BUTTON);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_4);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, "<");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkin_BUTTON);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_5);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, ">");
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetSkin(hItem, _DrawSkin_BUTTON);

		GetSkin(&SkinType);
		for(i = 0;i<26;i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_6+i);
			BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			BUTTON_SetText(hItem, keyboard1[i]);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, Bmkey2[SkinType]);
			BUTTON_SetBitmap(hItem, BUTTON_BI_PRESSED, Bmkeypressde[SkinType]);
		}
		for(i = 0;i<4;i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_32+i);
			BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			BUTTON_SetText(hItem, keyboard1[i+26]);
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, Bmkey1[SkinType]);
			BUTTON_SetBitmap(hItem, BUTTON_BI_PRESSED, Bmkeypressde[SkinType]);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextColor(hItem, GUI_WHITE);
		TEXT_SetText(hItem, LoadString(STATIC_STR_SAVE));		
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		BankNum = GetBankNum();
		if (BankNum >= 99)
		{
			BankNum = BankNum - 99;
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetFont(hItem, &GUI_FontMP100PresetFont124);
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_BTN2_UNPRESSED));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_TOP);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, (char*)LoadPresetNumString(BankNum));

		BankName = GetBankName(BankNum);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
		MULTIEDIT_SetFont(hItem, &GUI_FontEXO2Presetnamefont44);
		MULTIEDIT_EnableBlink(hItem, 300, 1);
		MULTIEDIT_SetBkColor(hItem, 0, SetUserColor(COLOR_BTN2_UNPRESSED));
		MULTIEDIT_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		MULTIEDIT_SetText(hItem, (char*)BankName);
		MULTIEDIT_SetMaxNumChars(hItem, 16);
		MULTIEDIT_SetInsertMode(hItem,1);
		WM_SetFocus(hItem);

		MULTIEDIT_GetText(hMulti, (char*)BankName, 16);
		charnum=MULTIEDIT_GetTextSize(hItem);
		MULTIEDIT_SetCursorOffset(hItem, charnum);
		break;
	case WM_PAINT:
		GUI_DrawBitmap(&bmsave, 317, 25);
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRect(SaveDataRectXY[0],SaveDataRectXY[1],SaveDataRectXY[2],SaveDataRectXY[3]);
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		if((Id != ID_BUTTON_35)&&(Id != ID_MULTIEDIT_0))
		{
			DelFlag = 0;
		}
		switch (Id) {
		case ID_BUTTON_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				Save_BackState=GetPageUpState();
				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
				MULTIEDIT_GetText(hItem, (char*)Name, 17);
				SetBankName(Name);
				SavePara(BankNum);
				Save_BackState=NORMAL_WORKING_STATE;
				break;
			}
			break;
		case ID_BUTTON_2:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if(BankNum >= 3)
				{
					BankNum = BankNum - 3;
				}
				else
				{
					BankNum = 96+BankNum;
				}
				break;
			}
			break;
		case ID_BUTTON_3:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				if(BankNum < 96)
				{
					BankNum = BankNum + 3;
				}
				else
				{
					BankNum = BankNum-96;
				}
				break;
			}
			break;
		case ID_BUTTON_4:
			switch (NCode) {
				case WM_NOTIFICATION_CLICKED:
					break;
				case WM_NOTIFICATION_RELEASED:
				if (BankNum > 0)
				{
					BankNum = BankNum - 1;
				}
				else
				{
					BankNum = 98;
				}

					break;
			}
		break;
		case ID_BUTTON_5:
			switch (NCode) {
				case WM_NOTIFICATION_CLICKED:
					break;
				case WM_NOTIFICATION_RELEASED:

				if (BankNum < 98)
				{
					BankNum++;
				}
				else
				{
					BankNum = 0;
				}
				break;
			}
		break;
		case ID_BUTTON_6:
		case ID_BUTTON_7:
		case ID_BUTTON_8:
		case ID_BUTTON_9:
		case ID_BUTTON_10:
		case ID_BUTTON_11:
		case ID_BUTTON_12:
		case ID_BUTTON_13:
		case ID_BUTTON_14:
		case ID_BUTTON_15:
		case ID_BUTTON_16:
		case ID_BUTTON_17:
		case ID_BUTTON_18:
		case ID_BUTTON_19:
		case ID_BUTTON_20:
		case ID_BUTTON_21:
		case ID_BUTTON_22:
		case ID_BUTTON_23:
		case ID_BUTTON_24:
		case ID_BUTTON_25:
		case ID_BUTTON_26:
		case ID_BUTTON_27:
		case ID_BUTTON_28:
		case ID_BUTTON_29:
		case ID_BUTTON_30:
		case ID_BUTTON_31:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
				switch(KeyBoardState)
				{
					case 0:
						MULTIEDIT_AddText(hItem,keyboard1[Id - ID_BUTTON_6]);
						break;
					case 1:
						MULTIEDIT_AddText(hItem,keyboard2[Id - ID_BUTTON_6]);
						break;
					case 2:
						MULTIEDIT_AddText(hItem,keyboard3[Id - ID_BUTTON_6]);
						break;
					case 3:
						MULTIEDIT_AddText(hItem,keyboard4[Id - ID_BUTTON_6]);
						break;
					default:
						break;
				}
				charnum=MULTIEDIT_GetTextSize(hItem);
				if(charnum>=0x11)
				{
					MaxCharFlag = 1;
					MULTIEDIT_SetTextColor(hItem, 0, GUI_RED);
				}				
				break;
			}
			break;
		case ID_BUTTON_32:
		switch (NCode) {
		case WM_NOTIFICATION_CLICKED:
			break;
		case WM_NOTIFICATION_RELEASED:
			switch(KeyBoardState)
			{
				case 0:
					KeyBoardState = 1;
					break;
				case 1:
					KeyBoardState = 0;
					break;
				case 2:
					KeyBoardState = 3;
					break;
				case 3:
					KeyBoardState = 2;
					break;
				default:
					break;
			}
			break;
		}
		break;
		case ID_BUTTON_33:
		switch (NCode) {
		case WM_NOTIFICATION_CLICKED:
			break;
		case WM_NOTIFICATION_RELEASED:
			switch(KeyBoardState)
			{
				case 0:
					KeyBoardState = 2;
					break;
				case 1:
					KeyBoardState = 2;
					break;
				case 2:
					KeyBoardState = 0;
					break;
				case 3:
					KeyBoardState = 0;
					break;
				default:
					break;
			}
			break;
		}
		break;
		case ID_BUTTON_34:
		switch (NCode) {
		case WM_NOTIFICATION_CLICKED:
			break;
		case WM_NOTIFICATION_RELEASED:
			hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
			MULTIEDIT_AddText(hItem," ");
			charnum=MULTIEDIT_GetTextSize(hItem);
			if(charnum>=0x11)
			{
				MaxCharFlag = 1;
				MULTIEDIT_SetTextColor(hItem, 0, GUI_RED);
			}
			break;
		}
		break;
		case ID_BUTTON_35:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				DelFlag = 1;
				break;
			case WM_NOTIFICATION_RELEASED:
				DelFlag = 0;
				hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
				MULTIEDIT_AddKey(hItem, GUI_KEY_BACKSPACE);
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

void SaveWork1ms(void)
{
	WM_HWIN  hItem;

	WM_SelectWindow(hWin_Save);
	uint8_t i;
	hItem = WM_GetDialogItem(hWin_Save, ID_MULTIEDIT_0);
	if(WM_HasFocus(hItem) == 0)
	{
		WM_SetFocus(hItem);
	}
	if(DelFlag == 1)
	{
		DelCnt++;
		if(DelCnt>=DelSpeed)
		{
			if(DelSpeed == 150)
			{
				DelSpeed = 70;
			}
			else if(DelSpeed == 70)
			{
				DelSpeed = 35;
			}
			else if(DelSpeed <= 35)
			{
				DelSpeed = 10;
			}
			DelCnt = 0;
			hItem = WM_GetDialogItem(hWin_Save, ID_MULTIEDIT_0);
			MULTIEDIT_AddKey(hItem, GUI_KEY_BACKSPACE);
		}
	}
	else
	{
		DelSpeed = 150;
		DelCnt = 0;
	}
	if(MaxCharFlag == 1)
	{
		MaxCnt++;
		if(MaxCnt>=50)
		{
			hItem = WM_GetDialogItem(hWin_Save, ID_MULTIEDIT_0);
			MULTIEDIT_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));			
			MaxCnt = 0;
			MaxCharFlag = 0;
		}
	}
	else
	{
		MaxCnt = 0;
	}

	if(BankNum_pre!=BankNum)
	{
		hItem = WM_GetDialogItem(hWin_Save, ID_TEXT_1);
		TEXT_SetText(hItem, (char*)LoadPresetNumString(BankNum));
		BankNum_pre=BankNum;		
	}
	if(KeyBoardState_pre!=KeyBoardState)
	{
		KeyBoardState_pre =KeyBoardState;
		for(i = 0;i<30;i++)
		{
			hItem = WM_GetDialogItem(hWin_Save, ID_BUTTON_6+i);
			switch(KeyBoardState)
			{
				case 0:
					BUTTON_SetText(hItem, keyboard1[i]);
					break;
				case 1:
					BUTTON_SetText(hItem, keyboard2[i]);
					break;
				case 2:
					BUTTON_SetText(hItem, keyboard3[i]);
					break;
				case 3:
					BUTTON_SetText(hItem, keyboard4[i]);
					break;
				default:
					break;
			}
		}
	}
	Wah_ONOFF();
	GUI_Exec1();
	if(Save_BackState!=SAVE_WORK_STATE)
	{
		StateSele(Save_BackState);
		Save_BackState=SAVE_WORK_STATE;
	}	
}

void SaveWorkInit(void)
{
	KeyBoardState = 0;
	hWin_Save = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	GUI_Exec();
}

void SaveWorkDeInit(void)
{
	GUI_EndDialog(hWin_Save, 0);
}

uint32_t SaveWorkProcess(void * Message, uint8_t flag)
{
	t_msg *msg = ((t_msg *)Message);
	if (msg->u64.type == TOUCH_TYPE)
	{
		GUI_PID_STATE State;
		State.x = ((int)(msg->u64.time & 0x0000ffff));
		State.y = 480 - (int)(msg->u64.time >> 16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;
		GUI_TOUCH_StoreStateEx(&State);
	}
	else if (msg->u64.type == ADC_TYPE )
	{
		if (msg->u64.id == EXPADC2_4)
		{			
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
	return 0;
}
