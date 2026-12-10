/*
 * 跟踪 DSP 过载状态并控制警告窗口的显示。
 * Tracks DSP overload status and controls the warning dialog.
 */

#include "dsp_overload_warning.h"

WM_HWIN Warning_h;
WM_HWIN ActiveWindow_hObj;

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_TEXT_0 (GUI_ID_USER + 0x01)
#define ID_TEXT_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_0 (GUI_ID_USER + 0x04)

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = {
	{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 90, 100, 620, 280, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Text", ID_TEXT_0, 0, 0, 620, 80, 0, 0, 0 },
	{ TEXT_CreateIndirect, "Text", ID_TEXT_1, 0, 90, 620, 110, 0, 0, 0 },
	{ BUTTON_CreateIndirect, "", ID_BUTTON_0, 240, 200, 140, 60, 0, 0x0, 0 },
};

static uint32_t WarningFlag=0;

static void _cbDialog(WM_MESSAGE * pMsg) {
	WM_HWIN hItem;
	int     NCode;
	int     Id;
	char str[140];
	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:

		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextColor(hItem,SetUserColor(COLOR_TEXT_LIGHT_SPECIAL));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular60);	
		TEXT_SetText(hItem, LoadString(STATIC_STR_CAUTION));
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		strcpy(str, LoadString(STATIC_STR_SYSOVERLOAD));
		strcat(str, "\n");			
		strcat(str, LoadString(STATIC_STR_REORGANIZE_EFFECTCHAIN1));
		strcat(str, LoadString(STATIC_STR_REORGANIZE_EFFECTCHAIN2));			
		TEXT_SetText(hItem, str);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED,SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_OK));

		break;
	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_SPECIAL));	
		GUI_DrawRect(0, 0, 619, 80);
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) {
		case ID_BUTTON_0:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GUI_EndDialog(Warning_h, 0);

				WM_EnableWindow(ActiveWindow_hObj);
				Warning_h = 0xffff;
				WarningFlag = 1;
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

void SetWarningFlag(void)
{
	WarningFlag=0;
}

void ResourcesWarning1ms(void)
{
	static uint32_t OldTime=0;
	static uint32_t cnt = 0;
	uint32_t NewTime = GetSysTime();

	if((NewTime - OldTime)>200)
	{
		OldTime = NewTime;

		uint32_t ProcessTime;
		GetAudioProcessTime(&ProcessTime);
		HardwareParamter.ProcessTime = ProcessTime;

		if (ProcessTime > (1.44*1000))
		{
			cnt++;
			if (WM_IsWindow(Warning_h) == 0 && WarningFlag == 0 && cnt > 7)
			{
				cnt = 10;
				WarningFlag = 1;
				ResourcesWarningProcess();
			}
		}
		else
		{
		    cnt = 0;
            if(WM_IsWindow(Warning_h) != 0)
			{
				GUI_EndDialog(Warning_h, 0);
				WM_EnableWindow(ActiveWindow_hObj);
				Warning_h = 0xffff;
				WarningFlag = 1;
			}
		}
	}
}

uint8_t GetResourcesWarning(WM_HWIN *Warning)
{
	if (WM_IsWindow(Warning_h) == 0)
	{
		return 0;
	}
	else
	{
		*Warning = Warning_h;

		return 1;
	}
}

void ResourcesWarningProcess(void)
{
	Warning_h = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	WM_SetStayOnTop(Warning_h, 1);
	GUI_Exec();
}
