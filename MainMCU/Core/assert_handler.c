/*
 * 在设备屏幕上显示断言失败的表达式和源码位置。
 * Displays the failing assertion and its source location on the device screen.
 */

#include "assert_handler.h"

#include "DIALOG.h"

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_TEXT_0 (GUI_ID_USER + 0x03)
#define ID_TEXT_1 (GUI_ID_USER + 0x04)
#define ID_TEXT_2 (GUI_ID_USER + 0x05)
#define ID_TEXT_3 (GUI_ID_USER + 0x06)
#define ID_TEXT_4 (GUI_ID_USER + 0x07)
#define ID_TEXT_5 (GUI_ID_USER + 0x08)
#define ID_TEXT_6 (GUI_ID_USER + 0x0A)

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = {
  { WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 4, 6, 410, 179, 0, 0x0, 0 },
  { TEXT_CreateIndirect, "ErrorCodeName", ID_TEXT_0, 15, 68, 60, 19, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "Code", ID_TEXT_1, 77, 65, 326, 23, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "Text", ID_TEXT_2, 18, 90, 56, 13, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "File", ID_TEXT_3, 71, 90, 332, 20, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "Text", ID_TEXT_4, 21, 115, 50, 16, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "Line", ID_TEXT_5, 77, 115, 321, 18, 0, 0x64, 0 },
  { TEXT_CreateIndirect, "Text", ID_TEXT_6, 10, 9, 380, 38, 0, 0x64, 0 },
};

static void _cbDialog(WM_MESSAGE * pMsg) {
  WM_HWIN hItem;

  switch (pMsg->MsgId) {
  case WM_INIT_DIALOG:
    hItem = pMsg->hWin;
    WINDOW_SetBkColor(hItem, GUI_BLACK);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    TEXT_SetText(hItem, "error code:");
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
    TEXT_SetText(hItem, "NULL");
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
    TEXT_SetText(hItem, "ErrorFile:");
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_3);
    TEXT_SetText(hItem, "NULL");
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_4);
    TEXT_SetText(hItem, "ErrorLine:");
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_5);
    TEXT_SetText(hItem, "NULL");
    TEXT_SetTextColor(hItem, 0x00FFFFFF);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_6);
    TEXT_SetText(hItem, "Record the error and restart");
    TEXT_SetFont(hItem, GUI_FONT_32B_1);
    TEXT_SetTextColor(hItem, 0x000000FF);
    break;
  default:
    WM_DefaultProc(pMsg);
    break;
  }
}

#include "stdio.h"

uint8_t Error_LineStr[10];
uint8_t Error_failedExpr[100];
uint8_t Error_file[100];

static void ErrorStrCopy(uint8_t *TargetStr, uint8_t* sourceStr)
{
	uint32_t i = 0;

	while(sourceStr[i])
	{
		#if (DEBUG == 0)
			TargetStr[i] = sourceStr[i];
		#else
			TargetStr[i] = sourceStr[i]+10;
		#endif
		i++;
		if(i>=100)
			break;
	}
	TargetStr[i] = sourceStr[i];
}

void __aeabi_assert(const char *failedExpr, const char *file, int line)
{
	WM_HWIN hWin;
	WM_HWIN hItem;

	hWin = GUI_CreateDialogBox(_aDialogCreate, 
								GUI_COUNTOF(_aDialogCreate), 
								_cbDialog, WM_HBKWIN, 
								0, 0);

	GUI_Exec();

	hItem = WM_GetDialogItem(hWin, ID_TEXT_1);
	ErrorStrCopy(Error_failedExpr, (uint8_t *)failedExpr);
	TEXT_SetText(hItem, (const char *)Error_failedExpr);

	hItem = WM_GetDialogItem(hWin, ID_TEXT_3);
	ErrorStrCopy(Error_file, (uint8_t *)file);
	TEXT_SetText(hItem, (const char *)Error_file);

	hItem = WM_GetDialogItem(hWin, ID_TEXT_5);
	myitoa(line, (char *)Error_LineStr, 10);
	TEXT_SetText(hItem, (const char *)Error_LineStr);

    for (;;)
    {
		GUI_Delay(1);
    }
}

void aeabi_assert(uint32_t error, const char *failedExpr, const char *file, int line)
{
	if(error!=0)
	{
		__aeabi_assert(failedExpr, file, line);
	}
}
