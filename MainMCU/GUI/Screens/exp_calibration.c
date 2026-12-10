/*
 * 引导用户操作表情踏板并显示校准结果。
 * Guides the user through expression pedal calibration and shows the result.
 */

#include "exp_calibration.h"

#define ID_WINDOW_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_0 (GUI_ID_USER + 0x02)
#define ID_BUTTON_1 (GUI_ID_USER + 0x03)
#define ID_BUTTON_2 (GUI_ID_USER + 0x04)
#define ID_TEXT_0 (GUI_ID_USER + 0x10)
#define ID_TEXT_1 (GUI_ID_USER + 0x11)

extern GUI_CONST_STORAGE GUI_BITMAP bmfailedA;
extern GUI_CONST_STORAGE GUI_BITMAP bmexp_tread1;
extern GUI_CONST_STORAGE GUI_BITMAP bmexp_tread2;
extern GUI_CONST_STORAGE GUI_BITMAP bmexp_tread3;
extern GUI_CONST_STORAGE GUI_BITMAP bmexp_tread4;

static GUI_CONST_STORAGE GUI_BITMAP *bitmap[] = { &bmexp_tread4, &bmexp_tread1 ,
&bmexp_tread2, &bmexp_tread3, &bmfailedA };

WM_HWIN hWin_ExpCal;

static unsigned int ADC_Min[2];
static unsigned int ADC_Max[2];
static unsigned int Trigger[2];

static void _cbDialog1(WM_MESSAGE * pMsg);

static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] =
{
	{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "< BACK", ID_BUTTON_0,20, 0, 146,80, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "NEXT", ID_BUTTON_1, 633, 0,146,80, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Text", ID_TEXT_0, 251, 30, 298, 22, 0, 0x64, 0 },
	{ TEXT_CreateIndirect, "Text", ID_TEXT_1, 0, 331,800, 40, 0, 0x64, 0 },
	{ BUTTON_CreateIndirect, "", ID_BUTTON_2,  316, 157, 168,168, 0, 0x0, 0 },
};

uint8_t Calstate = 0;
uint8_t Calstate_pre = 0;
uint8_t CalCompleteFlag = 0;

static void _cbDialog1(WM_MESSAGE * pMsg) {
	WM_HWIN hItem;
	int     NCode;
	int     Id;
	char str[120];

	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:

		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_NEXT));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		if (HardwareParamter.exp1_flag==1)
		{
			TEXT_SetText(hItem, LoadString(STATIC_STR_EXP1_CAL));		
		}
		else if(HardwareParamter.exp2_flag==1)
		{
			TEXT_SetText(hItem, LoadString(STATIC_STR_EXP2_CAL));
		}
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		strcpy(str, LoadString(STATIC_STR_CAL_FULLUP1));
		strcat(str, LoadString(STATIC_STR_CAL_FULLUP2));	
		TEXT_SetText(hItem,str);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
		BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[0]);
		WM_DisableWindow(hItem);
		break;
	case WM_PAINT:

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
				StateSele(HardwareParamter.PageUpFunState);
				for(int i=0; i<2; i++)
				{
					ADC_Min[i]=0;
					ADC_Max[i]=0;
					Trigger[i]=0;
				}

				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				Calstate++;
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

void EXP_Calibration1ms(void)
{
	WM_HWIN hItem;
	char str[120];
	if(Calstate_pre!=Calstate)
	{
		Calstate_pre = Calstate;
		switch(Calstate)
		{
			case 1:
				if (HardwareParamter.exp1_flag==1)
				{
				}
				else if(HardwareParamter.exp2_flag==1)
				{
					ADC_Min[1] = GetADVal(EXPADC2_4);
					ADC_Min[1] = ADC_Min[1] * 101 / 100;
				}
				hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_2);
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[Calstate]);
				hItem = WM_GetDialogItem(hWin_ExpCal, ID_TEXT_1);
				strcpy(str, LoadString(STATIC_STR_CAL_FULLDOWN1));
				strcat(str, LoadString(STATIC_STR_CAL_FULLDOWN2));	
				TEXT_SetText(hItem,str);
				break;
			case 2:
				if (HardwareParamter.exp1_flag==1)
				{
				}
				else if(HardwareParamter.exp2_flag==1)
				{
					ADC_Max[1] = GetADVal(EXPADC2_4);
					ADC_Max[1] = ADC_Max[1] * 99 / 100;
					if((ADC_Min[1] < ADC_Max[1]))
					{
						SetEXPCalibrationMinMax(1, ADC_Min[1], ADC_Max[1], Trigger[1]);

						hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_2);
						BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[3]);
						hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_1);
						WM_HideWindow(hItem);

						hItem = WM_GetDialogItem(hWin_ExpCal, ID_TEXT_1);
						TEXT_SetText(hItem, LoadString(STATIC_STR_CAL_COMPLETE));

						EXPProcess(GetADVal(EXPADC2_4), 1);
						SaveEXPCalibrationData();
						CalCompleteFlag = 1;
					}
					else
					{
						hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_1);
						BUTTON_SetText(hItem, LoadString(STATIC_STR_CAL_REPEAT));

						hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_2);
						BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[4]);
						EXPProcess(GetADVal(EXPADC2_4), 1);
						hItem = WM_GetDialogItem(hWin_ExpCal, ID_TEXT_1);
						TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
						TEXT_SetText(hItem, LoadString(STATIC_STR_CAL_FAILED));

						for(int i=1; i<2; i++)
						{
							ADC_Min[i]=0;
							ADC_Max[i]=0;
							Trigger[i]=0;
						}
					}
				}
			break;
			case 3:
			if (HardwareParamter.exp1_flag==1)
			{
			}
			else if(HardwareParamter.exp2_flag==1)
			{
				Calstate = 0;
				hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_1);
				BUTTON_SetText(hItem,  LoadString(STATIC_STR_NEXT));

				hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_2);
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[Calstate]);

				hItem = WM_GetDialogItem(hWin_ExpCal, ID_TEXT_1);
				strcpy(str, LoadString(STATIC_STR_CAL_FULLUP1));
				strcat(str, LoadString(STATIC_STR_CAL_FULLUP2));
				TEXT_SetText(hItem,str);
			}
			break;
			case 4:
				Calstate = 0;
				hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_1);
				BUTTON_SetText(hItem,  LoadString(STATIC_STR_NEXT));

				hItem = WM_GetDialogItem(hWin_ExpCal, ID_BUTTON_2);
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bitmap[Calstate]);

				hItem = WM_GetDialogItem(hWin_ExpCal, ID_TEXT_1);
				strcpy(str, LoadString(STATIC_STR_CAL_FULLUP1));
				strcat(str, LoadString(STATIC_STR_CAL_FULLUP2));
				TEXT_SetText(hItem,str);
				break;
		}
	}

	if(Calstate == 2)
	{
		if (HardwareParamter.exp1_flag==1)
		{
		}
		else if(HardwareParamter.exp2_flag==1)
		{
			if(GetADVal(EXPADC2_4) > Trigger[1])
			{
				Trigger[1] = GetADVal(EXPADC2_4);
			}
		}
	}
	GUI_Exec1();
}

void EXP_CalibrationInit(void)
{
	hWin_ExpCal = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog1, WM_HBKWIN, 0, 0);
	GUI_Exec();
}

void EXP_CalibrationDeInit(void)
{
	Calstate = 0;
	Calstate_pre = 0;
	CalCompleteFlag = 0;
	GUI_EndDialog(hWin_ExpCal, 0);
}

uint32_t EXP_CalibrationProcess(void * Message, uint8_t flag)
{
	t_msg  *msg = (t_msg *)Message;
	if (msg->u64.type == TOUCH_TYPE && flag == 0)
	{
		static GUI_PID_STATE State;
		State.x = ((int)(msg->u64.time & 0x0000ffff));
		State.y = 480 - (int)(msg->u64.time >> 16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;

		GUI_TOUCH_StoreStateEx(&State);

		if (msg->u64.id == TOUCH_ID && flag == 0)
		{
		}
		else
		{
			return 0;
		}

		return 1;
	}
	else if (msg->u64.type == ADC_TYPE && flag == 0)
	{
		if (msg->u64.id == VOL_ADC0_3)
		{
			SetGlobalVol(msg->u64.spec);
		}
		else
		{
			return 0;
		}
		return 1;
	}
	return 0;
}
