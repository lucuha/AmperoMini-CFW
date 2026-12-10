/*
 * 显示硬件测试结果并处理测试模式下的输入。
 * Displays hardware test results and handles input in test mode.
 */

#include "hardware_test_screen.h"
#include "key.h"

#define FACTORY_PRODUCT_ID "\x4D\x50\x2D\x35\x30"

WM_HWIN hWin_MP100;

BUTTON_SKINFLEX_PROPS BUTTON_Props_PRESSED;
BUTTON_SKINFLEX_PROPS BUTTON_Props_FOCUSSED;
BUTTON_SKINFLEX_PROPS BUTTON_Props_ENABLED;
BUTTON_SKINFLEX_PROPS BUTTON_Props_DISABLED;

PROGBAR_SKINFLEX_PROPS PROGBAR_Props_original;

typedef struct {
	uint16_t Vol;
	uint16_t Encode1;
	uint16_t Encode2;
	uint16_t Encode3;
	uint16_t Encode4;

	uint16_t FS1_Click;
	uint16_t FS1_ClickResele;
	uint16_t FS1_Long;
	uint16_t FS1_AllLong;

	uint16_t FS2_Click;
	uint16_t FS2_ClickResele;
	uint16_t FS2_Long;
	uint16_t FS2_AllLong;

	uint16_t FS3_Click;
	uint16_t FS3_ClickResele;
	uint16_t FS3_Long;
	uint16_t FS3_AllLong;

	uint16_t FS4_Click;
	uint16_t FS4_ClickResele;
	uint16_t FS4_Long;
	uint16_t FS4_AllLong;

	uint16_t Encode1Key_Click;
	uint16_t Encode1Key_ClickResele;
	uint16_t Encode1Key_Long;
	uint16_t Encode1Key_AllLong;

	uint16_t Encode2Key_Click;
	uint16_t Encode2Key_ClickResele;
	uint16_t Encode2Key_Long;
	uint16_t Encode2Key_AllLong;

	uint16_t Encode3Key_Click;
	uint16_t Encode3Key_ClickResele;
	uint16_t Encode3Key_Long;
	uint16_t Encode3Key_AllLong;

	uint16_t Encode4Key_Click;
	uint16_t Encode4Key_ClickResele;
	uint16_t Encode4Key_Long;
	uint16_t Encode4Key_AllLong;

	uint16_t EXPKey_Click;
	uint16_t EXPKey_ClickResele;
	uint16_t EXPKey_Long;
	uint16_t EXPKey_AllLong;	
	uint16_t DOUBLE_FS1_FS2;
	uint16_t DOUBLE_FS2_FS3;
	uint16_t DOUBLE_FS3_FS4;
}wen_t;
wen_t MP100TestData;

#include "DIALOG.h"

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_PROGBAR_0 (GUI_ID_USER + 0x06)
#define ID_BUTTON_1 (GUI_ID_USER + 0x07)
#define ID_BUTTON_2 (GUI_ID_USER + 0x08)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x0C)
#define ID_TEXT_0 (GUI_ID_USER + 0x0D)
#define ID_TEXT_2 (GUI_ID_USER + 0x10)
#define ID_TEXT_3 (GUI_ID_USER + 0x11)

#define ID_BUTTON_6 (GUI_ID_USER + 0x1B)
#define ID_BUTTON_8 (GUI_ID_USER + 0x1D)

#define ID_WINDOW_1 (GUI_ID_USER + 0x1F)

#define ID_TEXT_4 (GUI_ID_USER + 0x20)
#define ID_BUTTON_LCD_CONFIG (GUI_ID_USER + 0x21)
#define ID_BUTTON_MCU_DSP_IO_TEST (GUI_ID_USER + 0x22)
#define ID_BUTTON_MCU_DSP_IO_TEST_OUT (GUI_ID_USER + 0x23)

#define ID_BUTTON_TOUCH_CONFIG (GUI_ID_USER + 0x24)
#define ID_TEXT_5 (GUI_ID_USER + 0x25)
#define ID_TEXT_6 (GUI_ID_USER + 0x26)
#define ID_BUTTON_STARTUP (GUI_ID_USER + 0x30)
#define ID_TEXT_VOL (GUI_ID_USER + 0x31)

static void _cbDialog(WM_MESSAGE * pMsg);
static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = {
	{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },

	{ PROGBAR_CreateIndirect, "Vol", ID_PROGBAR_0,				50, 90, 100, 30, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Volume", ID_TEXT_VOL,				50, 70, 100, 30, 0, 0x0, 0},
	{ BUTTON_CreateIndirect, "Normal\nMode", ID_BUTTON_STARTUP, 50, 160, 100, 103, 0, 0x0, 0 },

	{ BUTTON_CreateIndirect, "FS1", ID_BUTTON_1,		100, 355, 100, 40, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "FS2", ID_BUTTON_2,		600, 355, 100, 40, 0, 0x0, 0 },

	{ PROGBAR_CreateIndirect, "External Pad", ID_PROGBAR_2,		600, 90, 120, 30, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "External Pad", ID_TEXT_0,			600, 70, 120, 20, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "EXP Calibrate", ID_BUTTON_8,		600, 160, 150, 40, 0, 0x0, 0 },

	{ BUTTON_CreateIndirect, "MCU->DSP", ID_BUTTON_MCU_DSP_IO_TEST,			600, 230, 120, 40, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Succeed", ID_BUTTON_MCU_DSP_IO_TEST_OUT,		540, 270, 250, 40, 0, 0x0, 0 },

	{ BUTTON_CreateIndirect, "LCD CONFIG", ID_BUTTON_LCD_CONFIG,		328, 90, 120, 40, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "TOUCH CONFIG", ID_BUTTON_TOUCH_CONFIG,	328, 160, 120, 40, 0, 0x0, 0 },
	{ BUTTON_CreateIndirect, "Window", ID_BUTTON_6, 					328, 230, 120, 40, 0, 0x0, 0 },

	{ TEXT_CreateIndirect, "MIDI cmd:", ID_TEXT_2, 20, 20, 100, 25, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Midi",ID_TEXT_3, 120, 20, 680, 25, 0, 0x64, 0 },

	{ TEXT_CreateIndirect, "Midi",ID_TEXT_4, 240, 320, 400, 25, 0, 0x0, 0 },

	{ TEXT_CreateIndirect, "Hardware Version", ID_TEXT_5, 300, 400, 250, 24, 0, 0x0, 0 },
	{ TEXT_CreateIndirect, "Software Version", ID_TEXT_6, 300, 424, 250, 24, 0, 0x0, 0 },
};

static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] = {
  { WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
};

static void _cbDialog1(WM_MESSAGE * pMsg) 
{
	WM_HWIN hItem;
	static int Flag = 0;
	static int CunFlag = 1;
	switch (pMsg->MsgId) 
	{
	case WM_TOUCH:
		if (pMsg->Data.p != NULL)
		{
			GUI_PID_STATE *Touch = (GUI_PID_STATE *)pMsg->Data.p;
			if (Flag == 0 && Touch->Pressed == 1)
			{
				Flag = 1;
				hItem = pMsg->hWin;
				if (CunFlag == 0)
				{
					WINDOW_SetBkColor(hItem, GUI_RED);
					CunFlag++;
				}
				else if (CunFlag == 1)
				{
					WINDOW_SetBkColor(hItem, GUI_GREEN);
					CunFlag++;
				}
				else if (CunFlag == 2)
				{
					WINDOW_SetBkColor(hItem, GUI_BLUE);
					CunFlag++;
				}
				else if (CunFlag == 3)
				{
					CunFlag++;
				}
				if(CunFlag > 3)
				{
					CunFlag = 0;
					GUI_EndDialog(hWin_MP100, 0);
					hWin_MP100 = GUI_CreateDialogBox(_aDialogCreate, 
													GUI_COUNTOF(_aDialogCreate), 
													_cbDialog, 
													WM_HBKWIN, 0, 0);
				}
			}
			else if(Flag == 1 && Touch->Pressed == 0)
			{
				Flag = 0;
			}
		}
		break;
	case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, 0x000000FF);
		break;
	default:
		WM_DefaultProc(pMsg);
		break;
	}
}

void SetProgbar(WM_HWIN hWin, int Id, int val)
{
	WM_HWIN hItem;

	hItem = WM_GetDialogItem(hWin, Id);

	PROGBAR_SetValue(hItem, val);
}

void SetBottonLine(WM_HWIN hWin, int Id)
{
	WM_HWIN oldWm;
	static GUI_COLOR Color[2] = {GUI_WHITE, GUI_WHITE};
	GUI_Exec();

	oldWm = WM_SelectWindow(hWin);
	GUI_SetPenSize(10);

	Color[Id - ID_BUTTON_1] = ((~(Color[Id - ID_BUTTON_1])) & 0x00ffffff);
	GUI_SetColor(Color[Id - ID_BUTTON_1]);

	if (Id == ID_BUTTON_1)
		GUI_DrawLine(100 - 5, 355 - 5, 100 + 100 + 5, 355 + 20 + 5);
	else if (Id == ID_BUTTON_2)
		GUI_DrawLine(600 - 5, 355 - 5, 600 + 100 + 5, 355 + 20 + 5);

	WM_SelectWindow(oldWm);

	GUI_Exec();
}

void SetBottonLineDouble(WM_HWIN hWin, int Id)
{
	WM_HWIN oldWm;
	static GUI_COLOR Color[6] = {GUI_WHITE,GUI_WHITE,GUI_WHITE,GUI_WHITE,};
	GUI_Exec();

	if (Id == ID_BUTTON_1)
	{
		oldWm = WM_SelectWindow(hWin);
		GUI_SetPenSize(10);

		Color[1] = ((~Color[1]) & 0x00ffffff);
		GUI_SetColor(Color[1]);
		GUI_DrawLine(100 - 5, 355 - 5, 100 + 100 + 5, 355 + 20 + 5);
	}
	else if (Id == ID_BUTTON_2)
	{
		oldWm = WM_SelectWindow(hWin);
		GUI_SetPenSize(10);

		Color[2] = ((~Color[2]) & 0x00ffffff);
		GUI_SetColor(Color[2]);
		GUI_DrawLine(600 - 5, 355 - 5, 600 + 100 + 5, 355 + 20 + 5);
	}
	WM_SelectWindow(oldWm);

	GUI_Exec();
}

typedef void (*SetFont_t)(BUTTON_Handle hObj, const GUI_FONT * pFont);

typedef struct ID_Font_t_
{
	int ID;
	SetFont_t Font;
}ID_Font_t;

const ID_Font_t ID_Font_list[]={
	{ID_BUTTON_1, BUTTON_SetFont},
	{ID_BUTTON_2, BUTTON_SetFont},
	{ID_PROGBAR_0, PROGBAR_SetFont},
	{ID_PROGBAR_2, PROGBAR_SetFont},
	{ID_BUTTON_6, BUTTON_SetFont},
	{ID_BUTTON_8, BUTTON_SetFont},
	{ID_BUTTON_LCD_CONFIG, BUTTON_SetFont},
	{ID_BUTTON_TOUCH_CONFIG, BUTTON_SetFont},
	{ID_BUTTON_STARTUP, BUTTON_SetFont},
};

static __attribute__((aligned(4))) uint8_t FlashLcdFlagString[sizeof(LcdFlagString)];

static void _cbDialog(WM_MESSAGE * pMsg) {
	WM_HWIN hItem, oldWin;
	int     NCode;
	int     Id;
	char VersionString[40];
	HardwareInfo_t HardwareInfo;
	uint16_t SkinType;

    uint8_t tmp_state = 0;
    uint8_t tmp_result = 0;
	int LcdFlagString_index = 0;

	switch (pMsg->MsgId) {
	case WM_TOUCH:
		oldWin = WM_SelectWindow(pMsg->hWin);
		if (pMsg->Data.p != NULL)
		{
			GUI_PID_STATE *Touch = (GUI_PID_STATE *)pMsg->Data.p;

			GUI_SetPenSize(5);
			GUI_SetColor(GUI_BLACK);
			GUI_DrawPoint(Touch->x, Touch->y);
		}
		oldWin = WM_SelectWindow(oldWin);
		break;
	case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, 0x00FFFFFF);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_VOL);
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_3);
		TEXT_SetText(hItem, "Textqwertyuiopasdfghjklmnbvcxz12345678901234567890");
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_4);
		TEXT_SetText(hItem, "IN L->OUT L, IN L->OUT R");
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);

		PageRead(PRODUCT_INFO_ADDR, sizeof(HardwareInfo_t), (uint8_t *)&HardwareInfo);

		strcpy(VersionString,"Hardware Version:");

		if(strcmp((const char *)HardwareInfo.ProductName, FACTORY_PRODUCT_ID) != 0)
		{
			strcat(VersionString,"error");
		}
		else
		{
			strcat(VersionString,(char *)&HardwareInfo.HardwareVersion);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_5);
		TEXT_SetText(hItem, VersionString);
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);

		strcpy(VersionString, "Software Version:");
		strcat(VersionString, DISPLAY_VERSIONS);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_6);
		TEXT_SetText(hItem, VersionString);
		TEXT_SetTextColor(hItem, 0x00000000);
		TEXT_SetFont(hItem, GUI_FONT_24_1);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MCU_DSP_IO_TEST);
		BUTTON_SetFont(hItem, GUI_FONT_24_1);
		BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_BLACK);

		for(int i = 0; i < 5; i++)
		{
			DrumSyncPin(tmp_state);

			tmp_result = ADSP_CheckDrumPin((uint16_t)tmp_state);
			if(!tmp_result)
			{
				break;
			}

			if(tmp_state)
			{
				tmp_state = 0;
			}
			else
			{
				tmp_state = 1;
			}

			H_Delay(5);
		}

		if(tmp_result)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MCU_DSP_IO_TEST_OUT);
			TEXT_SetText(hItem, "MCU->DSP IO Succeed");
			TEXT_SetTextColor(hItem, GUI_BLACK);
			TEXT_SetFont(hItem, GUI_FONT_24_1);		
		}
		else
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MCU_DSP_IO_TEST_OUT);
			TEXT_SetText(hItem, "MCU->DSP IO Error(R4)");
			TEXT_SetTextColor(hItem, GUI_RED);
			TEXT_SetFont(hItem, GUI_FONT_24_1);		
		}
		for (int i = 0; i < (sizeof(ID_Font_list) / sizeof(ID_Font_t)); i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_Font_list[i].ID);
			ID_Font_list[i].Font(hItem, GUI_FONT_24_1);
		}

		PageRead(LCD_FLAG_ADDER, sizeof(LcdFlagString), (uint8_t *)FlashLcdFlagString);
		for(LcdFlagString_index = 0; LcdFlagString_index<sizeof(LcdFlagString); LcdFlagString_index++)
		{
			if(LcdFlagString[LcdFlagString_index] != FlashLcdFlagString[LcdFlagString_index])
			{
				__NOP();
				break;
			}
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_LCD_CONFIG);
		BUTTON_SetText(hItem, "NewLCD");
		BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_RED);
		if(HardwareParamter.TouchConfig == 0)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_TOUCH_CONFIG);
			BUTTON_SetText(hItem, "NewTouch");		
			BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_RED);
		}
		else
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_TOUCH_CONFIG);
			BUTTON_SetText(hItem, "OldTouch");	
			BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_BLACK);
		}
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) {
		case ID_BUTTON_6:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GUI_EndDialog(hWin_MP100, 0);
				hWin_MP100 = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog1, WM_HBKWIN, 0, 0);
				break;
			}
			break;
		case ID_BUTTON_LCD_CONFIG:
			#if 0
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				for(int j=0;j<(sizeof(LcdFlagString));j++)
					FlashLcdFlagString[j] = '\0';

				PageRead(LCD_FLAG_ADDER, sizeof(LcdFlagString), (uint8_t *)FlashLcdFlagString);
				for(LcdFlagString_index=0;LcdFlagString_index<sizeof(LcdFlagString);LcdFlagString_index++)
				{
					if(LcdFlagString[LcdFlagString_index] != FlashLcdFlagString[LcdFlagString_index])
					{
						__NOP();
						break;
					}
				}
				if(LcdFlagString_index == sizeof(LcdFlagString))
				{
					EraseSectorRT(LCD_FLAG_ADDER);

					hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_LCD_CONFIG);
					BUTTON_SetText(hItem, "OldLCD");	

					BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_BLACK);			
				}
				else
				{
					FlashAnyWrite(LcdFlagString, LCD_FLAG_ADDER, sizeof(LcdFlagString));	

					hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_LCD_CONFIG);
					BUTTON_SetText(hItem, "NewLCD");	

					BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_RED);
				}
				break;
			}
			break;
			#endif
		case ID_BUTTON_TOUCH_CONFIG:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				break;
			}
			break;
		case ID_BUTTON_MCU_DSP_IO_TEST:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				for(int i = 0; i < 5; i++)
				{
					DrumSyncPin(tmp_state);

					tmp_result = ADSP_CheckDrumPin((uint16_t)tmp_state);
					if(!tmp_result)
					{
						break;
					}

					if(tmp_state)
					{
						tmp_state = 0;
					}
					else
					{
						tmp_state = 1;
					}

					H_Delay(5);
				}

				if(tmp_result)
				{
					hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MCU_DSP_IO_TEST_OUT);
					TEXT_SetText(hItem, "MCU->DSP IO Succeed");
					TEXT_SetTextColor(hItem, GUI_BLACK);
					TEXT_SetFont(hItem, GUI_FONT_24_1);
				}
				else
				{
					hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MCU_DSP_IO_TEST_OUT);
					TEXT_SetText(hItem, "MCU->DSP IO Error(R4)");
					TEXT_SetTextColor(hItem, GUI_RED);
					TEXT_SetFont(hItem, GUI_FONT_24_1);
				}

				break;
			}
			break;
		case ID_BUTTON_8:
			switch (NCode) {
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				HardwareParamter.exp1_flag=0;
				HardwareParamter.exp2_flag=1;

				GetSkin(&SkinType);
				SetSkin(SkinType);
				ChangeSkin(SkinType);

				StateSele(EXP_CALIBRATION_STATE);
				break;
			}
			break;
		case ID_BUTTON_STARTUP:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				enter_normal_working();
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

void SteMidiText(uint8_t *data, uint32_t len)
{
	WM_HWIN hItem;
	uint8_t Str[100];
	uint8_t Str1[10];
	int i, strCun = 0,tempCun=0;

	if (len != 0)
	{
		for (i = 0; i < len; i++)
		{
			myitoa(data[i], (char *)Str1, 16);

			tempCun = 0;
			while (Str1[tempCun])
			{
				Str[strCun] = Str1[tempCun];
				tempCun++;
				strCun++;
				if (strCun >= 100)
					break;
			}
			Str[strCun] = ' '; strCun++;
			if (strCun >= 100)
				break;
		}
		Str[strCun] = '\0';
	}

	hItem = WM_GetDialogItem(hWin_MP100, ID_TEXT_3);
	TEXT_SetText(hItem, (const char *)Str);
}

uint32_t bankCopyDataFlag = 0;
uint32_t bankCun=0;
uint32_t BankData[128>>2];

void MP100Test1ms(void)
{
	GUI_Exec();
}

static uint32_t TestFlag=0;

void MP100TestInit(void)
{
	AudioInit((HardwareParamter_t *)&HardwareParamter, NULL);

	bankCopyDataFlag = 0;

	for(int i=0;i<sizeof(wen_t);i++)
	{
		((uint8_t*)(&MP100TestData))[i] = 0;
	}
	if(TestFlag == 0)
	{
		TestFlag = 1;
		BUTTON_GetSkinFlexProps(&BUTTON_Props_PRESSED, BUTTON_SKINFLEX_PI_PRESSED);
		BUTTON_GetSkinFlexProps(&BUTTON_Props_FOCUSSED, BUTTON_SKINFLEX_PI_FOCUSSED);
		BUTTON_GetSkinFlexProps(&BUTTON_Props_ENABLED, BUTTON_SKINFLEX_PI_ENABLED);
		BUTTON_GetSkinFlexProps(&BUTTON_Props_DISABLED, BUTTON_SKINFLEX_PI_DISABLED);	

		PROGBAR_GetSkinFlexProps(&PROGBAR_Props_original, 0);
	}
	else
	{
		BUTTON_SetSkinFlexProps(&BUTTON_Props_PRESSED, BUTTON_SKINFLEX_PI_PRESSED);
		BUTTON_SetSkinFlexProps(&BUTTON_Props_FOCUSSED, BUTTON_SKINFLEX_PI_FOCUSSED);
		BUTTON_SetSkinFlexProps(&BUTTON_Props_ENABLED, BUTTON_SKINFLEX_PI_ENABLED);
		BUTTON_SetSkinFlexProps(&BUTTON_Props_DISABLED, BUTTON_SKINFLEX_PI_DISABLED);

		PROGBAR_SetSkinFlexProps(&PROGBAR_Props_original, 0);
	}

	hWin_MP100 = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);

	WorkState(2);

	SetGlobalVol(255);
}

void MP100TestDeInit(void)
{
	GUI_EndDialog(hWin_MP100, 0);
}

uint8_t StrData[40];
#include "math.h"
uint32_t MP100TestProcess(void * Message, uint8_t flag)
{
	t_msg *msg = (t_msg *)Message;
	uint16_t CalibrationMin_internal;
	uint16_t CalibrationMax_internal;
	uint16_t CalibrationTrigger_internal;
	uint16_t CalibrationMin_external;
	uint16_t CalibrationMax_external;
	uint16_t CalibrationTrigger_external;

	int16_t AD_Val = msg->u64.spec;

	GetEXPCalibrationMinMax(0,
							&CalibrationMin_internal,
							&CalibrationMax_internal,
							&CalibrationTrigger_internal);

	GetEXPCalibrationMinMax(1,
							&CalibrationMin_external,
							&CalibrationMax_external,
							&CalibrationTrigger_external);

	if(msg->u64.type == ADC_TYPE)
	{
		if(msg->u64.id == TUNEREVN_1)
		{
		}
		else if(msg->u64.id == VOL_ADC0_3)
		{
			MP100TestData.Vol = AD_Val;
			myitoa(MP100TestData.Vol, (char*)StrData, 10);

			PROGBAR_Handle hItem = WM_GetDialogItem(hWin_MP100, ID_PROGBAR_0);
			PROGBAR_SetMinMax(hItem, 0, 255);

			SetProgbar(hWin_MP100, ID_PROGBAR_0, MP100TestData.Vol);
		}
		else if(msg->u64.id == EXPADC2_4)
		{
			MP100TestData.Vol = AD_Val;
			myitoa(MP100TestData.Vol, (char*)StrData, 10);

			PROGBAR_Handle hItem = WM_GetDialogItem(hWin_MP100, ID_PROGBAR_2);
			PROGBAR_SetMinMax(hItem, CalibrationMin_external, CalibrationMax_external);

			SetProgbar(hWin_MP100, ID_PROGBAR_2, MP100TestData.Vol);

			PROGBAR_SetText(hItem, (char*)StrData);
		}
		return 1;
	}
	else if(msg->u64.type == KEY_TYPE)
	{
		if(msg->u64.id == KEY_FS_ID_1)
		{
			if(msg->u64.val == key_pressed_released)
			{
				SetBottonLine(hWin_MP100, ID_BUTTON_1);
				uint8_t FS1_LED_state = MP100TestData.FS1_ClickResele%4;

				if(FS1_LED_state == 0)
				{
					SetLEDState(FS1_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS1_RED, LED_STATE_ON, 0);
				}
				else if(FS1_LED_state == 1)
				{
					SetLEDState(FS1_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS1_GREEN, LED_STATE_ON, 0);
				}
				else if(FS1_LED_state == 2)
				{
					SetLEDState(FS1_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS1_BLUE, LED_STATE_ON, 0);
				}
				else if(FS1_LED_state == 3)
				{
					SetLEDState(FS1_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS1_WHITE, LED_STATE_ON, 0);
				}	

				MP100TestData.FS1_ClickResele++;
			}
			else if(msg->u64.val == key_pressed)
			{
				WorkState(2);

				WM_HWIN hItem = WM_GetDialogItem(hWin_MP100, ID_TEXT_4);
				TEXT_SetText(hItem, "IN L->OUT L、IN L->OUT R");

				MP100TestData.FS1_Click++;
			}
			else if(msg->u64.val == key_short_held)
			{
				MP100TestData.FS1_Long++;
			}
			else if(msg->u64.val == key_long_held)
			{
				MP100TestData.FS1_AllLong++;
			}
		}
		else if(msg->u64.id == KEY_FS_ID_2)
		{
			if(msg->u64.val == key_pressed_released)
			{
				SetBottonLine(hWin_MP100, ID_BUTTON_2);
				uint8_t FS2_LED_state = MP100TestData.FS2_ClickResele%4;

				if(FS2_LED_state == 0)
				{
					SetLEDState(FS2_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS2_RED, LED_STATE_ON, 0);
				}
				else if(FS2_LED_state == 1)
				{
					SetLEDState(FS2_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS2_GREEN, LED_STATE_ON, 0);
				}
				else if(FS2_LED_state == 2)
				{
					SetLEDState(FS2_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS2_BLUE, LED_STATE_ON, 0);
				}
				else if(FS2_LED_state == 3)
				{
					SetLEDState(FS2_WHITE, LED_STATE_OFF, 0);
					SetLEDState(FS2_WHITE, LED_STATE_ON, 0);
				}

				MP100TestData.FS2_ClickResele++;
			}
			else if(msg->u64.val == key_pressed)
			{
				WorkState(4);

				WM_HWIN hItem = WM_GetDialogItem(hWin_MP100, ID_TEXT_4);
				TEXT_SetText(hItem, "IN L*10dB->OUT L, IN R*10dB->OUT R");

				MP100TestData.FS2_Click++;
			}
			else if(msg->u64.val == key_short_held)
			{
				MP100TestData.FS2_Long++;
			}
			else if(msg->u64.val == key_long_held)
			{
				MP100TestData.FS2_AllLong++;
			}		
		}
		else if(msg->u64.id == KEY_EXP_ID_L)
		{
			if(msg->u64.val == key_pressed_released)
			{
				MP100TestData.EXPKey_ClickResele++;
			}
			else if(msg->u64.val == key_pressed)
			{
				MP100TestData.EXPKey_Click++;
			}
			else if(msg->u64.val == key_short_held)
			{
				MP100TestData.EXPKey_Long++;
			}
			else if(msg->u64.val == key_long_held)
			{
				MP100TestData.EXPKey_AllLong++;
			}		
		}
		return 1;
	}
	else if(msg->u64.type == DOUBLE_KEY_TYPE)
	{
		if(msg->u64.id == DOUBLE_KEY_ID_FS1_FS2)
		{
			MP100TestData.DOUBLE_FS1_FS2++;
			SetBottonLineDouble(hWin_MP100, ID_BUTTON_1);
			SetBottonLineDouble(hWin_MP100, ID_BUTTON_2);

			if((MP100TestData.DOUBLE_FS1_FS2%2) == 1)
			{
				SetLEDState(FS1_WHITE, LED_STATE_ON, 0);
				SetLEDState(FS2_WHITE, LED_STATE_ON, 0);
			}
			else
			{
				SetLEDState(FS1_WHITE, LED_STATE_OFF, 0);
				SetLEDState(FS2_WHITE, LED_STATE_OFF, 0);
			}

			bankCun=0;

			WM_HWIN hItem;

			{
				hItem = WM_GetDialogItem(hWin_MP100, ID_BUTTON_TOUCH_CONFIG);
				BUTTON_SetText(hItem, "NewTouch");	

				BUTTON_SetTextColor(hItem, BUTTON_CI_UNPRESSED, GUI_RED);
			}
		}
		return 1;
	}
	else if(msg->u64.type == TOUCH_TYPE)
	{
		GUI_PID_STATE State;
		State.x = ((int)(msg->u64.time&0x0000ffff));
		State.y = 480-(int)(msg->u64.time>>16);
		State.Pressed = msg->u64.val;
		State.Layer = msg->u64.spec;

		GUI_TOUCH_StoreStateEx(&State);

		return 1;
	}
	else
	{
		return 0;
	}
}

static void enter_normal_working(void)
{
	extern uint16_t usb_midi_out_rd;

	usb_midi_out_rd = 0;
	WorkState(1);
	SetGlobalVol(GetADVal(ADC0_3));
	StateSele(NORMAL_WORKING_STATE);
}
