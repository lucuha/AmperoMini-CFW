/*
 * 显示鼓机状态并处理节奏、速度和播放控制。
 * Shows drum machine status and handles rhythm, tempo, and playback controls.
 */

#include "drum_screen.h"

static uint8_t is_para_slide = 0;
static uint8_t is_swipelist_slide = 0;
static GUI_RECT para_rect;
static GUI_RECT list_rect;

#define ID_WINDOW_0 (GUI_ID_USER + 0x00)
#define ID_BUTTON_0 (GUI_ID_USER + 0x01)
#define ID_BUTTON_1 (GUI_ID_USER + 0x02)

#define ID_TEXT_0 (GUI_ID_USER + 0x10)
#define ID_TEXT_1 (GUI_ID_USER + 0x11)
#define ID_TEXT_2 (GUI_ID_USER + 0x12)
#define ID_TEXT_3 (GUI_ID_USER + 0x13)
#define ID_TEXT_4 (GUI_ID_USER + 0x14)

#define ID_PROGBAR_0 (GUI_ID_USER + 0x20)
#define ID_PROGBAR_1 (GUI_ID_USER + 0x21)
#define ID_PROGBAR_2 (GUI_ID_USER + 0x22)

#define ID_SWIPELIST_0 (GUI_ID_USER + 0x30)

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

WM_HWIN hWin_Drum;
WM_HWIN hItem;
static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] =
{
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0,0, 800, 480, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_0,20, 0, 146,80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_1 , 140,165,120,120, 0, 0x0, 0 },

{ TEXT_CreateIndirect, "", ID_TEXT_0, 303, 24,194,33, 0, 0x0, 0  },
{ TEXT_CreateIndirect, "", ID_TEXT_1, 37,377,220,33, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_2, 290,377, 220,33, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_3, 544, 377, 220,33, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "", ID_TEXT_4, 470, 80, 368,60, 0, 0x0, 0 },

{ PROGBAR_CreateIndirect, "", ID_PROGBAR_0,33,415,220, 50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_1, 290,415, 220,50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_2, 545, 415, 220,50, 0, 0x0, 0 },

{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_0, 411, 140, 368, 209, 0, 0x0, 0 },
};
static const uint16_t DrumFocusRectXY[4][4] =
{
	{410,80,780, 350},
	{20,420-50,20+246,420+50},
	{277,420-50,277+246,420+50},
	{532,420-50,534+246,420+50}
};
static const uint16_t DrumFocusRectXY_mapped[3][4] =
{
	{66,420-50,20+246,420+50},
	{277,420-50,277+246,420+50},
	{532,420-50,722,420+50}
};
static const uint16_t Line3XY[4] ={411,140,779,140} ;
static const uint8_t *  Drum[] =
{
	"8Beat_1", "8Beat_2", "8Beat_3", "8Beat_4", "8Beat_5", "8Beat_6", "8Beat_7", "8Beat_8", "8Beat_9","8Beat_10",
	"16Beat_1", "16Beat_2", "16Beat_3", "16Beat_4", "16Beat_5", "16Beat_6", "16Beat_7","16Beat_8", "16Beat_9", "16Beat_10",
	"4Beat_1", "4Beat_2", "4Beat_3", "4Beat_4", "4Beat_5", "4Beat_6","4Beat_7", "4Beat_8", "4Beat_9", "4Beat_10",
	"Rock n Roll", "Classic Rock", "Pop Rock", "Slow Rock", "Rock Shuffle",	"Rock Ballad", "Punk", "New Wave", "Hard Rock", "Metal", "Classic Funk",
	"Funk Rock", "Electric Funk", "Soul","R&B", "Jazz", "Big Band", "Fusion", "Swing", "Dixieland", "Blues", "Country", "Country Folk",
	"Rockabilly", "Bluegrass", "Bossa nova", "Rumba", "Samba", "Cha Cha","Tango", "Reggae", "Beguine", "Latin Pop",
	"Latin Rock", "Latin Dance", "Hip Hop", "Trip Hop", "Techno", "Break Beat", "Drum n Bass", "Waltz", "Polka",
	"March", "6/8 March", "Army March", "Mazurka", "Musette", "Ska", "New Age", "World", "3/4 Beat1",
	"3/4 Beat2", "6/8 Beat1", "6/8 Beat2", "5/4 Beat", "6/4 Beat", "7/4 Beat", "9/8 Beat", "10/8 Beat", "11/8 Beat",
	"Metronome 1/4", "Metronome 2/4", "Metronome 3/4", "Metronome 4/4", "Metronome 5/4", "Metronome 6/4", "Metronome 7/4", "Metrnomeo 6/8", "Metronome 7/8",
	"Metronome 9/8"
};

uint32_t DRUM_BackState = DRUM_WORK_STATE;
uint8_t DrumReDrawFlag = 0xff;
TouchClickMessage Drum_touchClickMsg;
GUI_PID_STATE Drum_State;

uint32_t Drumfirst_pressed_time;
uint32_t Drumfirst_unpressed_time;

uint8_t  DrumTouchUserFunc(const GUI_PID_STATE * pState)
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
	if(konb_state != 4)
	{
		for(i = 0; i<3 ; i++)
		{
			if((pState->x>=DrumFocusRectXY[i+1][0])
				&&(pState->x<=DrumFocusRectXY[i+1][2])
				&&(pState->y>=DrumFocusRectXY[i+1][1])
				&&(pState->y<=DrumFocusRectXY[i+1][3]))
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
	if(konb_id!=0xff)
	{
		if(konb_id_pre == konb_id)
		{
			if(konb_state == 0)
			{
				if(pState->Pressed == 1)
				{
					konb_state = 1;
					x_temp = pState->x;
					Drumfirst_pressed_time = GetSysTime();
				}
			}
			else if(konb_state == 1)
			{
				if(pState->Pressed == 1)
				{	
					if((x_temp+Filter_data) < pState->x)
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_ADD;
					}
					else if((x_temp-Filter_data) > (pState->x))
					{
						x_temp = pState->x;
						konb_state = 4;
						send_msg = MSG_SUB;
					}
					else
					if((Time - Drumfirst_pressed_time) == LONGTAPTIME)
					{
						send_msg = MSG_LONGTAP;
						konb_state = 1;
					}
					else
					{
						konb_state = 1;
					}				
				}
				else if(pState->Pressed == 0)
				{
					if((Time - Drumfirst_pressed_time)< SHORTTAPTIME)
					{
						Drumfirst_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if((Time - Drumfirst_pressed_time) > LONGTAPTIME)
					{
						konb_state = 0;
					}
				}
			}
			else if(konb_state == 4)
			{
				if(pState->Pressed == 1)
				{
					if(x_temp < ( pState->x))
					{
						x_temp = pState->x;
					    send_msg = MSG_ADD;
					}
					else if(x_temp > ( pState->x))
					{
						x_temp =  pState->x;
						send_msg = MSG_SUB;
					}
					is_para_slide = 1;
				}
				else if(pState->Pressed == 0)
				{
					konb_state = 0;
					is_para_slide = 0;			
				}
			}
		}
		else
		{
			if(pState->Pressed == 1)
			{
				konb_state = 1;
				x_temp = pState->x;
				Drumfirst_pressed_time = GetSysTime();
			}
			else
			{
				konb_state = 0;
			}
		}
		if(send_msg!=0xff)
		{
			if((pState->x>=DrumFocusRectXY_mapped[konb_id][0])
				&&(pState->x<=DrumFocusRectXY_mapped[konb_id][2]))
			{
				TouchUserMsg.Data.v = (pState->x-DrumFocusRectXY_mapped[konb_id][0])*100/(DrumFocusRectXY_mapped[konb_id][2]-DrumFocusRectXY_mapped[konb_id][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if((pState->x < DrumFocusRectXY_mapped[konb_id][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if((pState->x > DrumFocusRectXY_mapped[konb_id][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_1+send_msg+konb_id*4;
			if(WM_GetActiveWindow()==hWin_Drum)
			{
				WM_SendMessage(hWin_Drum, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;

	return 0;
}

static int _DrawSkinFlex_DRUMBTN(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	 char acBuffer[20];
	 GUI_RECT Rect;
	 switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_BACKGROUND:

	GUI_SetColor(SetUserColor(COLOR_BK));
	GUI_FillRect(pDrawItemInfo->x0, pDrawItemInfo->y0, pDrawItemInfo->x1, pDrawItemInfo->y1);		

	break;
	case WIDGET_ITEM_DRAW_TEXT:
	BUTTON_GetText(pDrawItemInfo->hWin, acBuffer, sizeof(acBuffer));
	GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT_SPECIAL2));
	GUI_SetFont(BUTTON_GetFont(pDrawItemInfo->hWin));
	GUI_SetTextMode(GUI_TM_TRANS);
	Rect.x0 = pDrawItemInfo->x0 ;
	Rect.y0 = pDrawItemInfo->y0-9;
	Rect.x1 = pDrawItemInfo->x1;
	Rect.y1 = pDrawItemInfo->y1;
	GUI_DispStringInRect(acBuffer, &Rect,GUI_TA_HCENTER);
	break;
	default:
	 return BUTTON_DrawSkinFlex(pDrawItemInfo);
	 }
	 return 0;
}

uint8_t Str34(uint32_t val, uint8_t *buff)
{
	uint8_t inx=0;
	inx=0;
	int j=0;
	j= val + 1;

	if (j >= 0 && j < 10)
	{
		inx = 0;
		buff[inx] = '0';inx++;
		buff[inx] = j+'0';inx++;
		buff[inx] = '.';inx++;
		buff[inx] = ' ';inx++;
	}
	else if (j >= 10 && j < 100)
	{
		inx = 0;
		buff[inx] = (j / 10)+'0';inx++;
		buff[inx] = (j % 10)+'0';inx++;
		buff[inx] = '.';inx++;
		buff[inx] = ' ';inx++;
	}
	else if (j >= 100 && j < 1000)
	{
		inx = 0;
		buff[inx] = (j / 100)+'0';inx++;
		buff[inx] = ((j % 10)/10)+'0';inx++;
		buff[inx] = (j % 10)+'0';inx++;
		buff[inx] = '.';inx++;
		buff[inx] = ' ';inx++;
	}
	return inx;
}

void DrumDataChangeFunc(uint8_t DataIndex,uint8_t Flag)
{
    uint16_t DrumVol;
    uint16_t DrumSync;
    uint16_t TempVol;
    uint16_t BpmVal;

   switch(DataIndex)
    {
        case 0:
            GetDrumBpmVal(&BpmVal);
            if(Flag == 1)
            {
                if(BpmVal > 40)
                {
                  BpmVal--;  
                }
            }
            else if(Flag == 2)
            {
               if(BpmVal < 250)
                {
                  BpmVal++;  
                } 
            }
            GetBpmSync(&DrumSync);
            if(DrumSync == 0)
            {
                SetDrumBpmVal(BpmVal);
            }
            else
            {
                SetTapTemmpoVal((uint16_t)((float)(60000.f/BpmVal)+0.5f));
            }
            break;
        case 1:
            GetDrumVol(&DrumVol);
            TempVol = (uint16_t)((float)DrumVol*99/255+0.5f);
            if(Flag == 1)
            {
                if(TempVol > 0)
                {
                  TempVol--;  
                }
            }
            else if(Flag == 2)
            {
                if(TempVol < 99)
                {
                  TempVol++;  
                }
            }								
			DrumVol = (uint16_t)((float)(TempVol)*255/99);
            SetDrumVol(DrumVol);
            break;
        default:
            break;
    }
}

static void _cbDialog(WM_MESSAGE * pMsg)
{
	int     NCode;
	int     Id;
	uint16_t DrumType;
	uint8_t  Drumonoff;
	uint8_t buff[64];
	uint8_t name1_cnt,name2_cnt;
	uint16_t para;
	int Sel;
	uint16_t DrumSync;
    uint8_t i;

	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:
		hItem = pMsg->hWin;
		DrumReDrawFlag = 0xff;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_0);
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_1);
		BUTTON_SetFont(hItem, &GUI_FontHotone_Ampero_Drum_on_off);
		BUTTON_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		BUTTON_SetSkin(hItem, _DrawSkinFlex_DRUMBTN);
		if (Drumonoff == 1)
		{
			BUTTON_SetText(hItem, "3");
		}
		else if (Drumonoff == 0)
		{
			BUTTON_SetText(hItem, "2");
		}

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_0);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		TEXT_SetText(hItem, LoadString(STATIC_STR_MAIN_DRUM));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_1);
		TEXT_SetText(hItem, LoadString(STATIC_STR_DRUM_TMEPO));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_2);
		TEXT_SetText(hItem, LoadString(STATIC_STR_VOL));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_3);
		TEXT_SetText(hItem, LoadString(STATIC_STR_DRUM_SYNC));
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		GetDrumType(&DrumType);
		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_4);
		memset(buff, 0, 64);
		name1_cnt = 0;
		name2_cnt = Str34(DrumType, buff);
		while(Drum[DrumType][name1_cnt])
		{
			buff[name2_cnt] = Drum[DrumType][name1_cnt];
			name2_cnt++;
			name1_cnt++;
		}
		TEXT_SetText(hItem, (const char*)buff);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetTextAlign(hItem, GUI_TA_VCENTER);
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);
		WM_GetWindowRectEx(hItem, &list_rect);
		SWIPELIST_SetFont(hItem, SWIPELIST_FI_ITEM_HEADER, &GUI_Fontmp100ENCNRegular34);
		SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_UNSEL, SetUserColor(COLOR_LIST2_UNSEL));
		SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_SEL, SetUserColor(COLOR_LIST2_FOCUS));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_UNSEL,  SetUserColor(COLOR_TEXT_DARK));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_SEL, SetUserColor(COLOR_TEXT_DEEPDARK));
		SWIPELIST_SetTextColor(hItem, LISTBOX_CI_SELFOCUS, SetUserColor(COLOR_TEXT_DEEPDARK));

		for (int i = 0; i < 100;i++)
		{
			name1_cnt=0;
			name2_cnt = Str34(i, buff);
			while(Drum[i][name1_cnt])
			{
				buff[name2_cnt] = Drum[i][name1_cnt];
				name2_cnt++;
				name1_cnt++;
			}
			buff[name2_cnt] = Drum[i][name1_cnt];
			SWIPELIST_AddItem(hItem, (const char*)buff, 60);
		}

		SWIPELIST_SetScrollPos(hItem,(DrumType*60));

		break;
	case WM_PAINT:
		GUI_SetColor(SetUserColor(COLOR_SEL_LINE));
		GUI_FillCircle(440, 110,7);
		GUI_DrawLine(Line3XY[0], Line3XY[1], Line3XY[2], Line3XY[3]);
        for(i = 0;i<4;i++)
        {
            GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
            GUI_DrawRoundedRect(DrumFocusRectXY[i][0], DrumFocusRectXY[i][1], DrumFocusRectXY[i][2], DrumFocusRectXY[i][3],3);
        }
		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) {
		case ID_SWIPELIST_0:
		switch (NCode)
		{
		case WM_NOTIFICATION_CLICKED:
			is_swipelist_slide = 1;
			break;
		case WM_NOTIFICATION_RELEASED:
			is_swipelist_slide = 0;

			hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);
			Sel = SWIPELIST_GetReleasedItem(hItem);
			SetDrumType(Sel);
			break;
		case WM_NOTIFICATION_SEL_CHANGED:
			is_swipelist_slide = 0;
			break;
		}
		break;
		case ID_BUTTON_0:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:
				break;
			case WM_NOTIFICATION_RELEASED:

				DRUM_BackState = NORMAL_WORKING_STATE;
				break;
			}
			break;
		case ID_BUTTON_1:
			switch (NCode)
			{
			case WM_NOTIFICATION_CLICKED:

				break;
			case WM_NOTIFICATION_RELEASED:
				GetDrumONOFF(&Drumonoff);
				if(Drumonoff==0)
				{
					Drumonoff=1;
				}
				else
				{
					Drumonoff=0;
				}
				DrumONOFF(Drumonoff);
				break;
			}
			break;
		}
		break;

		case MY_MESSAGE_1:
		case MY_MESSAGE_5:
		case MY_MESSAGE_9:
			Drum_touchClickMsg.curPlaceX = Drum_State.x;
			if(pMsg->MsgId == MY_MESSAGE_1)
			{
				uint16_t BpmVal;
				GetDrumBpmVal(&BpmVal);
				Drum_touchClickMsg.leftPointX = 33;
				Drum_touchClickMsg.touchLength = 220;
				Drum_touchClickMsg.curValue = BpmVal;
				Drum_touchClickMsg.maxSetValue = 250;
				Drum_touchClickMsg.minSetValue = 40;
				BpmVal = TouchClickChangeQAKvalueFunc(Drum_touchClickMsg);

				GetBpmSync(&DrumSync);
				if(DrumSync == 0)
				{
					SetDrumBpmVal(BpmVal);
				}
				else
				{
					SetTapTemmpoVal((uint16_t)((float)(60000.f/BpmVal)+0.5f));
				}
			}
			else if(pMsg->MsgId == MY_MESSAGE_5)
			{
				uint16_t DrumVol;
				GetDrumVol(&DrumVol);
				uint16_t TempVol = (uint16_t)((float)DrumVol*99/255+0.5f);
				Drum_touchClickMsg.leftPointX = 290;
				Drum_touchClickMsg.touchLength = 220;
				Drum_touchClickMsg.curValue = TempVol;
				Drum_touchClickMsg.maxSetValue = 99;
				Drum_touchClickMsg.minSetValue = 0;
				TempVol = TouchClickChangeQAKvalueFunc(Drum_touchClickMsg);
				DrumVol = (uint16_t)((float)(TempVol)*255/99);
				SetDrumVol(DrumVol);
			}
			else if(pMsg->MsgId == MY_MESSAGE_9)
			{
 				GetBpmSync(&DrumSync);
                if(DrumSync == 0)
                {
                    SetBpmSync(1);
				}
                else
                {
                    SetBpmSync(0);
                }
			}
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
			if((pMsg->MsgId == MY_MESSAGE_3)||(pMsg->MsgId == MY_MESSAGE_4))
			{
				para=(250 - 40)*pMsg->Data.v/100+40;
				GetBpmSync(&DrumSync);
				if(DrumSync == 0)
				{
					SetDrumBpmVal(para);
				}
				else
				{
					SetTapTemmpoVal((uint16_t)((float)(60000.f/para)+0.5f));
				}
			}
			if((pMsg->MsgId == MY_MESSAGE_7)||(pMsg->MsgId == MY_MESSAGE_8))
			{
				para=255*pMsg->Data.v/100;
				SetDrumVol(para);
			}
			if((pMsg->MsgId == MY_MESSAGE_11)||(pMsg->MsgId == MY_MESSAGE_12))
			{
				if (pMsg->Data.v<50)
				{
					SetBpmSync(0);
				}
				else if (pMsg->Data.v>=50)
				{
					SetBpmSync(1);
				}
			}
		break;	
	default:
		WM_DefaultProc(pMsg);
		break;
	}
}

void DrumWork1ms(void)
{
	uint16_t DrumType;
	uint16_t BpmVal;
	uint16_t DrumVol;
	uint8_t  Drumonoff;
	uint16_t  synconoff;
	static uint16_t DrumType_pre;
	static uint16_t BpmVal_pre;
	static uint16_t DrumVol_pre;
	static uint8_t  Drumonoff_pre;
	static uint16_t  synconoff_pre;
	static uint8_t buff[64];
	uint8_t name1_cnt,name2_cnt;
	char bpmval[10], drumvol[10];
	WM_SelectWindow(hWin_Drum);
	DrumTouchUserFunc(&Drum_State);

	GetDrumType(&DrumType);
	if(DrumType_pre!=DrumType)
	{
		DrumType_pre=DrumType;
		hItem = WM_GetDialogItem(hWin_Drum, ID_TEXT_4);
		name1_cnt = 0;
		name2_cnt  = Str34(DrumType, buff);
		while(Drum[DrumType][name1_cnt])
		{
			buff[name2_cnt] = Drum[DrumType][name1_cnt];
			name2_cnt++;
			name1_cnt++;
		}
		TEXT_SetText(hItem, (const char*)buff);
		memset(buff, 0, 64);
	}

	GetDrumBpmVal(&BpmVal);
	if((BpmVal_pre!=BpmVal)||(DrumReDrawFlag == 0xff))
	{
		BpmVal_pre = BpmVal;
		myitoa(BpmVal, bpmval, 10);
		strcat(bpmval, "BPM");
		hItem = WM_GetDialogItem(hWin_Drum, ID_PROGBAR_0);
		PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		PROGBAR_SetMinMax(hItem, 40, 250);
		PROGBAR_SetValue(hItem, BpmVal);
		PROGBAR_SetText(hItem, bpmval);
		PROGBAR_SetTextPos(hItem, 0, 0);
	}

	GetDrumVol(&DrumVol);
	if((DrumVol_pre!=DrumVol)||(DrumReDrawFlag == 0xff))
	{
		DrumVol_pre=DrumVol;
		DrumVol=(uint16_t)((float)DrumVol*99/255+0.5f);
		myitoa(DrumVol, drumvol, 10);
		hItem = WM_GetDialogItem(hWin_Drum, ID_PROGBAR_1);
		PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		PROGBAR_SetMinMax(hItem, 0, 99);
		PROGBAR_SetValue(hItem, DrumVol);
		PROGBAR_SetText(hItem, drumvol);
	}

	GetBpmSync(&synconoff);
	if((synconoff_pre!=synconoff)||(DrumReDrawFlag == 0xff))
	{
		synconoff_pre=synconoff;
		hItem = WM_GetDialogItem(hWin_Drum, ID_PROGBAR_2);
		PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		PROGBAR_SetMinMax(hItem, 0, 1);
		PROGBAR_SetValue(hItem, synconoff);
		if(synconoff == 0)
		{
			PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
		}
		else
		{
			PROGBAR_SetText(hItem, LoadString(STATIC_STR_ON));
		}
	}
	GetDrumONOFF(&Drumonoff);
	if((Drumonoff_pre != Drumonoff)||(DrumReDrawFlag == 0xff))
	{
		Drumonoff_pre = Drumonoff;
		if (Drumonoff == 1)
		{
			hItem = WM_GetDialogItem(hWin_Drum, ID_BUTTON_1);
			BUTTON_SetText(hItem, "3");
		}
		else if (Drumonoff == 0)
		{
			hItem = WM_GetDialogItem(hWin_Drum, ID_BUTTON_1);
			BUTTON_SetText(hItem, "2");
		}
	}

	DrumReDrawFlag = 0;
	Wah_ONOFF();
	GUI_Exec();
	if(DRUM_BackState != DRUM_WORK_STATE)
	{
		StateSele(DRUM_BackState);
		DRUM_BackState = DRUM_WORK_STATE;
	}
}

void DrumWorkInit(void)
{
	para_rect.x0 = DrumFocusRectXY[1][0];
	para_rect.y0 = DrumFocusRectXY[1][1];
	para_rect.x1 = DrumFocusRectXY[3][2];
	para_rect.y1 = DrumFocusRectXY[3][3];

	DrumReDrawFlag = 0xff;
	hWin_Drum = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	GUI_Exec();
}

void DrumWorkDeInit(void)
{
	GUI_EndDialog(hWin_Drum, 0);
}

uint32_t DrumWorkProcess(void * Message, uint8_t flag)
{
	t_msg *msg = ((t_msg *)Message);

	if (msg->u64.type == TOUCH_TYPE)
	{
		Drum_State.x = ((int)(msg->u64.time & 0x0000ffff));
		Drum_State.y = 480 - (int)(msg->u64.time >> 16);
		Drum_State.Pressed = msg->u64.val;
		Drum_State.Layer = msg->u64.spec;

		if (is_swipelist_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(Drum_State.x), (uint32_t *)&(Drum_State.y), list_rect.x0, list_rect.y0, list_rect.x1, list_rect.y1);
		}
		else if (is_para_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(Drum_State.x), (uint32_t *)&(Drum_State.y), para_rect.x0, para_rect.y0, para_rect.x1, para_rect.y1);
		}

		GUI_TOUCH_StoreStateEx(&Drum_State);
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

	EXP_Process(msg);
	FS_Process(msg);
	return 0;
}
