/*
 * 显示恢复出厂设置的确认界面并处理用户选择。
 * Shows the factory reset confirmation and handles the user’s selection.
 */

#include "factory_reset_screen.h"

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_2 (GUI_ID_USER + 0x03)
#define ID_BUTTON_3 (GUI_ID_USER + 0x04)
#define ID_TEXT_0 (GUI_ID_USER + 0x05)
#define ID_TEXT_1 (GUI_ID_USER + 0x06)
#define ID_PROGBAR_0 (GUI_ID_USER + 0x07)

#define MY_MESSAGE_1 (WM_USER + 0)

static void _cbDialog(WM_MESSAGE * pMsg);
WM_HWIN hWin_FacRes;
uint8_t FactoryResetFocusindex = 0;
uint8_t FactoryResetState = 0;
static int ClearSumcount=0;
uint32_t FACTORY_BackState = FACTORY_RESET_STATE;
static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] =
{
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_0, 100, 30,600,40, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_1,22, 93, 758, 182, 0, 0x64, 0 },
{ BUTTON_CreateIndirect, "Button", ID_BUTTON_1, 130, 292,140,52, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "Button", ID_BUTTON_2, 530, 292,140,52, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "Button", ID_BUTTON_3, 330,  292, 140,52, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "Progbar", ID_PROGBAR_0,21,292,760, 60, 0, 0x0, 0 },
};
static void _cbDialog(WM_MESSAGE * pMsg) {
	WM_HWIN hItem;
	int     NCode;
	int     Id;
	char str[256];

	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:

		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_NO));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_YES));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_3);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_OK));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_FACTORY));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));

		strcpy(str, LoadString(STATIC_STR_GLOBAL_FACTORY_WARNNING1));
		strcat(str, LoadString(STATIC_STR_GLOBAL_FACTORY_WARNNING2));
		strcat(str, LoadString(STATIC_STR_GLOBAL_FACTORY_WARNNING3));			
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem, str);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0);
		WM_HideWindow(hItem);
		break;
	case WM_PAINT:

		GUI_SetColor( SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRect(21, 92, 780, 275);
		if(FactoryResetState == 1)
		{
			GUI_DrawRect(20, 291, 782, 352);
		}
		break;

	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) {
		case ID_BUTTON_1:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				FACTORY_BackState=GLOBAL_WORK_STATE;
				break;
			}
			break;
		case ID_BUTTON_2:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:

				ClearSumcount = ClearUserParaInit();
				hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0);
				PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
				PROGBAR_SetMinMax(hItem, 0, ClearSumcount);
				PROGBAR_SetValue(hItem, 0);
				WM_ShowWindow(hItem);
				FactoryResetState = 1;
				strcpy(str, LoadString(STATIC_STR_GLOBAL_FACTORY_RESETTING1));
				strcat(str, LoadString(STATIC_STR_GLOBAL_FACTORY_RESETTING2));		
				hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
				TEXT_SetText(hItem, str);
				hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
				WM_HideWindow(hItem);
				GUI_SetColor( SetUserColor(COLOR_MAIN_LINE));
				GUI_DrawRect(20, 291, 782, 352);		
				break;
			}
			break;
			case ID_BUTTON_3:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				FACTORY_BackState=NORMAL_WORKING_STATE;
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

static uint16_t language_BK;

void FactoryReset1ms(void)
{
	WM_HWIN hItem;
	static int Clear_count=0;
	if(FactoryResetState == 1)
	{
		GUI_SetColor( SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRect(20, 291, 782, 352);
		Clear_count++;
		if(Clear_count <= ClearSumcount)
		{
			WorkState(0);
			DrumONOFF(0);
			SetLoopState(5);
			hItem = WM_GetDialogItem(hWin_FacRes, ID_PROGBAR_0);
			PROGBAR_SetValue(hItem, Clear_count);
			ClearUserPara();
		}
		else
		{
			Clear_count=0;
			WorkState(1);			
			ClearComplete((HardwareParamter_t *)&HardwareParamter);			
			FactoryResetFocusindex =0;
			FactoryResetState = 2;
			Setlanguagetype(language_BK);
			hItem = WM_GetDialogItem(hWin_FacRes, ID_PROGBAR_0);
			WM_HideWindow(hItem);
			hItem = WM_GetDialogItem(hWin_FacRes, ID_BUTTON_3);
			WM_ShowWindow(hItem);
			WM_SetFocus(hItem);
			hItem = WM_GetDialogItem(hWin_FacRes, ID_TEXT_1);
			TEXT_SetText(hItem, LoadString(STATIC_STR_GLOBAL_FACTORY_FINISHED));			
		}
		FactoryResetFocusindex = 0;
	}

	Wah_ONOFF();
	GUI_Exec();
	if(FACTORY_BackState != FACTORY_RESET_STATE)
	{
		StateSele(FACTORY_BackState);
		FACTORY_BackState = FACTORY_RESET_STATE;
	}
}

void FactoryResetInit(void)
{
	Getlanguagetype(&language_BK);
	hWin_FacRes = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog, WM_HBKWIN, 0, 0);
	GUI_Exec();
}

void FactoryResetDeInit(void)
{
	FactoryResetState = 0;
	GUI_EndDialog(hWin_FacRes, 0);
}

uint32_t FactoryResetProcess(void * Message, uint8_t flag)
{
	t_msg  *msg = (t_msg *)Message;
	if (msg->u64.type == TOUCH_TYPE )
	{
		GUI_PID_STATE State;
		State.x = ((int)(msg->u64.time & 0x0000ffff));
		State.y = 480 - (int)(msg->u64.time >> 16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;

		GUI_TOUCH_StoreStateEx(&State);

		GUI_Exec();
		if (msg->u64.id == TOUCH_ID )
		{
		}
		else
		{
			return 0;
		}
		return 1;
	}
	else if (msg->u64.type == ADC_TYPE)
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
