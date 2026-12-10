/*
 * 在诊断窗口中显示效果模块的参数或 MIDI 错误数据。
 * Displays effect module parameters or MIDI error data in the diagnostic dialog.
 */

#include "diagnostic_dialog.h"

WM_HWIN hintProcess_h;

#define ID_WINDOW_0 (GUI_ID_USER + 0x06)
#define ID_BUTTON_0 (GUI_ID_USER + 0x08)
#define ID_MULTIEDIT_0 (GUI_ID_USER + 0x0B)

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = {
  { WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 2, 4, 543, 286, 0, 0x0, 0 },
  { BUTTON_CreateIndirect, "Button", ID_BUTTON_0, 457, 264, 80, 20, 0, 0x0, 0 },
  { MULTIEDIT_CreateIndirect, "Multiedit", ID_MULTIEDIT_0, 2, 0, 537, 261, 0, 0x0, 0 },
};

#include "stdio.h"
#include "string.h"
uint8_t strText[512];
static void _cbDialog(WM_MESSAGE * pMsg) {
  WM_HWIN hItem;
  int     NCode;
  int     Id;

  switch (pMsg->MsgId) {
  case WM_INIT_DIALOG:
    hItem = pMsg->hWin;
    WINDOW_SetBkColor(hItem, 0x00000000);
    hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
    BUTTON_SetText(hItem, "OK");
    hItem = WM_GetDialogItem(pMsg->hWin, ID_MULTIEDIT_0);
	MULTIEDIT_SetBkColor(hItem, MULTIEDIT_CI_EDIT, GUI_BLACK);
	MULTIEDIT_SetTextColor(hItem, MULTIEDIT_CI_EDIT, GUI_WHITE);
    MULTIEDIT_SetText(hItem, (char *)strText);

    break;
  case WM_NOTIFY_PARENT:
    Id    = WM_GetId(pMsg->hWinSrc);
    NCode = pMsg->Data.v;
    switch(Id) {
    case ID_BUTTON_0:
      switch(NCode) {
      case WM_NOTIFICATION_CLICKED:
        break;
      case WM_NOTIFICATION_RELEASED:
		GUI_EndDialog(hintProcess_h, 0);
        break;
      }
      break;
    case ID_MULTIEDIT_0:
      switch(NCode) {
      case WM_NOTIFICATION_CLICKED:
        break;
      case WM_NOTIFICATION_RELEASED:
        break;
      case WM_NOTIFICATION_VALUE_CHANGED:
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

uint8_t *ModeName[MAX_ALGOR_NUM] = {
(uint8_t *)"FX1",
(uint8_t *)"FX2",
(uint8_t *)"AMP",
(uint8_t *)"NR",
(uint8_t *)"IR",
(uint8_t *)"EQ",
(uint8_t *)"FX3",
(uint8_t *)"DLY",
(uint8_t *)"REVB",
};

void hintProcess(uint8_t *Flag)
{
	WM_HWIN hItem;

	if(WM_IsWindow(hintProcess_h) == 0)
	{
		hintProcess_h = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
		WM_SetStayOnTop(hintProcess_h, 1);

		GUI_Exec();

		hItem = WM_GetDialogItem(hintProcess_h, ID_MULTIEDIT_0);

		if(Flag == NULL)
		{
			for(int i=0;i<(DRUM_ALGOR_NUM);i++)
			{
				sprintf((char *)strText,"%s: %s, %s, ",ModeName[i],
													GetAlgorName(i, HardwareParamter.PresetPara.LoadAlgorNum[i]), 
													(HardwareParamter.PresetPara.AlgorOFFON[i] == 1)?"ON":"OFF");
				int len = strlen((char *)strText);
				for(int j=0;j<(GetPareNum(i, HardwareParamter.PresetPara.LoadAlgorNum[i]));j++)
				{
					const uint8_t * paraStr = GetParaValDisplay(i, 
															  HardwareParamter.PresetPara.LoadAlgorNum[i], 
															  j, 
															  HardwareParamter.PresetPara.AlgorPresetPara[i][j]);
					sprintf((char *)&strText[len], "%s, ", paraStr);
					len = strlen((char *)strText);
				}
				strText[len] = '\n';
				strText[len+1] = '\0';
				MULTIEDIT_AddText(hItem, (char *)strText);
			}
		}
		else
		{
			int len = 0;
			StrCopy(&strText[len],(uint8_t *)"MIDI ERROE:");
			len = strlen((char *)strText);
			for(int i=0;i<20;i++)
			{
				myitoa(Flag[i], (char *)&strText[len], 16);
				len = strlen((char *)strText);
			}
			MULTIEDIT_AddText(hItem, (char *)strText);
		}
		GUI_Exec();
	}
}
