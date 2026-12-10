/*
 * 显示预设的效果链并处理效果模块及参数编辑。
 * Shows the preset effects chain and handles edits to effect modules and parameters.
 */

#include "preset_edit_screen.h"
#include "SWIPELIST.h"
#ifdef AMPERO_FLEX_CHAIN
#include "flexible_preset_screen.h"
#define ID_BUTTON_FREE (GUI_ID_USER + 0x40)
#endif

static uint8_t is_swipelist_slide = 0;
static uint8_t is_para_slide = 0;
static GUI_RECT list_rect;
static GUI_RECT para_rect;

extern GUI_CONST_STORAGE GUI_BITMAP bmfx1off;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx2off;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx3off;
extern GUI_CONST_STORAGE GUI_BITMAP bmampoff;
extern GUI_CONST_STORAGE GUI_BITMAP bmnroff;
extern GUI_CONST_STORAGE GUI_BITMAP bmcaboff;
extern GUI_CONST_STORAGE GUI_BITMAP bmeqoff;
extern GUI_CONST_STORAGE GUI_BITMAP bmdlyoff;
extern GUI_CONST_STORAGE GUI_BITMAP bmrvboff;
extern GUI_CONST_STORAGE GUI_BITMAP bmamp_on;
extern GUI_CONST_STORAGE GUI_BITMAP bmCAB_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmDLY_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmEQ_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx1_on;
extern GUI_CONST_STORAGE GUI_BITMAP bmfx2on;
extern GUI_CONST_STORAGE GUI_BITMAP bmFX3_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmNR_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmRVB_ON;
extern GUI_CONST_STORAGE GUI_BITMAP bmVOL;

extern GUI_CONST_STORAGE GUI_BITMAP bm_AMP;
extern GUI_CONST_STORAGE GUI_BITMAP bm_FX;
extern GUI_CONST_STORAGE GUI_BITMAP bm_CAB;
extern GUI_CONST_STORAGE GUI_BITMAP bm_DLY;
extern GUI_CONST_STORAGE GUI_BITMAP bm_EQ;
extern GUI_CONST_STORAGE GUI_BITMAP bm_RVB;
extern GUI_CONST_STORAGE GUI_BITMAP bm_NR;
extern GUI_CONST_STORAGE GUI_BITMAP bm_AMPON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_FX1ON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_FX2ON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_FX3ON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_CABON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_DLYON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_EQON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_RVBON;
extern GUI_CONST_STORAGE GUI_BITMAP bm_NRON;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume;
extern GUI_CONST_STORAGE GUI_BITMAP bmFXOFF;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_CN;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_JAPAN;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_HANGBANGZI;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_DE;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_FANTI;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_XBY;
extern GUI_CONST_STORAGE GUI_BITMAP bmTempo_Volume_RUSSIA;

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)
#define ID_BUTTON_2 (GUI_ID_USER + 0x03)
#define ID_BUTTON_3 (GUI_ID_USER + 0x04)
#define ID_BUTTON_4 (GUI_ID_USER + 0x05)
#define ID_BUTTON_5 (GUI_ID_USER + 0x06)
#define ID_BUTTON_6 (GUI_ID_USER + 0x07)
#define ID_BUTTON_7 (GUI_ID_USER + 0x08)
#define ID_BUTTON_8 (GUI_ID_USER + 0x09)
#define ID_BUTTON_9 (GUI_ID_USER + 0x0A)
#define ID_BUTTON_10 (GUI_ID_USER + 0x0B)
#define ID_BUTTON_11 (GUI_ID_USER + 0x0C)
#define ID_BUTTON_12 (GUI_ID_USER + 0x0D)
#define ID_BUTTON_13 (GUI_ID_USER + 0x0E)
#define ID_BUTTON_MOVE (GUI_ID_USER + 0x0F)

#define ID_TEXT_0 (GUI_ID_USER + 0x11)
#define ID_TEXT_1 (GUI_ID_USER + 0x12)
#define ID_TEXT_2 (GUI_ID_USER + 0x13)
#define ID_TEXT_3 (GUI_ID_USER + 0x14)
#define ID_TEXT_4 (GUI_ID_USER + 0x15)
#define ID_TEXT_5 (GUI_ID_USER + 0x16)
#define ID_TEXT_EXP_POS        (GUI_ID_USER + 0x2A)

#define ID_PROGBAR_0 (GUI_ID_USER + 0x21)
#define ID_PROGBAR_1 (GUI_ID_USER + 0x22)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x23)
#define ID_PROGBAR_EXP_POS     (GUI_ID_USER + 0x36)

#define ID_SWIPELIST_0 (GUI_ID_USER + 0x31)
#define ID_BUTTON_WARN (GUI_ID_USER + 0x33)
#define ID_TEXT_OVER (GUI_ID_USER + 0x34)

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

#define MODULE_TOUCH_NOT_CLICK   0
#define MODULE_TOUCH_CLICK       1
#define MODULE_TOUCH_MOVE        2

#define MODULE_NOT_MOVE          0
#define MODULE_ON_MOVING         1

#define MODULE_FX1 0
#define MODULE_FX2 1
#define MODULE_AMP 2

static const uint8_t *EDITICONDATA[9] = {"A", "B", "C", "D", "E", "F", "G", "H", "I"};

static int _DrawSkinFlex_EDIT2BTN(const WIDGET_ITEM_DRAW_INFO *pDrawItemInfo)
{
	char acBuffer[20];
	int x0, y0;
	GUI_RECT Rect;
	switch (pDrawItemInfo->Cmd)
	{
	case WIDGET_ITEM_DRAW_BACKGROUND:

		GUI_SetColor(SetUserColor(COLOR_BK));
		GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);

		break;
	case WIDGET_ITEM_DRAW_TEXT:
		x0 = pDrawItemInfo->x0 + (pDrawItemInfo->x1 - pDrawItemInfo->x0) / 2;
		y0 = pDrawItemInfo->y0 + (pDrawItemInfo->y1 - pDrawItemInfo->y0) / 2;

		GUI_SetColor(SetUserColor(COLOR_BTN1_LINE));
		GUI_AA_FillCircle(x0, y0, 33);
		GUI_SetColor(SetUserColor(COLOR_BTN1_UNPRESSED));
		GUI_AA_FillCircle(x0, y0, 31);

		BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
		GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
		GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
		GUI_SetTextMode(GUI_TM_TRANS);
		Rect.x0 = pDrawItemInfo->x0;
		Rect.y0 = pDrawItemInfo->y0 - 6;
		Rect.x1 = pDrawItemInfo->x1;
		Rect.y1 = pDrawItemInfo->y1;
		GUI_DispStringInRect(acBuffer, &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		break;
	default:
		return BUTTON_DrawSkinFlex(pDrawItemInfo);
	}
	return 0;
}

static int _DrawSkinFlex_EDIT3BTN(const WIDGET_ITEM_DRAW_INFO *pDrawItemInfo) {
    char acBuffer[20];
    GUI_RECT Rect;
    int BorderWidth = 2;

    switch (pDrawItemInfo->Cmd) {
        case WIDGET_ITEM_DRAW_BACKGROUND:
            GUI_SetColor(SetUserColor(COLOR_BTN1_PRESSED));
            GUI_FillRect(
                pDrawItemInfo->x0, 
                pDrawItemInfo->y0, 
                pDrawItemInfo->x1, 
                pDrawItemInfo->y1
            );

            GUI_SetColor(SetUserColor(COLOR_TEXT_BK2));
            GUI_FillRect(
                pDrawItemInfo->x0 + BorderWidth, 
                pDrawItemInfo->y0 + BorderWidth, 
                pDrawItemInfo->x1 - BorderWidth, 
                pDrawItemInfo->y1 - BorderWidth
            );
            break;

        case WIDGET_ITEM_DRAW_TEXT:
            BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
            GUI_SetColor(SetUserColor(COLOR_BTN1_PRESSED));
            GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
            GUI_SetTextMode(GUI_TM_TRANS);

            Rect.x0 = pDrawItemInfo->x0 + BorderWidth;
            Rect.y0 = pDrawItemInfo->y0 + BorderWidth;
            Rect.x1 = pDrawItemInfo->x1 - BorderWidth;
            Rect.y1 = pDrawItemInfo->y1 - BorderWidth;
            GUI_DispStringInRect(acBuffer, &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
            break;

        default:
            return BUTTON_DrawSkinFlex(pDrawItemInfo);
    }
    return 0;
}

GUI_CONST_STORAGE GUI_BITMAP *BmpalgorON[] =
{
	&bmfx1_on, &bmfx2on, &bmamp_on, &bmNR_ON, &bmCAB_ON, &bmEQ_ON, &bmFX3_ON, &bmDLY_ON, &bmRVB_ON
};
GUI_CONST_STORAGE GUI_BITMAP *BmpalgorOFF[] =
{
	&bmfx1off, &bmfx2off, &bmampoff, &bmnroff, &bmcaboff, &bmeqoff, &bmfx3off, &bmdlyoff, &bmrvboff
};
GUI_CONST_STORAGE GUI_BITMAP *bmpalgorON[] =
{
	&bm_FX1ON, &bm_FX2ON, &bm_AMPON, &bm_NRON, &bm_CABON, &bm_EQON, &bm_FX3ON, &bm_DLYON, &bm_RVBON
};
GUI_CONST_STORAGE GUI_BITMAP *Bmpalgor[] =
{
	&bm_FX, &bm_FX, &bm_AMP, &bm_NR, &bm_CAB, &bm_EQ, &bm_FX, &bm_DLY, &bm_RVB
};

uint16_t algorCun[] =
{
	FX1_ALGOR_AMOUNT, FX2_DRV_ALGOR_AMOUNT, AMP_ALGOR_AMOUNT, NR_ALGOR_AMOUNT,
	IR_CAB_ALGOR_AMOUNT, EQ_ALGOR_AMOUNT, FX3_MOD_ALGOR_AMOUNT, DLY_ALGOR_AMOUNT,
	REVB_ALGOR_AMOUNT, DRUM_ALGOR_AMOUNT, LOOP_ALGOR_AMOUNT, Tuner_ALGOR_AMOUNT
};

char *Type[] = {"FX1", "FX2", "AMP", "NR", "CAB", "EQ", "FX3", "DLY", "RVB"};
static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = 
{
	{WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x64, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_0, 20, 0, 146, 80, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_1, 633, 0, 146, 80, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_2, 24, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_3, 177, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_4, 330, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_5, 483, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_6, 636, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_7, 24, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_8, 177, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_9, 330, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_10, 483, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_11, 636, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_12, 26, 375, 240, 90, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_13, 306, 387, 188, 70, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_MOVE, 24,  92,  140, 122, 0, 0x0,  0 },

#ifdef AMPERO_FLEX_CHAIN
	{TEXT_CreateIndirect, "", ID_TEXT_0, 167, 8, 297, 80, 0, 0x64, 0},
	{BUTTON_CreateIndirect, "Free chain", ID_BUTTON_FREE, 466, 8, 165, 64, 0, 0, 0},
#else
	{TEXT_CreateIndirect, "", ID_TEXT_0, 167, 8, 465, 80, 0, 0x64, 0},
#endif
	{TEXT_CreateIndirect, " ", ID_TEXT_1, 545, 371, 220, 34, 0, 0x64, 0},
	{TEXT_CreateIndirect, " ", ID_TEXT_2, 550, 414, 220, 50, 0, 0x0, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_3, 35, 371, 220, 34, 0, 0x0, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_EXP_POS, 290, 371, 220, 34, 0, 0x0,  0 },

	{PROGBAR_CreateIndirect, "", ID_PROGBAR_0, 35, 414, 220, 50, 0, 0x0, 0},
	{ PROGBAR_CreateIndirect, "",ID_PROGBAR_EXP_POS,290, 414, 220, 50, 0, 0x0, 0 },
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_1, 545, 414, 220, 50, 0, 0x0, 0},
};
static const GUI_WIDGET_CREATE_INFO _aDialogCreate1[] =
{
	{WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x64, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_0, 20, 0, 146, 80, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_1, 633, 0, 146, 80, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_2, 157, 283, 188, 80, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_3, 37, 175, 104, 104, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_4, 675, 175, 104, 104, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_5, 11, 369, 86, 106, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_6, 703, 369, 86, 106, 0, 0x0, 0},

	{TEXT_CreateIndirect, "", ID_TEXT_0, 167, 8, 465, 80, 0, 0x64, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_1, 392, 93, 282, 32, 0, 0x64, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_2, 98, 370, 200, 50, 0, 0x64, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_3, 300, 370, 200, 50, 0, 0x64, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_4, 512, 370, 180, 50, 0, 0x64, 0},
	{TEXT_CreateIndirect, "", ID_TEXT_5, 218, 101, 64, 30, 0, 0x64, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_0, 109, 420, 180, 50, 0, 0x0, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_1, 310, 420, 180, 50, 0, 0x0, 0},
	{PROGBAR_CreateIndirect, "", ID_PROGBAR_2, 512, 420, 180, 50, 0, 0x0, 0},

	{SWIPELIST_CreateIndirect, "", ID_SWIPELIST_0, 362, 128, 270, 233, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_WARN, 250, 120, 300, 60, 0, 0x0, 0 },
	{TEXT_CreateIndirect, "Text", ID_TEXT_OVER, 250, 180, 300, 80, 0, 0x0, 0 },
};
static const GUI_WIDGET_CREATE_INFO _aDialogCreate2[] = 
{
	{WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x64, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_0, 20, 0, 146, 80, 0, 0x0, 0},

	{BUTTON_CreateIndirect, "", ID_BUTTON_2, 24, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_3, 177, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_4, 330, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_5, 483, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_6, 636, 92, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_7, 24, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_8, 177, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_9, 330, 232, 140, 122, 0, 0x0, 0},
	{BUTTON_CreateIndirect, "", ID_BUTTON_10, 483, 232, 140, 122, 0, 0x0, 0},

	{TEXT_CreateIndirect, "", ID_TEXT_0, 167, 8, 465, 80, 0, 0x64, 0},
};

static const uint16_t EditFocusXY[13][4] =
{
	{21, 89, 166, 216},
	{174, 89, 319, 216},
	{327, 89, 472, 216},
	{480, 89, 625, 216},
	{633, 89, 778, 216},
	{21, 229, 166, 356},
	{174, 229, 319, 356},
	{327, 229, 472, 356},
	{480, 229, 625, 356},
	{633, 229, 778, 356},
	{22,  420-54, 22 +246, 420+50},
	{277, 420-54, 277+246, 420+50},
	{532, 420-54, 532+246, 420+50}
};
static const uint16_t EditSecondFocusXY[4][4] =
{
	{352, 84, 643, 363},
	{103, 368, 103 + 192, 476},
	{304, 368, 304 + 192, 476},
	{505, 368, 505 + 192, 476},
};
static const uint16_t EditFocusRectXY[6][4] =
{
	{22,  420 - 54, 22  + 246, 420 + 50},
	{277, 420 - 54, 277 + 246, 420 + 50},
	{532, 420 - 54, 532 + 246, 420 + 50},
	{103, 368, 103 + 192, 476},
	{304, 368, 304 + 192, 476},
	{505, 368, 505 + 192, 476},
};
static const uint16_t EditFocusRectXY_mapped[6][4] =
{
	{66, 420 - 50, 20 + 246, 420 + 50},
	{277, 420 - 50, 277 + 246, 420 + 50},
	{532, 420 - 50, 722, 420 + 50},
	{103, 368, 103 + 192, 476},
	{304, 368, 304 + 192, 476},
	{505, 368, 505 + 192, 476},
};

static const uint16_t EditMoveButtonXY[10][4]=
{
	{31,  99,     156,     206   },
	{184, 99,     309,     206   },
	{317, 99,     462,     206   },
	{490, 99,     615,     206   },
	{643, 99,     768,     206   },	
	{31,  239,    156,     346   },
	{184, 239,    309,     346   },
	{337, 239,    462,     346   },
	{490, 239,    615,     346   },
};

static const uint16_t EditStaticRectXY[4] = {157, 85, 344, 274};
static const uint16_t EditStaticLineXY[4] = {354, 126, 641, 126};

uint16_t ButtonID[] = 
{
	ID_BUTTON_2,
	ID_BUTTON_3,
	ID_BUTTON_4,
	ID_BUTTON_5,
	ID_BUTTON_6,
	ID_BUTTON_7,
	ID_BUTTON_8,
	ID_BUTTON_9,
	ID_BUTTON_10,
};

void Button_ONOFF(WM_HWIN hItem, uint16_t OFFON)
{
	if (OFFON == 0)
	{
		hItem = WM_GetDialogItem(hItem, ID_BUTTON_12);
		BUTTON_SetText(hItem, "0");
	}
	else if (OFFON == 1)
	{
		hItem = WM_GetDialogItem(hItem, ID_BUTTON_12);
		BUTTON_SetText(hItem, "1");
	}
}

WM_HWIN hWinEditWork;
WM_HWIN hWinEditWork1;
WM_HWIN hWinEditWork2;
uint8_t EditState = 0;
uint32_t Edit_BackState = EDAT_WORK_STATE;
uint16_t AlgorProcessSequence[9];
uint16_t AlgorProcessSequence_pre[9];
static uint8_t EditMainFocusIndex = 2;
static uint8_t EditMainFocusIndex_pre = 0;
uint8_t AlgorProcessSequenceChangeId = 0;
uint8_t AlgorEditId = 0;
uint8_t AlgorEditId_pre = 0;
uint8_t EditRedrawFlag = 0;

uint16_t WarnDisplayCnt = 0;

uint16_t DClickTime = 0;
uint16_t DClickOverTime_cnt = 0;
uint8_t DClickButtonId = 0xff;

uint16_t x_TouchFirstTemp = 0;
uint16_t y_TouchFirstTemp = 0;
uint8_t ModuleTouchstatus = 0;
uint8_t ModuleTouchMoveFlag = 0xff;
int AlgOFFON[9];
GUI_PID_STATE EDAT_State;

uint16_t AlgorProcessSequenceTemp[9];
uint16_t AlgorProcessSequenceTemp_pre[9];
uint8_t Edit2OutFlag = 0;
uint8_t AlgParaPage = 0;
uint8_t AlgParaPage_pre = 0;
uint8_t EditSecondRedrawFlag = 3;

uint8_t EditFocusReflashCnt = 0;

uint16_t EditDataChangeCnt = 0;
uint8_t EditAddSubFlag = 0;
uint16_t EditSpeed = SPEED_TRIGGER;
uint16_t EditAddSubCnt = 0;
TouchClickMessage Edat_touchClickMsg;
GUI_PID_STATE EDAT_State;

static int _DrawSkinFlex_EDITICONBTN(const WIDGET_ITEM_DRAW_INFO *pDrawItemInfo)
{
	char acBuffer[20];
	GUI_RECT Rect;
	int Color_ONBK[9] = {0x004e4e7e, 0x00756340, 0x00584333, 0x00494949, 0x00485863, 
						 0x0060613f, 0x00546b4e, 0x004a3c5c, 0x00354c4b};
	int Color_ONLINE[9] = {0x007f7fe8, 0x00e8c47f, 0x00ec9c61, 0x00e4e4e4,
						   0x007fbde8, 0x00e4e87f, 0x0096e87f, 0x00b789ef, 0x005bcac5};
	int Color_OFFBK = 0x002a2826;
	int Color_OFFLINE = 0x00716758;
	switch (pDrawItemInfo->Cmd)
	{
	case WIDGET_ITEM_DRAW_BACKGROUND:
		break;
	case WIDGET_ITEM_DRAW_TEXT:
		BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
		if (acBuffer[0] == 0x30)
		{
			GUI_SetColor(Color_OFFBK);
			GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
			GUI_SetColor(Color_OFFLINE);
			GUI_DrawRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
			Rect.x0 = pDrawItemInfo->x0;
			Rect.y0 = pDrawItemInfo->y0;
			Rect.x1 = pDrawItemInfo->x1;
			Rect.y1 = pDrawItemInfo->y1;
			GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
			GUI_SetFont(&GUI_FontHotone_Ampero_Icon144);
			GUI_SetTextMode(GUI_TM_TRANS);
			GUI_DispStringInRect(&acBuffer[1], &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}
		else if (acBuffer[0] == 0x31)
		{
			GUI_SetColor(Color_ONBK[(acBuffer[1] - 'A')]);
			GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
			GUI_SetColor(Color_ONLINE[(acBuffer[1] - 'A')]);
			GUI_DrawRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
			Rect.x0 = pDrawItemInfo->x0;
			Rect.y0 = pDrawItemInfo->y0;
			Rect.x1 = pDrawItemInfo->x1;
			Rect.y1 = pDrawItemInfo->y1;
			GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
			GUI_SetFont(&GUI_FontHotone_Ampero_Icon144);
			GUI_SetTextMode(GUI_TM_TRANS);
			GUI_DispStringInRect(&acBuffer[1], &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}
		break;
	default:
		return BUTTON_DrawSkinFlex(pDrawItemInfo);
	}
	return 0;
}

static int _DrawSkinFlex_EDITONOFF1BTN(const WIDGET_ITEM_DRAW_INFO *pDrawItemInfo)
{
	char acBuffer[20];
	GUI_RECT Rect;
	int x0, y0;
	switch (pDrawItemInfo->Cmd)
	{
	case WIDGET_ITEM_DRAW_BACKGROUND:
		BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));

		GUI_SetColor(SetUserColor(COLOR_BK));
		GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);
		break;
	case WIDGET_ITEM_DRAW_TEXT:
		x0 = pDrawItemInfo->x0 + (pDrawItemInfo->x1 - pDrawItemInfo->x0) / 2 - 34;
		y0 = pDrawItemInfo->y0 + (pDrawItemInfo->y1 - pDrawItemInfo->y0) / 2;
		BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
		if (acBuffer[0] == 0x30)
		{
			GUI_SetColor(SetUserColor(COLOR_TEXT_DARK));
			GUI_SetFont(&GUI_FontHotone_Ampero_Edit1_Switch);
			GUI_SetTextMode(GUI_TM_TRANS);
			Rect.x0 = x0 - 26;
			Rect.y0 = y0 - 30;
			Rect.x1 = x0 + 26;
			Rect.y1 = y0 + 30;
			GUI_DispStringInRect("8", &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
			GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
			GUI_SetTextMode(GUI_TM_TRANS);
			Rect.x0 = pDrawItemInfo->x0 + 50;
			Rect.y0 = pDrawItemInfo->y0;
			Rect.x1 = pDrawItemInfo->x1;
			Rect.y1 = pDrawItemInfo->y1;
			GUI_DispStringInRect(LoadString(STATIC_STR_OFF), &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}
		else if (acBuffer[0] == 0x31)
		{
			GUI_SetColor(SetUserColor(COLOR_BTN2_UNPRESSED));
			GUI_AA_FillCircle(x0, y0, 24);
			GUI_SetColor(SetUserColor(COLOR_BTN1_LINE));
			GUI_SetFont(&GUI_FontHotone_Ampero_Edit1_Switch);
			GUI_SetTextMode(GUI_TM_TRANS);
			Rect.x0 = x0 - 26;
			Rect.y0 = y0 - 30;
			Rect.x1 = x0 + 26;
			Rect.y1 = y0 + 30;
			GUI_DispStringInRect("8", &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
			GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
			GUI_SetTextMode(GUI_TM_TRANS);
			Rect.x0 = pDrawItemInfo->x0 + 50;
			Rect.y0 = pDrawItemInfo->y0;
			Rect.x1 = pDrawItemInfo->x1;
			Rect.y1 = pDrawItemInfo->y1;
			GUI_DispStringInRect(LoadString(STATIC_STR_ON), &Rect, GUI_TA_HCENTER | GUI_TA_VCENTER);
		}
		break;
	default:
		return BUTTON_DrawSkinFlex(pDrawItemInfo);
	}
	return 0;
}

static void EditFocusFunc(uint8_t  index,uint8_t state)
{
	WM_HWIN hItem;
	uint8_t i = 0;
	if((index > 1))
	{
		hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_2);
		WM_SetFocus(hItem);
	}
	for(i = 0;i<15;i++)
	{
		if(i == index)
		{
			if(index <= 1)
			{
				hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_0 + index);
				WM_SetFocus(hItem);
			}
			else
			{
				if(state == 0)
				{
					GUI_SetColor(SetUserColor(COLOR_FOCUS_LINE));	
				}
				else if (state == 1)
				{
					GUI_SetColor(SetUserColor(COLOR_SEL_LINE));
				}
				else
				{
					GUI_SetColor(SetUserColor(COLOR_BK));
				}

				if((i > 1)&&(i <= 11))
				{
					GUI_DrawRect(EditFocusXY[i-2][0], EditFocusXY[i-2][1], EditFocusXY[i-2][2], EditFocusXY[i-2][3]);
					GUI_DrawRect(EditFocusXY[i-2][0]-1, EditFocusXY[i-2][1]-1, EditFocusXY[i-2][2]+1, EditFocusXY[i-2][3]+1);
				}
				else if((i >= 12)&&(i <= 14))
				{
					if (ModuleTouchMoveFlag == MODULE_ON_MOVING)
					{
						GUI_SetColor(SetUserColor(COLOR_BK));	
					}
					else
					{
						GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
					}
					GUI_DrawRoundedRect(EditFocusXY[i-2][0], EditFocusXY[i-2][1], EditFocusXY[i-2][2], EditFocusXY[i-2][3],3);
				}
			}
		}
		else
		{
			if((i > 1)&&(i <= 11))
			{
				GUI_SetColor(SetUserColor(COLOR_BK));	
				GUI_DrawRect(EditFocusXY[i-2][0], EditFocusXY[i-2][1], EditFocusXY[i-2][2], EditFocusXY[i-2][3]);
				GUI_DrawRect(EditFocusXY[i-2][0]-1, EditFocusXY[i-2][1]-1, EditFocusXY[i-2][2]+1, EditFocusXY[i-2][3]+1);
			}
			else if((i >= 12)&&(i <= 14))
			{
				if (ModuleTouchMoveFlag == MODULE_ON_MOVING)
				{
					GUI_SetColor(SetUserColor(COLOR_BK));	
				}
				else
				{
					GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
				}

				if ((i == 13) && (index < 11))
				{
					GUI_SetColor(SetUserColor(COLOR_BK));
					GUI_DrawRoundedRect(EditFocusXY[i-2][0], EditFocusXY[i-2][1], EditFocusXY[i-2][2], EditFocusXY[i-2][3],3);
				}
				else
				{
					GUI_DrawRoundedRect(EditFocusXY[i-2][0], EditFocusXY[i-2][1], EditFocusXY[i-2][2], EditFocusXY[i-2][3],3);
				}
			}
		}
	}
}

static void Edit2FocusFunc(uint8_t index)
{
	uint8_t i = 0;
	for (i = 0; i < 9; i++)
	{
		if (i == index)
		{
			GUI_SetColor(SetUserColor(COLOR_SELEFFECT_LINE));
		}
		else
		{
			GUI_SetColor(SetUserColor(COLOR_BK));
		}
		GUI_DrawRect(EditFocusXY[i][0], EditFocusXY[i][1], EditFocusXY[i][2], EditFocusXY[i][3]);
		GUI_DrawRect(EditFocusXY[i][0] - 1, EditFocusXY[i][1] - 1, EditFocusXY[i][2] + 1, EditFocusXY[i][3] + 1);
	}
}

uint32_t Editfirst_pressed_time;
uint32_t Editfirst_unpressed_time;

static uint8_t EditTouchUserFunc(const GUI_PID_STATE *pState)
{
	uint8_t i;
	uint32_t Time = GetSysTime();
	WM_HWIN hWinNow;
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
			if((pState->x>=EditFocusRectXY[i+EditState*3][0])
				&&(pState->x<=EditFocusRectXY[i+EditState*3][2])
				&&(pState->y>=EditFocusRectXY[i+EditState*3][1])
				&&(pState->y<=EditFocusRectXY[i+EditState*3][3]))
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
					Editfirst_pressed_time = GetSysTime();
				}
			}
			else if (konb_state == 1)
			{
				if (pState->Pressed == 1)
				{
					if ((x_temp + Filter_data) < pState->x)
					{
						konb_state = 4;
					}
					else if ((x_temp - Filter_data) > (pState->x))
					{
						konb_state = 4;
					}
					else if ((Time - Editfirst_pressed_time) == LONGTAPTIME)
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
					if ((Time - Editfirst_pressed_time) < SHORTTAPTIME)
					{
						Editfirst_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if ((Time - Editfirst_pressed_time) > LONGTAPTIME)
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
				Editfirst_pressed_time = GetSysTime();
			}
			else
			{
				konb_state = 0;
			}
		}
		if (send_msg != 0xff)
		{
			if((pState->x>=EditFocusRectXY_mapped[konb_id+EditState*3][0])
				&&(pState->x<=EditFocusRectXY_mapped[konb_id+EditState*3][2]))
			{
				TouchUserMsg.Data.v = (pState->x - EditFocusRectXY_mapped[konb_id + EditState * 3][0]) * 100 / (EditFocusRectXY_mapped[konb_id + EditState * 3][2] - EditFocusRectXY_mapped[konb_id + EditState * 3][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if ((pState->x < EditFocusRectXY_mapped[konb_id + EditState * 3][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if ((pState->x > EditFocusRectXY_mapped[konb_id + EditState * 3][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_1 + send_msg + konb_id * 4;
			hWinNow = WM_GetActiveWindow();
			if (hWinNow == hWinEditWork)
			{
				WM_SendMessage(hWinEditWork, &TouchUserMsg);
			}
			else if (hWinNow == hWinEditWork1)
			{
				WM_SendMessage(hWinEditWork1, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;

	return 0;
}

uint16_t GetBtn_AlgNum(uint8_t focusindex, uint8_t flag)
{
	uint16_t alg_num = 0;
	uint16_t alg_btn_num;
	if (focusindex < 2)
	{
		alg_btn_num = 0;
	}
	else if (focusindex > 10)
	{
		alg_btn_num = 8;
	}
	else
	{
		alg_btn_num = focusindex - 2;
	}
	for (int i = 0; i < 9; i++)
	{
		if (flag == 1)
		{
			if (AlgorProcessSequence[i] == alg_btn_num)
			{
				alg_num = i;
				break;
			}
		}
		else
		{
			if (AlgorProcessSequence_pre[i] == alg_btn_num)
			{
				alg_num = i;
				break;
			}
		}
	}
	return alg_num;
}

uint16_t GetAlg_BtnNum(uint8_t algindex, uint8_t flag)
{
	if (flag == 1)
	{
		return AlgorProcessSequence[algindex] + 2;
	}
	else
	{
		return AlgorProcessSequence_pre[algindex] + 2;
	}
}

static void _cbDialog(WM_MESSAGE *pMsg);
static void _cbDialog1(WM_MESSAGE *pMsg);
static void _cbDialog2(WM_MESSAGE *pMsg);

static WM_HWIN CreateEdatWorkWindow(void)
{
	para_rect.x0 = EditFocusRectXY[0][0];
	para_rect.y0 = EditFocusRectXY[0][1];
	para_rect.x1 = EditFocusRectXY[2][2];
	para_rect.y1 = EditFocusRectXY[2][3];

	EditState = 0;
	EditRedrawFlag = 1;
	EditFocusReflashCnt = 0;
	GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
	GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence_pre);
	EditMainFocusIndex = GetAlg_BtnNum(AlgorEditId, 1);
	hWinEditWork = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	return hWinEditWork;
}

static WM_HWIN CreateEdatWork1Window(void)
{
	para_rect.x0 = EditFocusRectXY[3][0];
	para_rect.y0 = EditFocusRectXY[3][1];
	para_rect.x1 = EditFocusRectXY[5][2];
	para_rect.y1 = EditFocusRectXY[5][3];

	EditState = 1;
	AlgParaPage = 0;
	EditFocusReflashCnt = 0;
	EditSecondRedrawFlag = 3;
	AlgorEditId_pre = AlgorEditId;
	hWinEditWork1 = GUI_CreateDialogBox(_aDialogCreate1, GUI_COUNTOF(_aDialogCreate1), _cbDialog1, WM_HBKWIN, 0, 0);
	return hWinEditWork1;
}

static WM_HWIN CreateEdatWork2Window(void)
{
	EditState = 2;
	EditFocusReflashCnt = 0;
	GetAlgorProcessSequence((uint8_t *)AlgorProcessSequenceTemp);
	GetAlgorProcessSequence((uint8_t *)AlgorProcessSequenceTemp_pre);
	AlgorEditId = GetBtn_AlgNum(AlgorProcessSequenceChangeId + 2, 1);
	hWinEditWork2 = GUI_CreateDialogBox(_aDialogCreate2, GUI_COUNTOF(_aDialogCreate2), _cbDialog2, WM_HBKWIN, 0, 0);
	return hWinEditWork2;
}

void EditDataChangeFunc(uint8_t DataIndex, uint8_t Flag)
{
	uint16_t Algor;
	uint16_t OFFON;
	uint16_t para = 0;
	uint32_t MaxVal = 0;
	uint32_t MinVal = 0;
	uint16_t para_pre;
	switch (DataIndex)
	{
	case 0:
		MinVal = 40;
		MaxVal = 250;
		GetTapTemmpoVal(&para);
		para_pre = para;
		para = (uint16_t)((float)(60000.f / para) + 0.5f);
		break;
	case 2:
		if (EditMainFocusIndex >= 11)
		{
			MinVal = 0;
			MaxVal = 99;
			GetPatchVol(&para);
			para_pre = para;
			para = (uint16_t)((float)para * 99 / 255 + 0.5f);
		}
		else if ((EditMainFocusIndex >= 0) && (EditMainFocusIndex < 11))
		{
            uint8_t currentModule = GetBtn_AlgNum(EditMainFocusIndex, 1);
			GetAlgor(currentModule, &Algor, &OFFON);
			MinVal = 0;
			MaxVal = (algorCun[currentModule] - 1);
			para = Algor;
			para_pre = para;
            if (Flag == 2 && para < MaxVal)
            {
                uint8_t is_fx_amp_module = (currentModule == MODULE_FX1 || 
                                          currentModule == MODULE_FX2 || 
                                          currentModule == MODULE_AMP);
                if (is_fx_amp_module && (para + 1) >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
                {
                    uint8_t other_has_high_algor = 0;
                    for (int i = 0; i < 3; i++)
                    {
                        if (i == currentModule) continue;
                        uint16_t other_algor;
                        uint16_t other_onoff;
                        GetAlgor(i, &other_algor, &other_onoff);
                        if (other_algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
                        {
                            other_has_high_algor = 1;
                            break;
                        }
                    }
                    if (other_has_high_algor)
                    {
                        Flag = 0;
                    }
                }
            }
		}
		break;

	default:
		break;
	}
	if (Flag == 1)
	{
		if (para > MinVal)
		{
			para--;
		}
	}
	else if (Flag == 2)
	{
		if (para < MaxVal)
		{
			para++;
		}
	}
	if (DataIndex == 0)
	{
		para = (uint16_t)((float)(60000.f / para) + 0.5f);
		if (para_pre != para)
			SetTapTemmpoVal(para);
	}
	else if (DataIndex == 2)
	{
		if (EditMainFocusIndex >= 11)
		{
			para = (uint16_t)((float)(para)*255 / 99);
			if (para_pre != para)
				SetPatchVol(para);
		}
		else if ((EditMainFocusIndex >= 0) && (EditMainFocusIndex < 11))
		{
            uint8_t currentModule = GetBtn_AlgNum(EditMainFocusIndex, 1); 
			if (para_pre != para)
            {
                uint8_t is_fx_amp_module = (currentModule == MODULE_FX1 || 
                                          currentModule == MODULE_FX2 || 
                                          currentModule == MODULE_AMP);

                if (is_fx_amp_module && para >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
                {
                    uint8_t other_has_high_algor = 0;

                    for (int i = 0; i < 3; i++)
                    {
                        if (i == currentModule) continue;

                        uint16_t other_algor;
                        uint16_t other_onoff;
                        GetAlgor(i, &other_algor, &other_onoff);

                        if (other_algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
                        {
                            other_has_high_algor = 1;
                            break;
                        }
                    }
                    if (other_has_high_algor)
                    {
                        return;
                    }
                }
                SetAlgor(currentModule, para, OFFON);
            }
		}
	}
}

static void _cbDialog(WM_MESSAGE *pMsg)
{
	WM_HWIN hItem;
	int NCode;
	int Id;
	char str[80];
	uint16_t Algor;
	uint16_t OFFON;
	uint16_t Vol;
	uint16_t expPosition;
	uint16_t TepTempoTime;
	uint16_t language;
	uint8_t FocusIndex = 0xff;
	const uint8_t *str_p;

	switch (pMsg->MsgId)
	{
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
		BUTTON_SetText(hItem, LoadString(STATIC_STR_SAVE));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

#ifdef AMPERO_FLEX_CHAIN
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_FREE);
		BUTTON_SetFont(hItem, GUI_FONT_24_ASCII);
		FlexScreenStyleButton(hItem);
#endif

		GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
		for (int i = 0; i < 9; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ButtonID[AlgorProcessSequence[i]]);
			BUTTON_SetSkin(hItem, _DrawSkinFlex_EDITICONBTN);
			GetAlgor(i, &Algor, &OFFON);
			AlgOFFON[i] = OFFON;
			if (OFFON == 1)
			{
				strcpy(str, "1");
			}
			else if (OFFON == 0)
			{
				strcpy(str, "0");
			}
			strcat(str, EDITICONDATA[i]);
			BUTTON_SetText(hItem, str);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_MOVE);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_EDITICONBTN);
		strcat(str, (char *)EDITICONDATA[0]);	
		BUTTON_SetText(hItem, str);
		WM_HideWindow(hItem);

		Getlanguagetype(&language);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_11);
		if (GetCurrentLanguageNum() == 1)
		{
			language = 1;
		}
		switch (language)
		{
		case 0:
		case 5:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume);
			break;
		case 1:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_CN);
			break;
		case 2:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_FANTI);
			break;
		case 3:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_XBY);
			break;
		case 4:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_DE);
			break;
		case 6:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_JAPAN);
			break;
		case 7:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_HANGBANGZI);
			break;
		case 8:
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmTempo_Volume_RUSSIA);
			break;
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_13);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_MAIN_EDIT));

		GetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), &Algor, &OFFON);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_12);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_EDITONOFF1BTN);
		hItem = pMsg->hWin;
		Button_ONOFF(hItem, OFFON);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_1);
		WM_HideWindow(hItem);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_EXP_POS);
		PROGBAR_SetMinMax(hItem, 0, 1); 
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
		strcat(str, ": ");
		strcat(str, (char *)LoadPresetNumString(GetBankNum()));
		strcat(str, "\n");
		strcat(str, (char *)GetBankName(GetBankNum()));

		TEXT_SetText(hItem, str);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetText(hItem, LoadString(STATIC_STR_EFFECT_TYPE));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		str_p = GetAlgorName(GetBtn_AlgNum(EditMainFocusIndex, 1), Algor);
		TEXT_SetText(hItem, (const char *)str_p);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_3);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem, LoadString(STATIC_STR_TAPTMEPO));
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_EXP_POS);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem,  LoadString(STATIC_STR_EXP_POS));
		WM_HideWindow(hItem);

		break;
	case WM_TIMER:

		break;

	case WM_PAINT:
		EditFocusFunc(EditMainFocusIndex, 0);
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id)
		{
#ifdef AMPERO_FLEX_CHAIN
		case ID_BUTTON_FREE:
			if (NCode == WM_NOTIFICATION_RELEASED)
				FlexScreenOpen();
			break;
#endif
		case ID_BUTTON_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				Edit_BackState = NORMAL_WORKING_STATE;
				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				Edit_BackState = SAVE_WORK_STATE;
				break;
			}
			break;
		case ID_BUTTON_2:
		case ID_BUTTON_3:
		case ID_BUTTON_4:
		case ID_BUTTON_5:
		case ID_BUTTON_6:
		case ID_BUTTON_7:
		case ID_BUTTON_8:
		case ID_BUTTON_9:
		case ID_BUTTON_10:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
				{
					EditMainFocusIndex = 2+(Id-ID_BUTTON_2);
					ModuleTouchstatus = MODULE_TOUCH_CLICK;
				}
				break;
			case WM_NOTIFICATION_RELEASED:

				DClickTime++;
				ModuleTouchMoveFlag = MODULE_NOT_MOVE;
				ModuleTouchstatus = MODULE_TOUCH_NOT_CLICK;
				if ((EditMainFocusIndex - 2) != DClickButtonId)
				{
					DClickTime = 1;
					DClickButtonId = EditMainFocusIndex - 2;
				}

				if ((DClickTime%2==0))
				{
					DClickTime = 0;
					AlgorProcessSequenceChangeId = DClickButtonId;
					GUI_EndDialog(hWinEditWork, 0);
					CreateEdatWork2Window();
				}
				break;
			}
			break;
			case ID_BUTTON_MOVE:
				switch (NCode)
				{
					case WM_NOTIFICATION_CLICKED:
						break;
					case WM_NOTIFICATION_RELEASED:
						ModuleTouchMoveFlag = MODULE_NOT_MOVE;
						ModuleTouchstatus = MODULE_TOUCH_NOT_CLICK;
						break;
				} 
			break;	
		case ID_BUTTON_11:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
				{
					EditMainFocusIndex = 11;
				}
			case WM_NOTIFICATION_RELEASED:
				break;
			}

			break;
		case ID_BUTTON_12:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
				{
				}
				break;
			case WM_NOTIFICATION_RELEASED:
				GetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), &Algor, &OFFON);
				SetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), Algor, !OFFON);
				GetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), &Algor, &OFFON);
				break;
			}

			break;
		case ID_BUTTON_13:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
				{
				}
				break;
			case WM_NOTIFICATION_RELEASED:
				AlgorEditId = GetBtn_AlgNum(EditMainFocusIndex, 1);
				GUI_EndDialog(hWinEditWork, 0);
				CreateEdatWork1Window();
				break;
			}
			break;
		}
		break;

	case MY_MESSAGE_1:
	case MY_MESSAGE_5:
	case MY_MESSAGE_9:
		if ((EditMainFocusIndex >= 0) && (EditMainFocusIndex < 11))
		{
			if (pMsg->MsgId == MY_MESSAGE_9)
			{
				FocusIndex = 2;
				Edat_touchClickMsg.leftPointX = 550;
			}
		}
		else if ((EditMainFocusIndex >= 11))
		{
			Edat_touchClickMsg.curPlaceX = EDAT_State.x;
			Edat_touchClickMsg.touchLength = 220;
			if (pMsg->MsgId == MY_MESSAGE_1)
			{
				FocusIndex = 0;
				Edat_touchClickMsg.leftPointX = 37;
			}
			else if (pMsg->MsgId == MY_MESSAGE_5)
			{
				FocusIndex = 1;
				GetVolEXPPositon(&expPosition);
                if(expPosition == 0)
                {
                    SetVolEXPPositon(1);
				}
                else
                {
                    SetVolEXPPositon(0);
                }
			}
			else if (pMsg->MsgId == MY_MESSAGE_9)
			{
				FocusIndex = 2;
				Edat_touchClickMsg.leftPointX = 550;
			}
		}

		Edat_touchClickMsg.curPlaceX = EDAT_State.x;
		Edat_touchClickMsg.touchLength = 220;
		uint16_t touchClickChangeSta;
		if ((Edat_touchClickMsg.curPlaceX - Edat_touchClickMsg.leftPointX) > (Edat_touchClickMsg.touchLength / 2)){
			touchClickChangeSta = 2;
		} else {
			touchClickChangeSta = 1;
		}
		EditDataChangeFunc(FocusIndex, touchClickChangeSta);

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
		if ((pMsg->MsgId == MY_MESSAGE_3) || (pMsg->MsgId == MY_MESSAGE_4))
		{
			FocusIndex = 0;
		}
		else if ((pMsg->MsgId == MY_MESSAGE_7) || (pMsg->MsgId == MY_MESSAGE_8))
		{
			FocusIndex = 1;
		}
		else if ((pMsg->MsgId == MY_MESSAGE_11) || (pMsg->MsgId == MY_MESSAGE_12))
		{
			FocusIndex = 2;
		}
		else
		{
			FocusIndex = 1;
		}
		EditDataChangeCnt = 0;
		switch (FocusIndex)
		{
		case 0:
			if (EditMainFocusIndex >= 11)
			{
				TepTempoTime = (250 - 40) * pMsg->Data.v / 100 + 40;
				TepTempoTime = (uint16_t)((float)(60000.f / TepTempoTime) + 0.5f);
				SetTapTemmpoVal(TepTempoTime);
			}
			break;
		case 1:
			if (EditMainFocusIndex >= 11)
			{
				if (pMsg->Data.v<50)
				{
					expPosition = 1;
				}
				else if (pMsg->Data.v>=50)
				{
					expPosition = 0;
				}		 
				SetVolEXPPositon(expPosition);
			}
			break;
		case 2:
			if (EditMainFocusIndex >= 11)
			{
				Vol = 255 * pMsg->Data.v / 100;
				SetPatchVol(Vol);
			}
			else if ((EditMainFocusIndex >= 0) && (EditMainFocusIndex < 11))
			{
				uint8_t currentModule = GetBtn_AlgNum(EditMainFocusIndex, 1);
				uint16_t newAlgor;
				GetAlgor(currentModule, &newAlgor, &OFFON);
				newAlgor = (algorCun[currentModule] - 1) * pMsg->Data.v / 100;
				uint8_t is_fx_amp_module = (currentModule == MODULE_FX1 || 
										currentModule == MODULE_FX2 || 
										currentModule == MODULE_AMP);
				if (is_fx_amp_module && newAlgor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
				{
					uint8_t other_has_high_algor = 0;
					for (int i = 0; i < 3; i++)
					{
						if (i == currentModule) continue;

						uint16_t other_algor;
						uint16_t other_onoff;
						GetAlgor(i, &other_algor, &other_onoff);

						if (other_algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
						{
							other_has_high_algor = 1;
							break;
						}
					}
					if (other_has_high_algor)
					{
						break;
					}
				}
				SetAlgor(currentModule, newAlgor, OFFON);
				hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
				TEXT_SetText(hItem, (const char *)GetAlgorName(currentModule, newAlgor));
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

void Edit2DataChangeFunc(uint8_t DataIndex, uint8_t Flag)
{
	uint8_t ParaNum;
	uint8_t ParaIndex;
	int max, min;
	uint16_t Algor;
	uint16_t OFFON;
	uint16_t val;
	GetAlgor(AlgorEditId, &Algor, &OFFON);
	ParaNum = GetPareNum(AlgorEditId, Algor);
	ParaIndex = DataIndex + AlgParaPage * 3;
	if (ParaIndex < ParaNum)
	{
		GetPara(AlgorEditId, Algor, ParaIndex, &val);
		max = GetParaMaxVal(AlgorEditId, Algor, ParaIndex);
		min = GetParaMainVal(AlgorEditId, Algor, ParaIndex);
		if ((max - min) == 1)
		{
			if (val == max)
			{
				val = min;
			}
			else
			{
				val = max;
			}
		}
		else
		{
			if (Flag == 1)
			{
				if (val > min)
				{
					val--;
				}
			}
			else if (Flag == 2)
			{
				if (val < max)
				{
					val++;
				}
			}
		}
		SetPara(AlgorEditId, Algor, ParaIndex, val);
	}
}

static void _cbDialog1(WM_MESSAGE *pMsg)
{
	WM_HWIN hItem;
	int NCode;
	int Id;
	uint8_t i;
	char str[80];
	uint16_t Algor;
	uint16_t OFFON;
	uint8_t buff[64];
	const uint8_t *name;
	uint8_t AlgPos;
	uint8_t ParaNum;
	uint8_t ParaIndex;
	int max, min;
	uint16_t val;
	uint8_t FocusIndex;
	uint8_t name1_cnt, name2_cnt;

	switch (pMsg->MsgId)
	{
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
		BUTTON_SetText(hItem, LoadString(STATIC_STR_SAVE));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_2);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		GetAlgor(AlgorEditId, &Algor, &OFFON);
		if (OFFON == 1)
		{
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bmpalgorON[AlgorEditId]);
		}
		else
		{
			BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmFXOFF);
		}
		if (OFFON == 1)
		{
			strcpy(str, "             ");
			strcat(str, LoadString(STATIC_STR_ON));
			BUTTON_SetText(hItem, str);
			BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			BUTTON_SetTextColor(hItem, 1, SetUserColor(COLOR_TEXT_LIGHT));
		}
		else
		{
			strcpy(str, "             ");
			strcat(str, LoadString(STATIC_STR_OFF));
			BUTTON_SetText(hItem, str);
			BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
			BUTTON_SetTextColor(hItem, 1, SetUserColor(COLOR_TEXT_DARK));
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_3);
		BUTTON_SetText(hItem, "6");
		BUTTON_SetFont(hItem, &GUI_FontHotone_Ampero_Mode_Select);
		BUTTON_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_EDIT2BTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_4);
		BUTTON_SetText(hItem, "7");
		BUTTON_SetFont(hItem, &GUI_FontHotone_Ampero_Mode_Select);
		BUTTON_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_EDIT2BTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_5);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_6);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);
		WM_GetWindowRectEx(hItem, &list_rect);
		SWIPELIST_SetFont(hItem, SWIPELIST_FI_ITEM_HEADER, &GUI_Fontmp100ENCNRegular34);
		SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_UNSEL, SetUserColor(COLOR_LIST2_UNSEL));
		SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_SEL, SetUserColor(COLOR_LIST2_FOCUS));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_UNSEL, SetUserColor(COLOR_TEXT_DARK));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_SEL, SetUserColor(COLOR_TEXT_DEEPDARK));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_SELFOCUS, SetUserColor(COLOR_TEXT_DEEPDARK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_WARN);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_CAUTION));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular60);
		BUTTON_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_EDIT3BTN);
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_OVER);
		TEXT_SetBkColor(hItem, SetUserColor(COLOR_TEXT_BK2));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);		
		TEXT_SetText(hItem, LoadString(STATIC_STR_SYSOVERLOAD_A));
		WM_HideWindow(hItem);

		for (int i = 0; i < algorCun[AlgorEditId]; i++)
		{
			name1_cnt = 0;
			name2_cnt = Str34(i, buff);
			name = GetAlgorName(AlgorEditId, i);
			while (name[name1_cnt])
			{
				buff[name2_cnt] = name[name1_cnt];
				name2_cnt++;
				name1_cnt++;
			}
			buff[name2_cnt] = name[name1_cnt];
		}
		if ((algorCun[AlgorEditId]) >= 4)
		{
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		name1_cnt = 0;
		name2_cnt = Str34(Algor, buff);
		name = GetAlgorName(AlgorEditId, Algor);
		while (name[name1_cnt])
		{
			buff[name2_cnt] = name[name1_cnt];
			name2_cnt++;
			name1_cnt++;
		}
		buff[name2_cnt] = name[name1_cnt];
		TEXT_SetText(hItem, (const char *)buff);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
		strcat(str, ": ");
		strcat(str, (char *)LoadPresetNumString(GetBankNum()));
		strcat(str, "\n");
		strcat(str, (char *)GetBankName(GetBankNum()));
		TEXT_SetText(hItem, str);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		for (int i = 0; i < 3; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2 + i);
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_0 + i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		}
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_5);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem, Type[AlgorEditId]);

		break;
	case WM_TIMER:

		break;

	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_SEL_LINE));
		GUI_FillCircle(373, 110, 7);
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawLine(EditStaticLineXY[0], EditStaticLineXY[1], EditStaticLineXY[2], EditStaticLineXY[3]);
		GUI_DrawRect(EditStaticRectXY[0], EditStaticRectXY[1], EditStaticRectXY[2], EditStaticRectXY[3]);
		for (i = 0; i < 4; i++)
		{
			GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
			GUI_DrawRoundedRect(EditSecondFocusXY[i][0], EditSecondFocusXY[i][1], EditSecondFocusXY[i][2], EditSecondFocusXY[i][3], 3);
		}
		GUI_DrawBitmap(Bmpalgor[AlgorEditId], 216, 159);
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
				GUI_EndDialog(hWinEditWork1, 0);
				CreateEdatWorkWindow();
				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				Edit_BackState = SAVE_WORK_STATE;
				break;
			}
			break;
		case ID_BUTTON_2:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GetAlgor(AlgorEditId, &Algor, &OFFON);
				SetAlgor(AlgorEditId, Algor, !OFFON);
				break;
			}

			break;
		case ID_BUTTON_3:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
				AlgPos = GetAlg_BtnNum(AlgorEditId, 1);
				if (AlgPos > 2)
				{
					AlgorEditId = GetBtn_AlgNum((AlgPos - 1), 1);
				}
				else
				{
					AlgorEditId = GetBtn_AlgNum(10, 1);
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
				GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
				AlgPos = GetAlg_BtnNum(AlgorEditId, 1);
				if (AlgPos < REVB_ALGOR_NUM + 2)
				{
					AlgorEditId = GetBtn_AlgNum((AlgPos + 1), 1);
				}
				else
				{
					AlgorEditId = GetBtn_AlgNum(2, 1);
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
				if (AlgParaPage > 0)
				{
					AlgParaPage--;
				}
				break;
			}
			break;
		case ID_BUTTON_6:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:
				GetAlgor(AlgorEditId, &Algor, &OFFON);
				ParaNum = GetPareNum(AlgorEditId, Algor);
				if (AlgParaPage < ((ParaNum - 1) / 3))
				{
					AlgParaPage++;
				}
				break;
			}
			break;
		case ID_SWIPELIST_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				is_swipelist_slide = 1;
				break;
			case WM_NOTIFICATION_RELEASED:
				is_swipelist_slide = 0;
				GetAlgor(AlgorEditId, &Algor, &OFFON);
				hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);
				Algor = SWIPELIST_GetReleasedItem(hItem);
				uint8_t is_fx_amp_module = 0;
				if (AlgorEditId == MODULE_FX1 || AlgorEditId == MODULE_FX2 || AlgorEditId == MODULE_AMP) {
					is_fx_amp_module = 1;
				}
				if (Algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN) && is_fx_amp_module && Algor < algorCun[AlgorEditId])
				{
					uint8_t other_has_high_algor = 0;

					for (int i = 0; i < 3; i++)
					{
						if (i == AlgorEditId) continue;
						uint16_t other_algor;
						uint16_t other_onoff;
						GetAlgor(i, &other_algor, &other_onoff);
						if (other_algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
						{
							other_has_high_algor = 1;
							break;
						}
					}
					if (other_has_high_algor)
					{
						WarnDisplayCnt = 1000; 
						break;
					}
				}
				if (Algor < algorCun[AlgorEditId])
				{
					SetAlgor(AlgorEditId, Algor, OFFON);
				}
				break;
			case WM_NOTIFICATION_SEL_CHANGED:
				is_swipelist_slide = 0;
				break;
			}
			break;
		}
		break;
	case ID_BUTTON_WARN:
		switch (NCode)
		{
		case WM_NOTIFICATION_CLICKED:
			break;
		case WM_NOTIFICATION_RELEASED: 
			break;
		}
		break;
	case MY_MESSAGE_1:
	case MY_MESSAGE_5:
	case MY_MESSAGE_9:
		if (pMsg->MsgId == MY_MESSAGE_1)
		{
			FocusIndex = 0;
			Edat_touchClickMsg.leftPointX = 109;
		}
		else if (pMsg->MsgId == MY_MESSAGE_5)
		{
			FocusIndex = 1;
			Edat_touchClickMsg.leftPointX = 310;
		}
		else if (pMsg->MsgId == MY_MESSAGE_9)
		{
			FocusIndex = 2;
			Edat_touchClickMsg.leftPointX = 512;
		}

		Edat_touchClickMsg.curPlaceX = EDAT_State.x;
		Edat_touchClickMsg.touchLength = 180;
		uint16_t touchClickChangeSta;
		if ((Edat_touchClickMsg.curPlaceX - Edat_touchClickMsg.leftPointX) > (Edat_touchClickMsg.touchLength / 2)){
			touchClickChangeSta = 2;
		} else {
			touchClickChangeSta = 1;
		}
		Edit2DataChangeFunc(FocusIndex, touchClickChangeSta);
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
		if ((pMsg->MsgId == MY_MESSAGE_3) || (pMsg->MsgId == MY_MESSAGE_4))
		{
			FocusIndex = 0;
		}
		if ((pMsg->MsgId == MY_MESSAGE_7) || (pMsg->MsgId == MY_MESSAGE_8))
		{
			FocusIndex = 1;
		}
		if ((pMsg->MsgId == MY_MESSAGE_11) || (pMsg->MsgId == MY_MESSAGE_12))
		{
			FocusIndex = 2;
		}
		switch (FocusIndex)
		{
		case 0:
		case 1:
		case 2:
			GetAlgor(AlgorEditId, &Algor, &OFFON);
			ParaNum = GetPareNum(AlgorEditId, Algor);
			ParaIndex = FocusIndex + AlgParaPage * 3;
			if (ParaIndex < ParaNum)
			{
				GetPara(AlgorEditId, Algor, ParaIndex, &val);
				max = GetParaMaxVal(AlgorEditId, Algor, ParaIndex);
				min = GetParaMainVal(AlgorEditId, Algor, ParaIndex);
				if ((max - min) == 1)
				{
					if (pMsg->Data.v < 50)
					{
						val = min;
					}
					else if (pMsg->Data.v >= 50)
					{
						val = max;
					}
				}
				else
				{
					val = (max - min) * pMsg->Data.v / 100 + min;
				}
				SetPara(AlgorEditId, Algor, ParaIndex, val);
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

static void _cbDialog2(WM_MESSAGE *pMsg)
{
	WM_HWIN hItem;
	int NCode;
	int Id;
	uint16_t Algor;
	uint16_t OFFON;
	uint8_t Flag = 0;
	char str[80];

	switch (pMsg->MsgId)
	{
	case WM_INIT_DIALOG:

		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
		BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		GetAlgorProcessSequence((uint8_t *)AlgorProcessSequenceTemp);
		for (int i = 0; i < 9; i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ButtonID[AlgorProcessSequenceTemp[i]]);
			GetAlgor(i, &Algor, &OFFON);
			BUTTON_SetSkin(hItem, _DrawSkinFlex_EDITICONBTN);
			if (OFFON == 1)
			{
				strcpy(str, "1");
			}
			else if (OFFON == 0)
			{
				strcpy(str, "0");
			}
			strcat(str, EDITICONDATA[i]);
			BUTTON_SetText(hItem, str);
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetText(hItem, LoadString(STATIC_STR_POS_SEL));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		break;
	case WM_TIMER:

		break;

	case WM_PAINT:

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
				GUI_EndDialog(hWinEditWork2, 0);
				CreateEdatWorkWindow();
				break;
			}
			break;
		case ID_BUTTON_2:
		case ID_BUTTON_3:
		case ID_BUTTON_4:
		case ID_BUTTON_5:
		case ID_BUTTON_6:
		case ID_BUTTON_7:
		case ID_BUTTON_8:
		case ID_BUTTON_9:
		case ID_BUTTON_10:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				for (int i = 0; i < 9; i++)
				{
					if ((AlgorProcessSequenceTemp_pre[AlgorEditId] > (Id - ID_BUTTON_2)))
					{
						if ((AlgorProcessSequenceTemp_pre[i] >= (Id - ID_BUTTON_2)) && AlgorProcessSequenceTemp_pre[i] < AlgorProcessSequenceTemp_pre[AlgorEditId])
						{
							AlgorProcessSequenceTemp[i]++;
						}
						AlgorProcessSequenceTemp[AlgorEditId] = (Id - ID_BUTTON_2);
					}
					else if ((AlgorProcessSequenceTemp_pre[AlgorEditId] < (Id - ID_BUTTON_2)))
					{
						if ((AlgorProcessSequenceTemp_pre[i] <= (Id - ID_BUTTON_2)) && AlgorProcessSequenceTemp_pre[i] > AlgorProcessSequenceTemp_pre[AlgorEditId])
						{
							AlgorProcessSequenceTemp[i]--;
						}
						AlgorProcessSequenceTemp[AlgorEditId] = (Id - ID_BUTTON_2);
					}
				}
				for (int i = 0; i < (DRUM_ALGOR_NUM); i++)
				{
					Flag = 0;
					for (int j = 0; j < (DRUM_ALGOR_NUM); j++)
					{
						if (((uint16_t *)AlgorProcessSequenceTemp)[j] == i)
						{
							Flag++;
						}
					}
					if (Flag != 1)
						GetAlgorProcessSequence((uint8_t *)AlgorProcessSequenceTemp);
				}
				SetAlgorProcessSequence((uint8_t *)AlgorProcessSequenceTemp);
				GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
				EditMainFocusIndex = GetAlg_BtnNum(AlgorEditId, 1);
				Edit2OutFlag = 2;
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

uint8_t ParaChange_cnt1[3] = {0, 0, 0};

void EdatWork1ms(void)
{
#ifdef AMPERO_FLEX_PRIMARY
    FlexScreenTick(GetSysTime());
    GUI_Exec1();
    if (!FlexScreenIsOpen()) StateSele(NORMAL_WORKING_STATE);
    return;
#elif defined(AMPERO_FLEX_CHAIN)
	if (FlexScreenIsOpen()) {
		GUI_Exec1();
		return;
	}
#endif
	WM_HWIN hItem;
	uint16_t Algor, OFFON;
	static uint16_t Algor_pre;
	static uint16_t OFFON_pre;
	uint16_t Vol;
	static uint16_t Vol_pre = 0;
	uint16_t VolEXP;
	static uint16_t VolEXP_pre = 0;
	char voltext[10];
	uint16_t TepTempoTime = 0;
	static uint16_t TepTempoTime_pre = 0;
	char TepTempoTimeval[10];
	const uint8_t *str_p;
	uint16_t val;
	static uint16_t val_pre[3];
	char str[80];
	uint8_t buff[64];
	const uint8_t *name;
	int max, min;
	uint8_t ParaNum;
	uint8_t ParaIndex;
	uint8_t name1_cnt, name2_cnt;
	uint8_t i,j;
	const uint8_t *Display;
	static uint16_t BankNum;
	uint16_t importIR;
	uint16_t ImportClone;
	uint16_t moveModuleTypeIndex = 0;
	uint16_t moveEndIndex = 0;

	GetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);

	if (EditState == 0)
	{
		WM_SelectWindow(hWinEditWork);
		if (DClickTime > 0)
		{
			DClickOverTime_cnt++;
			if (DClickOverTime_cnt > 200)
			{
				DClickTime = 0;
			}
		}
		else
		{
			DClickOverTime_cnt = 0;
		}

		if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
		{
			for (int i = 0;i < 9;i++)
			{			
				if(AlgorProcessSequence[i] != AlgorProcessSequence_pre[i])
				{
					EditMainFocusIndex = GetAlg_BtnNum(GetBtn_AlgNum(EditMainFocusIndex,0),1);
					break;				
				}
			}
		}

		if (BankNum != GetBankNum())
		{
			hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_0);
			strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
			strcat(str, ": ");
			strcat(str, (char *)LoadPresetNumString(GetBankNum()));
			strcat(str, "\n");
			strcat(str, (char *)GetBankName(GetBankNum()));
			TEXT_SetText(hItem, str);
			BankNum = GetBankNum();
		}
		else
		{
			hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_0);
			strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
			strcat(str, ": ");
			strcat(str, (char *)LoadPresetNumString(GetBankNum()));
			strcat(str, "\n");
			strcat(str, (char *)GetBankName(GetBankNum()));
			TEXT_SetText(hItem, str);
		}

		for (int i = 0; i < 9; i++)
		{
			GetAlgor(i, &Algor, &OFFON);
			if ((AlgorProcessSequence[i] != AlgorProcessSequence_pre[i]) || (AlgOFFON[i] != OFFON))
			{
				if ((AlgOFFON[i] != OFFON))
				{
					EditMainFocusIndex = GetAlg_BtnNum(i, 1);
					Button_ONOFF(hWinEditWork, OFFON);
					AlgOFFON[i] = OFFON;
				}
				hItem = WM_GetDialogItem(hWinEditWork, ButtonID[AlgorProcessSequence[i]]);
				if (OFFON == 1)
				{
					strcpy(str, "1");
				}
				else if (OFFON == 0)
				{
					strcpy(str, "0");
				}
				strcat(str, EDITICONDATA[i]);
				BUTTON_SetText(hItem, str);
				AlgorProcessSequence_pre[i] = AlgorProcessSequence[i];
			}
		}
		if ((EditMainFocusIndex >= 0) && (EditMainFocusIndex < 11))
		{
			GetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), &Algor, &OFFON);
			GetImportIR(&importIR);
			GetImportToneClone(&ImportClone);
			if ((Algor != Algor_pre) || (importIR == 1))
			{
				SetImportIR(0);
				Algor_pre = Algor;
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
				str_p = GetAlgorName(GetBtn_AlgNum(EditMainFocusIndex, 1), Algor);
				TEXT_SetText(hItem, (const char *)str_p);
			}
			if ((Algor != Algor_pre) || (ImportClone == 1))
			{
				SetImportToneClone(0);
				Algor_pre = Algor;
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
				str_p = GetAlgorName(GetBtn_AlgNum(EditMainFocusIndex, 1), Algor);
				TEXT_SetText(hItem, (const char *)str_p);
			}
		}
		if (EditMainFocusIndex_pre != EditMainFocusIndex)
		{
			if ((EditMainFocusIndex_pre > 1) && (EditMainFocusIndex_pre <= 11))
			{
				GUI_SetColor(SetUserColor(COLOR_BK));
				GUI_DrawRect(EditFocusXY[EditMainFocusIndex_pre - 2][0], EditFocusXY[EditMainFocusIndex_pre - 2][1], EditFocusXY[EditMainFocusIndex_pre - 2][2], EditFocusXY[EditMainFocusIndex_pre - 2][3]);
				GUI_DrawRect(EditFocusXY[EditMainFocusIndex_pre - 2][0] - 1, EditFocusXY[EditMainFocusIndex_pre - 2][1] - 1, EditFocusXY[EditMainFocusIndex_pre - 2][2] + 1, EditFocusXY[EditMainFocusIndex_pre - 2][3] + 1);
			}
			EditFocusFunc(EditMainFocusIndex, 0);
			switch (EditMainFocusIndex)
			{
			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:

				GetAlgor(GetBtn_AlgNum(EditMainFocusIndex, 1), &Algor, &OFFON);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_0);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_1);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_EXP_POS);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_EXP_POS);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_3);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_EFFECT_TYPE));
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
				str_p = GetAlgorName(GetBtn_AlgNum(EditMainFocusIndex, 1), Algor);
				TEXT_SetText(hItem, (const char *)str_p);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_12);
				Button_ONOFF(hWinEditWork, OFFON);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_13);
				WM_ShowWindow(hItem);
				break;
			case 11:
			case 12:
			case 13:
			case 14:
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_0);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_1);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_EXP_POS);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_EXP_POS);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_3);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_1);
				TEXT_SetText(hItem, LoadString(STATIC_STR_PATCHVOL));
				WM_ShowWindow(hItem);

				hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_12);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_13);
				WM_HideWindow(hItem);
				break;
			}
			WM_InvalidateWindow(hWinEditWork);
			EditMainFocusIndex_pre = EditMainFocusIndex;
		}
		GetTapTemmpoVal(&TepTempoTime);
		if ((TepTempoTime != TepTempoTime_pre) || (EditRedrawFlag == 1))
		{
			TepTempoTime_pre = TepTempoTime;
			TepTempoTime = (uint16_t)((float)(60000.f / TepTempoTime) + 0.5f);
			if (TepTempoTime >= 250)
			{
				TepTempoTime = 250;
			}
			if (TepTempoTime <= 40)
			{
				TepTempoTime = 40;
			}
			hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_0);
			myitoa(TepTempoTime, TepTempoTimeval, 10);
			strcat(TepTempoTimeval, "BPM");
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
			PROGBAR_SetMinMax(hItem, 40, 250);
			PROGBAR_SetValue(hItem, TepTempoTime);
			PROGBAR_SetText(hItem, TepTempoTimeval);
		}

		GetPatchVol(&Vol);
		if ((Vol != Vol_pre) || (EditRedrawFlag == 1))
		{
			Vol_pre = Vol;
			Vol = (uint16_t)((float)Vol * 99 / 255 + 0.5f);
			myitoa(Vol, voltext, 10);
			hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_1);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
			PROGBAR_SetMinMax(hItem, 0, 99);
			PROGBAR_SetValue(hItem, Vol);
			PROGBAR_SetText(hItem, voltext);
		}

		GetVolEXPPositon(&VolEXP);
		VolEXP = (VolEXP == 0 ? 1 : 0);
		if((VolEXP != VolEXP_pre)||(EditRedrawFlag == 1))
		{
			VolEXP_pre = VolEXP;
			hItem = WM_GetDialogItem(hWinEditWork, ID_PROGBAR_EXP_POS);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
			PROGBAR_SetMinMax(hItem, 0, 1);
			PROGBAR_SetValue(hItem, VolEXP);
			PROGBAR_SetText(hItem, LoadString(STATIC_STR_EXP_FOREMOST + VolEXP));
		}

		EditRedrawFlag = 0;
		if (ModuleTouchMoveFlag != MODULE_ON_MOVING)
		{
			EditTouchUserFunc(&EDAT_State);
		}

		if ((EditMainFocusIndex == MODULE_BUTTON1) ||
			(EditMainFocusIndex == MODULE_BUTTON2) ||
			(EditMainFocusIndex == MODULE_BUTTON3) ||
			(EditMainFocusIndex == MODULE_BUTTON4) ||
			(EditMainFocusIndex == MODULE_BUTTON5) ||
			(EditMainFocusIndex == MODULE_BUTTON6) ||
			(EditMainFocusIndex == MODULE_BUTTON7) ||
			(EditMainFocusIndex == MODULE_BUTTON8) ||
			(EditMainFocusIndex == MODULE_BUTTON9)) 
			{
				if (EDAT_State.Pressed == 1)
				{
					if (ModuleTouchstatus == MODULE_TOUCH_CLICK)
					{
						x_TouchFirstTemp = EDAT_State.x;
						y_TouchFirstTemp = EDAT_State.y;
						ModuleTouchstatus = MODULE_TOUCH_MOVE;
					}
					if (ModuleTouchstatus == MODULE_TOUCH_MOVE)
					{
						if (((x_TouchFirstTemp + Filter_data) < EDAT_State.x) ||
							((x_TouchFirstTemp - Filter_data) > EDAT_State.x) ||
							((y_TouchFirstTemp + Filter_data) < EDAT_State.y) ||
							((y_TouchFirstTemp - Filter_data) > EDAT_State.y)) {
							ModuleTouchMoveFlag = MODULE_ON_MOVING;
						}
					}
				}

				if (ModuleTouchMoveFlag == MODULE_ON_MOVING)
				{
					GetAlgor(GetBtn_AlgNum(EditMainFocusIndex,1), &Algor, &OFFON);
					if (OFFON == 1)
					{
						strcpy(str, "1");
					}
					else if (OFFON == 0)
					{
						strcpy(str, "0");
					}
					strcat(str, (char *)EDITICONDATA[GetBtn_AlgNum(EditMainFocusIndex,1)]);	
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_MOVE);
					BUTTON_SetText(hItem, str);
					WM_SetWindowPos(hItem,EDAT_State.x-70,EDAT_State.y-61, 140, 122);
					WM_BringToTop(hItem);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_0);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_1);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_11);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_12);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_13);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_1);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
					WM_HideWindow(hItem);

					uint8_t moveModuleFocusIndex = EditMainFocusIndex-2;
					for (j = 0; j < 9; j++)
					{
						if (AlgorProcessSequence[j] == moveModuleFocusIndex)
						{
							moveModuleTypeIndex = j;
							break;
						}
					}

					for (i = 0; i < 9; i++)
					{
						if (i == moveModuleFocusIndex)
						{
							continue;
						}

						if ((EDAT_State.x > EditMoveButtonXY[i][0]) &&
							(EDAT_State.x < EditMoveButtonXY[i][2]) &&
							(EDAT_State.y > EditMoveButtonXY[i][1]) &&
							(EDAT_State.y < EditMoveButtonXY[i][3]) )
						{
							for (j = 0; j < 9; j++)
							{
								if (AlgorProcessSequence[j] == i)
								{
									moveEndIndex = j;
									break;
								}
							}

							if (i < moveModuleFocusIndex)
							{
								if ((moveModuleFocusIndex - i) == 1)
								{
									AlgorProcessSequence[moveEndIndex]++;
									AlgorProcessSequence[moveModuleTypeIndex]--;
								}
								else
								{
									AlgorProcessSequence[moveModuleTypeIndex] = AlgorProcessSequence[moveEndIndex];
									for (j = 0; j < 9; j++)
									{
										for (int a = i+1; a <= EditMainFocusIndex-3; a++)
										{
											if (AlgorProcessSequence[j] == a)
											{
												AlgorProcessSequence[j]++;
												break;
											}
										}
									}
									AlgorProcessSequence[moveEndIndex]++;
								}
							}
							else
							{
								if ((i - (EditMainFocusIndex-2)) == 1)
								{
									AlgorProcessSequence[moveEndIndex]--;
									AlgorProcessSequence[moveModuleTypeIndex]++;
								}
								else
								{
									AlgorProcessSequence[moveModuleTypeIndex] = AlgorProcessSequence[moveEndIndex];
									for (j = 0; j < 9; j++)
									{
										for (int a = EditMainFocusIndex-1; a <= i-1; a++)
										{
											if (AlgorProcessSequence[j] == a)
											{
												AlgorProcessSequence[j]--;
												break;
											}
										}
									}
									AlgorProcessSequence[moveEndIndex]--;
								}
							}
							SetAlgorProcessSequence((uint8_t *)AlgorProcessSequence);
						}
					}

					for (i = 0; i < 9; i++)
					{
						if ((EDAT_State.x > EditMoveButtonXY[i][0]) &&
							(EDAT_State.x < EditMoveButtonXY[i][2]) &&
							(EDAT_State.y > EditMoveButtonXY[i][1]) &&
							(EDAT_State.y < EditMoveButtonXY[i][3]) )
						{
							EditMainFocusIndex = 2+i;
						}
					}
				}
				else
				{
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_MOVE);
					WM_HideWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_0);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_1);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_11);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_12);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_BUTTON_13);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_1);
					WM_ShowWindow(hItem);
					hItem = WM_GetDialogItem(hWinEditWork, ID_TEXT_2);
					WM_ShowWindow(hItem);
				}
			}
	}
	else if (EditState == 1)
	{
		WM_SelectWindow(hWinEditWork1);
		EditTouchUserFunc(&EDAT_State);
		if (BankNum != GetBankNum())
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 3 ? EditSecondRedrawFlag : 3;

			hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_0);
			strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
			strcat(str, ": ");
			strcat(str, (char *)LoadPresetNumString(GetBankNum()));
			strcat(str, "\n");
			strcat(str, (char *)GetBankName(GetBankNum()));
			TEXT_SetText(hItem, str);

			BankNum = GetBankNum();
			AlgParaPage = 0;
		}
		else
		{
			hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_0);
			strcpy(str, LoadString(STATIC_STR_MAIN_EDIT));
			strcat(str, ": ");
			strcat(str, (char *)LoadPresetNumString(GetBankNum()));
			strcat(str, "\n");
			strcat(str, (char *)GetBankName(GetBankNum()));
			TEXT_SetText(hItem, str);
		}
		if (AlgorEditId_pre != AlgorEditId)
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 2 ? EditSecondRedrawFlag : 2;
			AlgParaPage = 0;
		}
		GetImportIR(&importIR);
		if (importIR == 1)
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 2 ? EditSecondRedrawFlag : 2;
			SetImportIR(0);
			AlgParaPage = 0;
		}
		GetImportToneClone(&ImportClone);
		if (ImportClone == 1)
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 2 ? EditSecondRedrawFlag : 2;
			SetImportToneClone(0);
			AlgParaPage = 0;
		}
		GetAlgor(AlgorEditId, &Algor, &OFFON);
		if (Algor_pre != Algor)
		{
			AlgParaPage = 0;
			EditSecondRedrawFlag = EditSecondRedrawFlag > 2 ? EditSecondRedrawFlag : 2;
			Algor_pre = Algor;
		}
		if (OFFON_pre != OFFON)
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 2 ? EditSecondRedrawFlag : 2;
			OFFON_pre = OFFON;
		}
		if (AlgParaPage_pre != AlgParaPage)
		{
			EditSecondRedrawFlag = EditSecondRedrawFlag > 1 ? EditSecondRedrawFlag : 1;
			AlgParaPage_pre = AlgParaPage;
		}
		if (EditSecondRedrawFlag >= 2)
		{
			hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_5);
			TEXT_SetText(hItem, Type[AlgorEditId]);
			GetAlgor(AlgorEditId, &Algor, &OFFON);
			hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_2);
			if (OFFON == 1)
			{
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, bmpalgorON[AlgorEditId]);
			}
			else
			{
				BUTTON_SetBitmap(hItem, BUTTON_BI_UNPRESSED, &bmFXOFF);
			}
			if (OFFON == 1)
			{
				strcpy(str, "             ");
				strcat(str, LoadString(STATIC_STR_ON));
				BUTTON_SetText(hItem, str);
				BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
				BUTTON_SetTextColor(hItem, 1, SetUserColor(COLOR_TEXT_LIGHT));
			}
			else
			{
				strcpy(str, "             ");
				strcat(str, LoadString(STATIC_STR_OFF));
				BUTTON_SetText(hItem, str);
				BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
				BUTTON_SetTextColor(hItem, 1, SetUserColor(COLOR_TEXT_DARK));
			}
			for (int i = 0; i < 10; i++)
			{
				for (int i = 0; i < (algorCun[AlgorEditId_pre]); i++)
				{
					hItem = WM_GetDialogItem(hWinEditWork1, ID_SWIPELIST_0);
					SWIPELIST_DeleteItem(hItem, i);
				}
			}
			for (int i = 0; i < algorCun[AlgorEditId]; i++)
			{
				name1_cnt = 0;
				name2_cnt = Str34(i, buff);
				name = GetAlgorName(AlgorEditId, i);
				while (name[name1_cnt])
				{
					buff[name2_cnt] = name[name1_cnt];
					name2_cnt++;
					name1_cnt++;
				}
				buff[name2_cnt] = name[name1_cnt];
				SWIPELIST_AddItem(hItem, (const char *)buff, 60);
			}
			if ((algorCun[AlgorEditId]) >= 4)
			{
				SWIPELIST_SetScrollPos(hItem, (Algor * 60));
			}
			hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_1);
			name1_cnt = 0;
			name2_cnt = Str34(Algor, buff);
			name = GetAlgorName(AlgorEditId, Algor);
			while (name[name1_cnt])
			{
				buff[name2_cnt] = name[name1_cnt];
				name2_cnt++;
				name1_cnt++;
			}
			buff[name2_cnt] = name[name1_cnt];
			TEXT_SetText(hItem, (const char *)buff);
		}
		if (EditSecondRedrawFlag >= 1)
		{
			GetAlgor(AlgorEditId, &Algor, &OFFON);
			ParaNum = GetPareNum(AlgorEditId, Algor);
			if (((ParaNum - 1) / 3) == 0)
			{
				hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_5);
				BUTTON_SetText(hItem, "");
				hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_6);
				BUTTON_SetText(hItem, "");
			}
			else
			{
				if (AlgParaPage == 0)
				{
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_5);
					BUTTON_SetText(hItem, "");
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_6);
					BUTTON_SetText(hItem, ">");
				}
				else if (AlgParaPage == ((ParaNum - 1) / 3))
				{
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_5);
					BUTTON_SetText(hItem, "<");
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_6);
					BUTTON_SetText(hItem, "");
				}
				else
				{
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_5);
					BUTTON_SetText(hItem, "<");
					hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_6);
					BUTTON_SetText(hItem, ">");
				}
			}
		}
		for (i = 0; i < 3; i++)
		{
			GetAlgor(AlgorEditId, &Algor, &OFFON);
			ParaNum = GetPareNum(AlgorEditId, Algor);
			ParaIndex = i + AlgParaPage * 3;
			if (ParaIndex < ParaNum)
			{
				GetPara(AlgorEditId, Algor, ParaIndex, &val);
				if (val != val_pre[i])
				{
					ParaChange_cnt1[i]++;
				}
				else
				{
					ParaChange_cnt1[i] = 0;
				}
				if ((ParaChange_cnt1[i] > 2) || (EditSecondRedrawFlag >= 1))
				{
					name = GetParaName(AlgorEditId, Algor, ParaIndex);
					Display = GetParaValDisplay(AlgorEditId, Algor, ParaIndex, val);
					max = GetParaMaxVal(AlgorEditId, Algor, ParaIndex);
					min = GetParaMainVal(AlgorEditId, Algor, ParaIndex);
					hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_2 + i);
					TEXT_SetText(hItem, (const char *)name);
					hItem = WM_GetDialogItem(hWinEditWork1, ID_PROGBAR_0 + i);
					PROGBAR_SetMinMax(hItem, min, max);
					PROGBAR_SetValue(hItem, val);
					PROGBAR_SetText(hItem, (const char *)Display);
					val_pre[i] = val;
					ParaChange_cnt1[i] = 0;
				}
			}
			else
			{
				if (EditSecondRedrawFlag >= 1)
				{
					hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_2 + i);
					TEXT_SetText(hItem, "");
					hItem = WM_GetDialogItem(hWinEditWork1, ID_PROGBAR_0 + i);
					PROGBAR_SetText(hItem, "");
					PROGBAR_SetValue(hItem, 0);
				}
			}
		}

		if (WarnDisplayCnt > 0) {
			WarnDisplayCnt--;
			if (WarnDisplayCnt > 998) {
				hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_WARN);
				WM_ShowWindow(hItem);       
				hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_OVER);   
				WM_ShowWindow(hItem);     
			} 
			else if (WarnDisplayCnt < 2) {
				hItem = WM_GetDialogItem(hWinEditWork1, ID_BUTTON_WARN);
				WM_HideWindow(hItem); 
				hItem = WM_GetDialogItem(hWinEditWork1, ID_TEXT_OVER);   
				WM_HideWindow(hItem);  
			}
		}
		AlgorEditId_pre = AlgorEditId;
		EditSecondRedrawFlag = 0;
	}
	else if (EditState == 2)
	{
		uint8_t Focus_index;
		WM_SelectWindow(hWinEditWork2);
		Focus_index = AlgorProcessSequenceTemp[AlgorEditId];
		EditFocusReflashCnt++;
		if (EditFocusReflashCnt > 1)
		{
			EditFocusReflashCnt = 0;
			Edit2FocusFunc(Focus_index);
		}
		for (int i = 0; i < 9; i++)
		{
			if (AlgorProcessSequenceTemp[i] != AlgorProcessSequenceTemp_pre[i])
			{
				hItem = WM_GetDialogItem(hWinEditWork2, ButtonID[AlgorProcessSequenceTemp[i]]);
				GetAlgor(i, &Algor, &OFFON);

				if (OFFON == 1)
				{
					strcpy(str, "1");
				}
				else if (OFFON == 0)
				{
					strcpy(str, "0");
				}
				strcat(str, EDITICONDATA[i]);
				BUTTON_SetText(hItem, str);
				AlgorProcessSequenceTemp_pre[i] = AlgorProcessSequenceTemp[i];
			}
		}
		if (Edit2OutFlag > 0)
		{
			Edit2OutFlag--;
			if (Edit2OutFlag == 0)
			{
				GUI_EndDialog(hWinEditWork2, 0);
				CreateEdatWorkWindow();
			}
		}
	}

	Wah_ONOFF();
	GUI_Exec1();
	if (Edit_BackState != EDAT_WORK_STATE)
	{
		StateSele(Edit_BackState);
		Edit_BackState = EDAT_WORK_STATE;
	}
}

void EdatWorkInit(void)
{
#ifdef AMPERO_FLEX_PRIMARY
    FlexScreenOpen();
#else
    CreateEdatWorkWindow();
#endif
    GUI_Exec();
}

void EdatWorkDeInit(void)
{
#ifdef AMPERO_FLEX_CHAIN
    FlexScreenClose();
#endif
#ifdef AMPERO_FLEX_PRIMARY
    return;
#endif
	AlgorEditId = 0;

	if (EditState == 0)
	{
		GUI_EndDialog(hWinEditWork, 0);
	}
	else if (EditState == 1)
	{
		GUI_EndDialog(hWinEditWork1, 0);
	}
	else if (EditState == 2)
	{
		GUI_EndDialog(hWinEditWork2, 0);
	}
}

uint32_t EdatWorkProcess(void *Message, uint8_t flag)
{
	t_msg *msg = (t_msg *)Message;

	if (msg->u64.type == TOUCH_TYPE)
	{
		EDAT_State.x = ((int)(msg->u64.time & 0x0000ffff));
		EDAT_State.y = 480 - (int)(msg->u64.time >> 16);
		EDAT_State.Pressed = msg->u64.val;
		EDAT_State.Layer = msg->u64.spec;
#ifdef AMPERO_FLEX_PRIMARY
        if (FlexScreenTouch(EDAT_State.x,EDAT_State.y,EDAT_State.Pressed,GetSysTime())) return 1;
#endif

		if (is_swipelist_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(EDAT_State.x), (uint32_t *)&(EDAT_State.y), list_rect.x0, list_rect.y0, list_rect.x1, list_rect.y1);
		}
		else if (is_para_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(EDAT_State.x), (uint32_t *)&(EDAT_State.y), para_rect.x0, para_rect.y0, para_rect.x1, para_rect.y1);
		}

		GUI_TOUCH_StoreStateEx(&EDAT_State);
	}
	else if (msg->u64.type == ADC_TYPE)
	{
#ifdef AMPERO_FLEX_CHAIN
		if (FlexScreenIsOpen() && msg->u64.id != VOL_ADC0_3) return 1;
#endif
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
#if defined(AMPERO_FLEX_PRIMARY)
    return 1;
#elif defined(AMPERO_FLEX_CHAIN)
    if (FlexScreenIsOpen()) return 1;
#endif
	FS_Process(msg);
	EXP_Process(msg);
	return 0;
}
