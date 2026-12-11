/*
 * 编辑脚钉控制分配和表情踏板的控制目标。
 * Edits footswitch assignments and expression pedal targets.
 */

#include "ctrl_exp_settings.h"

#ifdef AMPERO_FLEX_PRIMARY
#include "flexible_preset.h"
#include "flexible_preset_screen.h"
#include "ui_text_and_theme.h"
#include <stdio.h>
#include <string.h>

enum {
    FC_BACK=GUI_ID_USER+1, FC_SAVE, FC_EXP, FC_STATUS, FC_TITLE,
    FC_CTRL, FC_QUICK=FC_CTRL+3, FC_ROW=FC_QUICK+3, FC_PREV=FC_ROW+12,
    FC_NEXT, FC_HEEL, FC_TOE, FC_CURVE
};
enum { FC_MENU, FC_SLOT, FC_CTRL_ACTION, FC_PARAM, FC_RANGE };
enum { FC_STAY, FC_EXIT, FC_HOME1 };
static unsigned pending;
static WM_HWIN ctrl_win;
static uint32_t visible_buttons, wanted_buttons;
_Static_assert(FC_CURVE-FC_BACK<32,"CTRL/EXP button mask too small");
static unsigned page, group, picked, offset, patch;
static int ready;
static FlexWireChain fc;
static const GUI_WIDGET_CREATE_INFO fc_layout[] = {
    {WINDOW_CreateIndirect,"",GUI_ID_USER,0,0,800,480,0,0,0}
};

static WM_HWIN fc_item(int id){return WM_GetDialogItem(ctrl_win,id);}
static void fc_label(int id,const char *s){BUTTON_SetText(fc_item(id),s);}
static uint32_t fc_bit(int id){return 1u<<(id-FC_BACK);}
static void fc_show(int id,int visible)
{
    if(visible) wanted_buttons|=fc_bit(id);
}
static void fc_sync_buttons(void)
{
    /* Keep shared buttons visible across pages. Only changed visibility
     * requires a window-manager lookup and invalidation. */
    uint32_t changed=visible_buttons^wanted_buttons;
    visible_buttons=wanted_buttons;
    for(int id=FC_BACK;changed;++id,changed>>=1) {
        if(!(changed&1u)) continue;
        if(visible_buttons&fc_bit(id)) WM_ShowWindow(fc_item(id));
        else WM_HideWindow(fc_item(id));
    }
}
static void fc_button(WM_HWIN h,int id,int x,int y,int w,int height,const char *s)
{
    WM_HWIN b=BUTTON_CreateEx(x,y,w,height,h,WM_CF_SHOW,0,id);
    visible_buttons|=fc_bit(id);
    BUTTON_SetText(b,s);
    FlexScreenStyleButton(b);
}
static void fc_text(WM_HWIN h,int id,int y,int height)
{
    WM_HWIN w=TEXT_CreateEx(8,y,784,height,h,WM_CF_SHOW,0,id,"");
    TEXT_SetTextAlign(w,GUI_TA_HCENTER|GUI_TA_VCENTER);
    TEXT_SetFont(w,GUI_FONT_24_ASCII);
    TEXT_SetTextColor(w,SetUserColor(COLOR_TEXT_LIGHT));
}
static void fc_range_label(int id)
{
    const char *curves[]={"Linear","Exponential","Logarithmic"};
    if(id==FC_CURVE) {
        const unsigned curve=fc.assign.exp_target>>4;
        fc_label(id,curve<FLEX_EXP_COUNT?curves[curve]:"Linear");
    } else {
        char b[16];
        if(id==FC_HEEL) snprintf(b,sizeof b,"Heel %u%%",fc.assign.heel);
        else snprintf(b,sizeof b,"Toe %u%%",fc.assign.toe);
        fc_label(id,b);
    }
}
static void fc_refresh(const char *status)
{
    char b[80];
    wanted_buttons=fc_bit(FC_BACK);
    fc_show(FC_EXP,page==FC_MENU && ready);
    fc_show(FC_SAVE,page==FC_MENU && ready && FlexPrimaryCurrentWritable());
    unsigned t=fc.assign.exp_target&15u;
    const char *titles[]={"Free Chain  |  CTRL / EXP","Choose a slot","Choose an action","Choose an EXP parameter","EXP range"};
    TEXT_SetText(fc_item(FC_TITLE),titles[page]);
    if(!ready) status="No active Free Chain patch.";
    else if(page==FC_MENU) {
        for(unsigned i=0;i<3;++i){
            unsigned v=fc.assign.ctrl[i],slot=v&15u;
            if(slot && slot<=FLEX_WIRE_SLOTS)
                snprintf(b,sizeof b,"CTRL %u\n%u: %s",i+1,slot,v>=FLEX_CTRL_LEARN?"LEARN":"On / Off");
            else snprintf(b,sizeof b,"CTRL %u\nUnassigned",i+1);
            fc_label(FC_CTRL+i,b);fc_show(FC_CTRL+i,1);
            unsigned k;
            if(FlexQuickResolve(&fc,i,&slot,&k))
                snprintf(b,sizeof b,"Home %u\n%u: %.40s",i+1,slot+1,FlexPresetKnobName(&fc.slots[slot],k));
            else snprintf(b,sizeof b,"Home %u\nAssign",i+1);
            fc_label(FC_QUICK+i,b);fc_show(FC_QUICK+i,1);
        }
        if(t && t<=FLEX_WIRE_SLOTS)
            snprintf(b,sizeof b,"EXP  |  %u: %.40s",t,FlexPresetKnobName(&fc.slots[t-1],fc.assign.exp_knob));
        else snprintf(b,sizeof b,"EXP  |  %s",t==FLEX_EXP_VOLUME?"Volume":"Unassigned");
        fc_label(FC_EXP,b);
    } else if(page==FC_SLOT) {
        for(unsigned i=0;i<FLEX_WIRE_SLOTS;++i) {
            const FlexWireSlot *s=&fc.slots[i];
            if(s->category==FLEX_WIRE_EMPTY ||
               (group==3 && !FlexQuickKnobCount(s))) continue;
            char model[53];
            FlexScreenModelLabel(s,model,sizeof model);
            snprintf(b,sizeof b,"%u: %.46s",i+1,model);
            fc_label(FC_ROW+i,b);fc_show(FC_ROW+i,1);
        }
        fc_label(FC_ROW+9,"Unassign");fc_show(FC_ROW+9,1);
        if(group==3) {
            fc_label(FC_ROW+10,"Volume");fc_show(FC_ROW+10,1);
            if(t){fc_label(FC_ROW+11,"Range / curve");fc_show(FC_ROW+11,1);}
        }
    } else if(page==FC_CTRL_ACTION) {
        fc_label(FC_ROW,"On / Off");fc_show(FC_ROW,1);
        const FlexWireSlot *s=&fc.slots[picked];
        if(FlexLearnKnob(s->category,s->model)<FlexQuickKnobCount(s)){
            fc_label(FC_ROW+1,"Start LEARN");fc_show(FC_ROW+1,1);
        }
    } else if(page==FC_PARAM) {
        const FlexWireSlot *s=&fc.slots[picked];
        unsigned n=FlexQuickKnobCount(s);
        for(unsigned i=0;i<12 && offset+i<n;++i) {
            if(!FlexIsExpressionKnob(s,offset+i)) continue;
            fc_label(FC_ROW+i,FlexPresetKnobName(s,offset+i));fc_show(FC_ROW+i,1);
        }
        fc_show(FC_PREV,offset!=0);fc_show(FC_NEXT,offset+12<n);
    } else if(page==FC_RANGE) {
        fc_range_label(FC_HEEL);fc_range_label(FC_TOE);fc_range_label(FC_CURVE);
        for(int i=0;i<4;++i)fc_show(FC_ROW+i,1);
        fc_label(FC_ROW,"Heel -5");fc_label(FC_ROW+1,"Heel +5");
        fc_label(FC_ROW+2,"Toe -5");fc_label(FC_ROW+3,"Toe +5");
        fc_show(FC_HEEL,1);fc_show(FC_TOE,1);fc_show(FC_CURVE,1);
    }
    fc_sync_buttons();
    TEXT_SetText(fc_item(FC_STATUS),status);
}
static void fc_callback(WM_MESSAGE *m)
{
    if(m->MsgId==WM_INIT_DIALOG) {
        ctrl_win=m->hWin;
        visible_buttons=0;
        WINDOW_SetBkColor(ctrl_win,SetUserColor(COLOR_BK));
        fc_text(ctrl_win,FC_TITLE,62,42);fc_text(ctrl_win,FC_STATUS,430,48);
        TEXT_SetFont(fc_item(FC_STATUS),GUI_FONT_20_ASCII);
        fc_button(ctrl_win,FC_BACK,8,4,176,56,"Back");
        fc_button(ctrl_win,FC_SAVE,568,4,224,56,"Save patch");
        fc_button(ctrl_win,FC_EXP,8,326,784,70,"EXP");
        for(unsigned i=0;i<3;++i) {
            fc_button(ctrl_win,FC_CTRL+i,8+262*i,116,252,91,"CTRL");
            fc_button(ctrl_win,FC_QUICK+i,8+262*i,221,252,91,"Home");
        }
        for(unsigned i=0;i<12;++i)
            fc_button(ctrl_win,FC_ROW+i,8+396*(i%2),110+46*(i/2),388,43,"");
        fc_button(ctrl_win,FC_PREV,8,386,260,40,"Previous");
        fc_button(ctrl_win,FC_NEXT,532,386,260,40,"Next");
        fc_button(ctrl_win,FC_HEEL,8,219,388,56,"");
        fc_button(ctrl_win,FC_TOE,404,219,388,56,"");
        fc_button(ctrl_win,FC_CURVE,8,290,784,66,"Linear");
        uint16_t f;
        GetFS_Fun(FSNUM_FS1TAP,&f);
        fc_refresh(f==FS_PATCH_DEC?"Left hold: Patch / CTRL 1. Save patch to keep changes.":
                                   "Left CTRL mode requires the default Patch- switch assignment.");
        return;
    }
    if(m->MsgId!=WM_NOTIFY_PARENT || m->Data.v!=WM_NOTIFICATION_RELEASED){
        WM_DefaultProc(m);return;
    }
    const int id=WM_GetId(m->hWinSrc);
    if(pending || id<FC_BACK || id>FC_CURVE || !(visible_buttons&fc_bit(id))) return;
    if(id==FC_BACK) {
        if(page==FC_MENU){pending=FC_EXIT;return;}
        page=page==FC_CTRL_ACTION || page==FC_PARAM || page==FC_RANGE?FC_SLOT:FC_MENU;
        fc_refresh("Choose a control or go back.");return;
    }
    if(!ready || patch!=GetBankNum()) return;
    if(id==FC_SAVE && page==FC_MENU) {
        if(FlexPrimaryGetDraft(&fc)==FLEX_WIRE_OK && FlexPrimarySaveCurrent(&fc)==FLEX_WIRE_OK)
            fc_refresh("Patch saved.");
        else fc_refresh("Could not save this patch.");
        return;
    }
    if(page==FC_MENU && id>=FC_QUICK && id<FC_QUICK+3) {
        pending=FC_HOME1+(id-FC_QUICK);return;
    }
    FlexAssignments a=fc.assign;
    int change=0,range_label=0;
    unsigned row=(unsigned)(id-FC_ROW);
    const char *note="Choose a slot or unassign.";
    switch(page) {
    case FC_MENU:
        if(id==FC_EXP){group=3;page=FC_SLOT;}
        else if(id>=FC_CTRL && id<FC_CTRL+3){group=id-FC_CTRL;page=FC_SLOT;}
        else return;
        break;
    case FC_SLOT:
        if(row<9 && fc.slots[row].category!=FLEX_WIRE_EMPTY) {
            if(group==3 && !FlexQuickKnobCount(&fc.slots[row])) return;
            picked=row;offset=0;page=group==3?FC_PARAM:FC_CTRL_ACTION;
            note=group==3?"LEARN is a footswitch action, not an EXP target.":"Choose On / Off or Start LEARN.";
        } else if(row==9) {
            if(group==3)a.exp_target=a.exp_knob=a.heel=a.toe=0;else a.ctrl[group]=0;
            page=FC_MENU;change=1;
        } else if(group==3 && row==10) {
            if((a.exp_target&15u)!=FLEX_EXP_VOLUME){a.exp_target=FLEX_EXP_VOLUME;a.exp_knob=0;a.heel=0;a.toe=100;change=1;}
            page=FC_RANGE;
        } else if(group==3 && row==11 && (a.exp_target&15u)) page=FC_RANGE;
        else return;
        break;
    case FC_CTRL_ACTION:
        if(row>1) return;
        if(row && FlexLearnKnob(fc.slots[picked].category,fc.slots[picked].model)>=
                  FlexQuickKnobCount(&fc.slots[picked])) return;
        a.ctrl[group]=picked+1+(row?FLEX_CTRL_LEARN:0);change=1;page=FC_MENU;
        break;
    case FC_PARAM:
        if(id==FC_PREV && offset>=12)offset-=12;
        else if(id==FC_NEXT && offset+12<FlexQuickKnobCount(&fc.slots[picked]))offset+=12;
        else if(row<12 && FlexIsExpressionKnob(&fc.slots[picked],offset+row)) {
            a.exp_target=picked+1;a.exp_knob=offset+row;a.heel=0;a.toe=100;
            change=1;page=FC_RANGE;
        } else return;
        break;
    case FC_RANGE:
        range_label=id==FC_CURVE?FC_CURVE:row<2?FC_HEEL:FC_TOE;
        if(id==FC_CURVE)a.exp_target=(((a.exp_target>>4)+1)%FLEX_EXP_COUNT)*16+(a.exp_target&15u);
        else if(row<4){
            uint8_t *v=row<2?&a.heel:&a.toe;
            int p=*v+(row%2?5:-5);
            if(p<0) p=0;
            if(p>100) p=100;
            if(*v==p) return;
            *v=p;
        } else return;
        change=1;
        break;
    default:return;
    }
    if(change) {
        if(FlexPrimarySetAssignments(&a)==FLEX_WIRE_OK) {
            fc.assign=a;
            if(group==3) EXPProcess(GetADVal(EXPADC2_4),1);
            note=FlexPrimaryCurrentWritable()?"Applied. Save patch to keep assignments.":"Factory patch: changes are temporary.";
        } else note="Assignment not available.";
    }
    if(range_label) {
        fc_range_label(range_label);
        TEXT_SetText(fc_item(FC_STATUS),note);
    } else fc_refresh(note);
}

void CTRL_EXP_SetInit(void)
{
    page=FC_MENU;
    pending=FC_STAY;
    patch=GetBankNum();
    ready=FlexPrimaryGetDraft(&fc)==FLEX_WIRE_OK;
    ctrl_win=GUI_CreateDialogBox(fc_layout,GUI_COUNTOF(fc_layout),fc_callback,WM_HBKWIN,0,0);
    GUI_Exec();
}
void CTRL_EXP_SetDeInit(void){if(ctrl_win){WM_HWIN h=ctrl_win;ctrl_win=0;GUI_EndDialog(h,0);}}
void CTRL_EXP_Set1ms(void)
{
    if(!ctrl_win || patch!=GetBankNum()){StateSele(NORMAL_WORKING_STATE);return;}
    GUI_Exec1();
    /* StateSele destroys this dialog and can run GUI_Exec recursively.
     * Finish the release notification first, as on the Home screen. */
    unsigned action=pending;
    pending=FC_STAY;
    if(action==FC_EXIT || patch!=GetBankNum()) StateSele(NORMAL_WORKING_STATE);
    else if(action>=FC_HOME1) {
        FlexScreenRequestHome(action-FC_HOME1,1);
        StateSele(EDAT_WORK_STATE);
    }
}
uint32_t CTRL_EXP_SetProcess(void *Message,uint8_t flag)
{
    (void)flag;
    t_msg *msg=(t_msg *)Message;
    if(msg->u64.type==TOUCH_TYPE) {
        GUI_PID_STATE p={0};
        p.x=msg->u64.time&0xffffu;p.y=480-(msg->u64.time>>16);
        p.Pressed=msg->u64.val;p.Layer=msg->u64.spec;
        GUI_TOUCH_StoreStateEx(&p);return 1;
    }
    if(msg->u64.type==ADC_TYPE) {
        if(msg->u64.id==EXPADC2_4) EXPProcess(msg->u64.spec,1);
        else if(msg->u64.id==VOL_ADC0_3) SetGlobalVol(msg->u64.spec);
        else return 0;
        return 1;
    }
    FS_Process(msg);
    return 0;
}
#else


static uint8_t is_para_slide = 0;
static GUI_RECT para_rect;

WM_HWIN hWin_Set;
#define ID_WINDOW_0 (GUI_ID_USER + 0x00)

#define ID_BUTTON_Back (GUI_ID_USER + 0x01)
#define ID_BUTTON_Save (GUI_ID_USER + 0x02)
#define ID_BUTTON_L_Arrow (GUI_ID_USER + 0x03)
#define ID_BUTTON_R_Arrow (GUI_ID_USER + 0x04)
#define ID_BUTTON_NonSense (GUI_ID_USER + 0x05)

#define ID_TEXT_Preset_Name (GUI_ID_USER + 0x10)
#define ID_TEXT_Para0_Name (GUI_ID_USER + 0x11)
#define ID_TEXT_Para1_Name (GUI_ID_USER + 0x12)
#define ID_TEXT_Para2_Name (GUI_ID_USER + 0x13)

#define ID_PROGBAR_Para0 (GUI_ID_USER + 0x21)
#define ID_PROGBAR_Para1 (GUI_ID_USER + 0x22)
#define ID_PROGBAR_Para2 (GUI_ID_USER + 0x23)

#define ID_LISTBOX_0 (GUI_ID_USER + 0x30)
#define ID_LISTBOX_1 (GUI_ID_USER + 0x31)
#define ID_SWIPELIST_0 (GUI_ID_USER + 0x32)

#define MY_MESSAGE_Para0_Tap (WM_USER + 0)
#define MY_MESSAGE_Para0_DoubleClick (WM_USER + 1)
#define MY_MESSAGE_Para0_SlideAdd (WM_USER + 2)
#define MY_MESSAGE_Para0_SlideSub (WM_USER + 3)
#define MY_MESSAGE_Para1_Tap (WM_USER + 4)
#define MY_MESSAGE_Para1_DoubleClick (WM_USER + 5)
#define MY_MESSAGE_Para1_SlideAdd (WM_USER + 6)
#define MY_MESSAGE_Para1_SlideSub (WM_USER + 7)
#define MY_MESSAGE_Para2_Tap (WM_USER + 8)
#define MY_MESSAGE_Para2_DoubleClick (WM_USER + 9)
#define MY_MESSAGE_Para2_SlideAdd (WM_USER + 10)
#define MY_MESSAGE_Para2_SlideSub (WM_USER + 11)

#define CURSETTING_INDEX    0
#define QAP_INDEX           1
#define CTRL_INDEX          2
#define EXP1_INDEX          3
#define EXP2_INDEX          3

enum {
	LIST2SelIndex_exp_ctrl_object,
	LIST2SelIndex_exp_ctrl_range,
};
enum {
	DataIndex_para0 = 12,
	DataIndex_para1,
	DataIndex_para2,
	DataIndex_volume = 18,
};
enum {
	Konb_Paratype_max_algor = 9,
	Konb_Paratype_vol = 12,
	Konb_Paratype_tempo = 13,
	Konb_Paratype_none = 0xff,
};
enum {
	knob_target_none = 0,
	knob_target_vol = 10,
	knob_target_tempo = 11,
};
enum {
	CtrlExpFocusPage_volume = 4,
};
enum {
	CtrlExpFocusIndex_para0 = 12,
	CtrlExpFocusIndex_para1,
	CtrlExpFocusIndex_para2,
	CtrlExpFocusIndex_volume = 18,
};
enum {
	Flag_sub = 1,
	Flag_add = 2,
};
enum {
	EXP_Paratype_min_algor = 0,
	EXP_Paratype_max_algor = 8,
	EXP_Paratype_none = 0xff,
};
enum {
	exp_target_none = 0,
	exp_target_algor_FX1,
	exp_target_algor_FX2,
	exp_target_algor_AMP,
	exp_target_algor_NR,
	exp_target_algor_IR,
	exp_target_algor_EQ,
	exp_target_algor_FX3,
	exp_target_algor_DLY,
	exp_target_algor_RVB,
};

static const char *AlgorithmModule[] =
{
	"FX1", "FX2", "AMP", "NR", "CAB", "EQ", "FX3", "DLY", "RVB","VOLUME","OFF"
};
static const char *AlgorithmModule1[] =
{
	"FX1 ", "FX2 ", "AMP ", "NR ", "CAB ", "EQ ", "FX3 ", "DLY ", "RVB "
};

static char *AddPageNum(char *s,const char*s2,uint8_t index)	
{
	strcpy(s, s2);
	if(index == 0)
	{
		strcat(s, " 1");
	}
	else if(index == 1)
	{
		strcat(s, " 2");
	}
	else if(index == 2)
	{
		strcat(s, " 3");
	}
	else if(index == 3)
	{
		strcat(s, " 4");
	}
	return s;
}

static const uint16_t CtrlExpFocusRectXY[5][4] =
{
	{10,368,10+88, 476},
	{103,368,103+190, 476},
	{305,368,305+190,476},
	{507,368,507+190,476},
	{702,368,702+88,476},
};

static const uint16_t CtrlExpListRect[2][4] =
{
	{20, 91, 20+362, 91+264},
	{383, 95, 383+382, 95+264}
};

static int _DrawSkinFlex_SWIPELIST(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	char  acBuffer[500];
	GUI_RECT Rect;
  switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_DRAW_TEXT:
    {
		SWIPELIST_GetText(pDrawItemInfo->hWin, pDrawItemInfo->ItemIndex,0,acBuffer, sizeof(acBuffer));		
		GUI_Clear();	
        GUI_SetColor(SetUserColor(COLOR_TEXT_LIGHT));
        GUI_SetFont(&GUI_Fontmp100ENCNRegular30);
		Rect.x0 = pDrawItemInfo->x0+10 ;
		Rect.y0 = pDrawItemInfo->y0;
		Rect.x1 = pDrawItemInfo->x1;
		Rect.y1 = pDrawItemInfo->y1;
        GUI_DispStringInRectWrap(acBuffer,&Rect,GUI_TA_LEFT,GUI_WRAPMODE_WORD);
    }
    break;
  default:
    return SWIPELIST_OwnerDraw(pDrawItemInfo);
  }
  return 0;
}

static void CurSettingListDisplay(WM_HWIN hWin,int ID)
{
	WM_HWIN hItem;
	int16_t i, j;
	char str[500];
	uint16_t CTRLMode[12] = {0};
	uint8_t display_cnt = 0;
	static uint16_t EXP_Paratype[4] = {0, 0, 0, 0};
	static uint16_t EXP_Effect[4] = {0, 0, 0, 0};
	static uint16_t EXP_ParaNum[4] = {0, 0, 0, 0};
	uint16_t Konb_Paratype = 0;
	uint16_t Konb_Effect = 0;
	uint16_t Konb_ParaNum = 0;
	uint16_t OFFON = 0;
	uint16_t EXPTarget;

	GetCTRLModeBit(0, CTRLMode);
	strcpy(str, LoadString(STATIC_STR_CTRL1_TRAGET));
	strcat(str, ": ");
	for (int i = 0; i < 9; i++)
	{
		if (CTRLMode[i] == 1)
		{
			strcat(str, (char *)AlgorithmModule1[i]);
		}
	}
	display_cnt = 0;
	strcat(str, "\n");
	GetCTRLModeBit(1, CTRLMode);
	strcat(str, LoadString(STATIC_STR_CTRL2_TRAGET));
	strcat(str, ": ");
	for (int i = 0; i < 9; i++)
	{
		if (CTRLMode[i] == 1)
		{
			strcat(str, (char *)AlgorithmModule1[i]);
		}
	}
	display_cnt = 0;
	strcat(str, "\n");
	GetCTRLModeBit(2, CTRLMode);
	strcat(str, LoadString(STATIC_STR_CTRL3_TRAGET));
	strcat(str, ": ");
	for (int i = 0; i < 9; i++)
	{
		if (CTRLMode[i] == 1)
		{
			strcat(str, (char *)AlgorithmModule1[i]);
		}
	}
	display_cnt = 0;
	for (i = 0; i <= 2; i++)
	{
		strcat(str, "\n");
		GetKnobControl((uint8_t)i, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);
		if (i == 0)
		{
			strcat(str, LoadString(STATIC_STR_QAP1_TARGET));
		}
		else if (i == 1)
		{
			strcat(str, LoadString(STATIC_STR_QAP2_TARGET));
		}
		else if (i == 2)
		{
			strcat(str, LoadString(STATIC_STR_QAP3_TARGET));
		}
		if (Konb_Paratype < 9)
		{
			GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);
			strcat(str, AlgorithmModule1[Konb_Paratype]);
			strcat(str, (char *)GetParaName(Konb_Paratype, Konb_Effect, Konb_ParaNum));
		}
		else if (Konb_Paratype == 12)
		{
			strcat(str, LoadString(STATIC_STR_VOL));
		}
		else if (Konb_Paratype == 13)
		{
			strcat(str, LoadString(STATIC_STR_TEMPO));
		}
		else if (Konb_Paratype == 0XFF)
		{
			strcat(str, LoadString(STATIC_STR_OFF));
		}
	}
	for (i = 1; i < 2; i++)
	{
		strcat(str, "\n");
		GetEXPControlAlgorTarget(i, EXP_Paratype, EXP_Effect, EXP_ParaNum);
		GetEXPControlTarget(1, &EXPTarget);

		if (i == 0)
		{
			strcat(str, LoadString(STATIC_STR_EXP1_TARGET));
		}
		else if (i == 1)
		{
			strcat(str, LoadString(STATIC_STR_EXP2_TARGET));
		}

		for (j = 0; j < 4; j++)
		{
			if (EXP_Paratype[j] < 9)
			{
				display_cnt++;

				GetAlgor(EXP_Paratype[j], EXP_Effect, &OFFON);
				strcat(str, AlgorithmModule1[EXP_Paratype[j]]);
				strcat(str, " ");
				strcat(str, (char *)GetParaName(EXP_Paratype[j], EXP_Effect[j], EXP_ParaNum[j]));
				strcat(str, "; ");
			}
		}
		if (EXPTarget == EXP_CONTROL_TYPE_VOL)
		{
			display_cnt++;
			strcat(str, LoadString(STATIC_STR_VOL));
			strcat(str, "; ");
		}
		if (display_cnt == 0)
		{
			strcat(str, LoadString(STATIC_STR_OFF));
		}
		display_cnt = 0;
	}
	hItem = WM_GetDialogItem(hWin, ID);
	SWIPELIST_AddItem(hItem, str, 380);
}

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] =
{
{ WINDOW_CreateIndirect, "Window", ID_WINDOW_0, 0, 0, 800, 480, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_Back,20, 0, 146,80, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "", ID_BUTTON_Save, 633, 0,146,80, 0, 0x0, 0 },

{ LISTBOX_CreateIndirect, "", ID_LISTBOX_0, 21, 92,360, 262, 0, 0x0, 0 },
{ LISTBOX_CreateIndirect, "", ID_LISTBOX_1, 384, 96, 380, 262, 0, 0x0, 0 },

{ SWIPELIST_CreateIndirect, "", ID_SWIPELIST_0, 384, 96, 380, 260, 0, 0x0, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_Preset_Name, 167, 8, 465, 80, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_Para0_Name, 108,370,180,40, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_Para1_Name, 310,370, 180,40, 0, 0x64, 0 },
{ TEXT_CreateIndirect, "Text", ID_TEXT_Para2_Name, 512, 370, 180,40, 0, 0x64, 0 },

{ PROGBAR_CreateIndirect, "", ID_PROGBAR_Para0, 108,420,180,50, 0, 0x0, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_Para1, 310, 420, 180,50, 0, 0x64, 0 },
{ PROGBAR_CreateIndirect, "", ID_PROGBAR_Para2, 512, 420, 180,50, 0, 0x64, 0},

{ BUTTON_CreateIndirect, "Button", ID_BUTTON_L_Arrow,  10, 368,88,108, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "Button", ID_BUTTON_R_Arrow, 702, 368,88,108, 0, 0x0, 0 },
{ BUTTON_CreateIndirect, "Button", ID_BUTTON_NonSense, 275, 400,250,50, 0, 0x0, 0 },
};

uint32_t CtrlExp_BackState = CTLR_EXP_SET_STATE;
uint8_t CtrlExpFocusIndex = 0;
uint8_t CtrlExpFocusIndex_pre = 0;
uint8_t CtrlExpFocusPage = 0;
uint8_t CtrlExpFocusPage_pre = 0;
uint8_t LIST1FocusIndex = 0xff;
uint8_t LIST2FocusIndex = 0xff;
uint8_t LIST1SelIndex = 0;
uint8_t LIST2SelIndex = 0;
uint8_t LIST1SelIndex_pre = 0xff;
uint8_t LIST2SelIndex_pre = 0xff;
uint8_t UI_redraw_flag = 0;
TouchClickMessage CtrlSet_touchClickMsg;
GUI_PID_STATE SET_State;

static uint16_t CTRLMode_temp[3][12] = {0,};
static uint16_t CTRLModeALL_temp[12] = {0,};

static uint16_t EXP2_Paratype_temp[4] = { 0,0,0,0 };
static uint16_t EXP2_Effect_temp[4] = { 0,0,0,0 };
static uint16_t EXP2_ParaNum_temp[4] = { 0,0,0,0 };
static uint16_t EXP2_ControlTarget_temp = 0xff;

static uint16_t EXP2_Min_temp[4] =  { 0,0,0,0 };
static uint16_t EXP2_Max_temp[4] =  { 0,0,0,0 };
static uint16_t EXP2_Curve_temp[4] =  { 0,0,0,0 };

static uint16_t Konb_Paratype_temp[3] = {0,0,0};
static uint16_t Konb_Effect_temp[3] = {0,0,0};
static uint16_t Konb_ParaNum_temp[3] = {0,0,0};

void CtrlExpFocusFunc(uint8_t  index,uint8_t state)
{
	WM_HWIN hItem;
	uint8_t i = 0;

	if (index > 1)
	{
		hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_NonSense);
		WM_SetFocus(hItem);
	}
	if (CtrlExpFocusPage != CtrlExpFocusPage_volume)
	{
		for (i = 0; i < 16; i++)
		{
			if (i == index)
			{
				if (index <= 1)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_Back + index);
					WM_SetFocus(hItem);
				}
				else if (index >= 11)
				{
					if ((i == 13) && ((LIST1SelIndex == EXP1_INDEX && LIST2SelIndex == 0) || (LIST1SelIndex == EXP2_INDEX && LIST2SelIndex == 0) || (LIST1SelIndex == 1)))
					{
						GUI_SetColor(SetUserColor(COLOR_BK));
					}
					else
					{
						GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
					}
					GUI_DrawRoundedRect(CtrlExpFocusRectXY[i - 11][0], CtrlExpFocusRectXY[i - 11][1], CtrlExpFocusRectXY[i - 11][2], CtrlExpFocusRectXY[i - 11][3], 3);
				}
			}
			else
			{
				if (i >= 11)
				{
					if ((i == 13) && ((LIST1SelIndex == EXP1_INDEX && LIST2SelIndex == 0) || (LIST1SelIndex == EXP2_INDEX && LIST2SelIndex == 0) || (LIST1SelIndex == 1)))
					{
						GUI_SetColor(SetUserColor(COLOR_BK));
					}
					else
					{
						GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
					}
					GUI_DrawRoundedRect(CtrlExpFocusRectXY[i-11][0], CtrlExpFocusRectXY[i-11][1], CtrlExpFocusRectXY[i-11][2], CtrlExpFocusRectXY[i-11][3],3);
				}
			}
		}
	}
	if (CtrlExpFocusPage == CtrlExpFocusPage_volume)
	{
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRoundedRect(
			CtrlExpFocusRectXY[1][0], CtrlExpFocusRectXY[1][1],
			CtrlExpFocusRectXY[1][2], CtrlExpFocusRectXY[1][3], 3);

		GUI_SetColor(SetUserColor(COLOR_BK));
		GUI_DrawRoundedRect(
			CtrlExpFocusRectXY[3][0], CtrlExpFocusRectXY[3][1],
			CtrlExpFocusRectXY[3][2], CtrlExpFocusRectXY[3][3], 3);
	}
}

uint32_t CtrlExpfirst_pressed_time;
uint32_t CtrlExplfirst_unpressed_time;

uint8_t  CtrlExpTouchUserFunc(const GUI_PID_STATE * pState)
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
			if((pState->x>=CtrlExpFocusRectXY[i+1][0])
				&&(pState->x<=CtrlExpFocusRectXY[i+1][2])
				&&(pState->y>=CtrlExpFocusRectXY[i+1][1])
				&&(pState->y<=CtrlExpFocusRectXY[i+1][3]))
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
					CtrlExpfirst_pressed_time = GetSysTime();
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
					if((Time - CtrlExpfirst_pressed_time) == LONGTAPTIME)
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
					if((Time - CtrlExpfirst_pressed_time)< SHORTTAPTIME)
					{
						CtrlExplfirst_unpressed_time = Time;
						konb_state = 0;
						send_msg = MSG_TAP;
					}
					else if((Time - CtrlExpfirst_pressed_time) > LONGTAPTIME)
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
				CtrlExpfirst_pressed_time = GetSysTime();
			}
			else
			{
				konb_state = 0;
			}
		}
		if(send_msg!=0xff)
		{
			if((pState->x>=CtrlExpFocusRectXY[konb_id+1][0])
				&&(pState->x<=CtrlExpFocusRectXY[konb_id+1][2]))
			{
				TouchUserMsg.Data.v = (pState->x-CtrlExpFocusRectXY[konb_id+1][0])*100/(CtrlExpFocusRectXY[konb_id+1][2]-CtrlExpFocusRectXY[konb_id+1][0]);
				if((TouchUserMsg.Data.v) < 0)
				{
					TouchUserMsg.Data.v = 0;
				}
				else if((TouchUserMsg.Data.v) > 100)
				{
					TouchUserMsg.Data.v = 100;
				}
			}
			else if((pState->x < CtrlExpFocusRectXY[konb_id+1][0]))
			{
				TouchUserMsg.Data.v = 0;
			}
			else if((pState->x > CtrlExpFocusRectXY[konb_id+1][2]))
			{
				TouchUserMsg.Data.v = 100;
			}
			TouchUserMsg.MsgId = MY_MESSAGE_Para0_Tap+send_msg+konb_id*4;
			if(WM_GetActiveWindow()==hWin_Set)
			{
				WM_SendMessage(hWin_Set, &TouchUserMsg);
			}
		}
	}
	konb_id_pre = konb_id;
	return 0;
}

static int _OwnerDraw(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo) {
  WM_HWIN hWin;
  int     Index;
uint16_t languagetype;
Getlanguagetype(&languagetype);
  hWin     = pDrawItemInfo->hWin;
  Index    = pDrawItemInfo->ItemIndex;
  switch (pDrawItemInfo->Cmd) {
	case WIDGET_ITEM_GET_XSIZE:
	return 359;
	case WIDGET_ITEM_GET_YSIZE:
	return 52;
	case WIDGET_ITEM_DRAW:
    {
      int   Sel;
      char  acBuffer[50];
      Sel   = LISTBOX_GetSel(hWin);
		if(LIST1FocusIndex == Index)
		{			
			GUI_SetBkColor(SetUserColor(COLOR_LIST2_FOCUS));
		}
		else
		{
			if(Sel == Index)
			{
				GUI_SetBkColor(SetUserColor(COLOR_LIST2_SEL));
			}
			else
			{
				GUI_SetBkColor(SetUserColor(COLOR_LIST2_UNSEL));
			}	
		}
		LISTBOX_GetItemText(pDrawItemInfo->hWin, pDrawItemInfo->ItemIndex, acBuffer, sizeof(acBuffer));
		GUI_Clear();	
		GUI_DispStringAt(acBuffer, pDrawItemInfo->x0+30 , pDrawItemInfo->y0+10 );
		if(Index <= 3)
			GUI_DispStringAt(">", pDrawItemInfo->x0+339 , pDrawItemInfo->y0+10 );
        if(languagetype == 8)
        {
           GUI_SetFont(&GUI_Fontmp100ENCNRegular30);
        }
        else
        {
           GUI_SetFont(&GUI_Fontmp100ENCNRegular34);
        }
    }
    break;
  default:
    return LISTBOX_OwnerDraw(pDrawItemInfo);
  }
  return 0;
}

static int _OwnerDraw1(const WIDGET_ITEM_DRAW_INFO * pDrawItemInfo)
{
	WM_HWIN hWin;
	int Index;
	hWin = pDrawItemInfo->hWin;
	Index = pDrawItemInfo->ItemIndex;
    int Sel;
    char acBuffer[40];

	switch (pDrawItemInfo->Cmd)
	{
		case WIDGET_ITEM_GET_XSIZE:
			return 359;
		case WIDGET_ITEM_GET_YSIZE:
			return 52;
		case WIDGET_ITEM_DRAW:
			Sel = LISTBOX_GetSel(hWin);

			if (Sel == Index)
			{
				GUI_SetBkColor(SetUserColor(COLOR_LIST2_FOCUS));
			}
			else
			{
				GUI_SetBkColor(SetUserColor(COLOR_LIST2_UNSEL));
			}

			LISTBOX_GetItemText(pDrawItemInfo->hWin, pDrawItemInfo->ItemIndex, acBuffer, sizeof(acBuffer));
			GUI_Clear();
			GUI_DispStringAt(acBuffer, pDrawItemInfo->x0 + 10, pDrawItemInfo->y0 + 12);
			GUI_SetFont(&GUI_Fontmp100ENCNRegular30);
			break;
		default:
			return LISTBOX_OwnerDraw(pDrawItemInfo);
	}

	return 0;
}

void CtrlExpDataChangeFunc(uint8_t DataIndex,uint8_t Flag)
{
    static uint16_t EXP_Paratype[4] = { 0,0,0,0 };
	static uint16_t EXP_Effect[4] = { 0,0,0,0 };
	static uint16_t EXP_ParaNum[4] = { 0,0,0,0 };

	uint16_t Konb_Paratype = 0;
	uint16_t Konb_Effect = 0;
	uint16_t Konb_ParaNum = 0;

	uint16_t OFFON=0;
	uint8_t exp_target_data;
	uint8_t knob_target_data;

	uint16_t Min[4] = {0};
	uint16_t Max[4] = {0};
	uint16_t Curve[4] = {0};
	uint8_t ParaNum;
    int Paramin = 0;
	int Paramax = 0;
    int data_step = 0;

    switch(LIST1SelIndex)
    {
        case QAP_INDEX:
            if(DataIndex == DataIndex_para0)
            {
                if ((LIST2SelIndex == 0)||(LIST2SelIndex == 1)||(LIST2SelIndex == 2))
                {
                    GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);
                    if(Konb_Paratype == Konb_Paratype_none)
                    {
                        knob_target_data = knob_target_none;
                    }
                    else if(Konb_Paratype < Konb_Paratype_max_algor)
                    {
                        knob_target_data = Konb_Paratype+1;
                    }
                    else if(Konb_Paratype == Konb_Paratype_vol)
                    {
                        knob_target_data = knob_target_vol;
                    }
                    else if(Konb_Paratype == Konb_Paratype_tempo)
                    {
                        knob_target_data = knob_target_tempo;
                    }
                    if(Flag == 1)
                    {
                        if(knob_target_data > knob_target_none)
                        {
                            knob_target_data --;
                        }
                    }
                    else if(Flag == 2)
                    {
                         if(knob_target_data < knob_target_tempo)
                        {
                            knob_target_data ++;
                        }
                    }
                    if(knob_target_data == knob_target_none)
                    {
                        Konb_Paratype = Konb_Paratype_none;
                        SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, 0);
                    }
                    else if(knob_target_data < knob_target_vol)
                    {
                        Konb_Paratype = knob_target_data-1;
                        GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);							
                        SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, 0);
                    }
                    else if(knob_target_data == knob_target_vol)
                    {
                        Konb_Paratype = Konb_Paratype_vol;
                        SetKnobControl(LIST2SelIndex, Konb_Paratype, 0, 0);
                    }
                    else if(knob_target_data == knob_target_tempo)
                    {
                        Konb_Paratype = Konb_Paratype_tempo;
                        SetKnobControl(LIST2SelIndex, Konb_Paratype, 0, 0);
                    }				
                }
            }
            else if(DataIndex == DataIndex_para1)
            {
            }
            else if(DataIndex == DataIndex_para2)
            {
                if((LIST2SelIndex == 0)||(LIST2SelIndex == 1)||(LIST2SelIndex == 2))
                {
                    GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);

                    if(Konb_Paratype<9)
                    {
                        GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);
                        ParaNum = GetPareNum(Konb_Paratype, Konb_Effect);
                        if(Flag == 1)
                        {
                            if(Konb_ParaNum > 0)
                            {
                                Konb_ParaNum --;
                            }
                        }
                        else if(Flag == 2)
                        {
                             if(Konb_ParaNum < (ParaNum-1))
                            {
                                Konb_ParaNum ++;
                            }
                        }
                        SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, Konb_ParaNum);
                    }						
                }
            }
            break;
        case CTRL_INDEX:
			uint16_t knobCTRLMode[12] = {0};
			GetCTRLModeBit(LIST2SelIndex,knobCTRLMode);
			if(LIST2SelIndex < 3)
			{
				if(CtrlExpFocusIndex == 12)
				{
					if(knobCTRLMode[CtrlExpFocusPage*3] == 1)
					{
						knobCTRLMode[CtrlExpFocusPage*3] = 0;
					}
					else 
					{
						knobCTRLMode[CtrlExpFocusPage*3] = 1;
					}	
				}
				else if(CtrlExpFocusIndex == 13)
				{
					if(knobCTRLMode[CtrlExpFocusPage*3+1] == 1)
					{
						knobCTRLMode[CtrlExpFocusPage*3+1] = 0;
					}
					else
					{
						knobCTRLMode[CtrlExpFocusPage*3+1] = 1;
					}	
				}
				else if(CtrlExpFocusIndex == 14)
				{
					if(knobCTRLMode[CtrlExpFocusPage*3+2] == 1)
					{
						knobCTRLMode[CtrlExpFocusPage*3+2] = 0;
					}
					else
					{
						knobCTRLMode[CtrlExpFocusPage*3+2] = 1;
					}	
				}
			}
			SetCTRLModeBit(LIST2SelIndex,knobCTRLMode);
            break;
        case EXP2_INDEX:
            if(DataIndex == DataIndex_para0)
            {
                if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_object)
				{
					GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

					if (EXP_Paratype[CtrlExpFocusPage] == EXP_Paratype_none)
					{
						exp_target_data = exp_target_none;
					}
					else if (EXP_Paratype[CtrlExpFocusPage] >= EXP_Paratype_min_algor && EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
					{
						exp_target_data = EXP_Paratype[CtrlExpFocusPage] + 1;
					}

					if (Flag == Flag_sub)
					{
						if (exp_target_data > exp_target_none)
						{
							exp_target_data--;
						}
					}
					else if (Flag == Flag_add)
					{
						if (exp_target_data < exp_target_algor_RVB)
						{
							exp_target_data++;
						}
					}
					if (exp_target_data == exp_target_none)
					{
						EXP_Paratype[CtrlExpFocusPage] = EXP_Paratype_none;
					}
					else if (exp_target_data <= exp_target_algor_RVB)
					{
						EXP_Paratype[CtrlExpFocusPage] = exp_target_data - 1;

						GetAlgor(EXP_Paratype[CtrlExpFocusPage], &EXP_Effect[CtrlExpFocusPage], &OFFON);
						if (EXP_ParaNum[CtrlExpFocusPage] >= GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]))
						{
							EXP_ParaNum[CtrlExpFocusPage] = GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]) - 1;
						}
					}
					set_pedal_algo_target(1, CtrlExpFocusPage, EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
				}
				else if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
				{
					GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

					if (EXP_Paratype[CtrlExpFocusPage] != EXP_Paratype_none)
					{
						Paramax = GetParaMaxVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
						Paramin = GetParaMainVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
						if ((Paramax - Paramin) > 50)
						{
							data_step = 1;
						}
						else
						{
							data_step = 100 / (Paramax - Paramin);
						}
						GetEXPAlgorControlPara(1, 1, Min, Max, Curve);

						if (Flag == 1)
						{
							if (Min[CtrlExpFocusPage] >= data_step)
							{
								Min[CtrlExpFocusPage] = Min[CtrlExpFocusPage] - data_step;
							}
							else
							{
								Min[CtrlExpFocusPage] = 0;
							}
						}
						else if (Flag == 2)
						{
							Min[CtrlExpFocusPage] = data_step + Min[CtrlExpFocusPage];
							if (Min[CtrlExpFocusPage] >= 100)
							{
								Min[CtrlExpFocusPage] = 100;
							}
						}
						SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
					}
				}
			}
            else if(DataIndex == DataIndex_para1)
			{
				if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
				{
					GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

					if (EXP_Paratype[CtrlExpFocusPage] != EXP_Paratype_none)
					{
						Paramax = GetParaMaxVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
						Paramin = GetParaMainVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
						if ((Paramax - Paramin) > 50)
						{
							data_step = 1;
						}
						else
						{
							data_step = 100 / (Paramax - Paramin);
						}
						GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
						if (Flag == Flag_sub)
						{
							if (Max[CtrlExpFocusPage] >= data_step)
							{
								Max[CtrlExpFocusPage] = Max[CtrlExpFocusPage] - data_step;
							}
							else
							{
								Max[CtrlExpFocusPage] = 0;
							}
						}
						else if (Flag == Flag_add)
						{
							Max[CtrlExpFocusPage] = data_step + Max[CtrlExpFocusPage];
							if (Max[CtrlExpFocusPage] >= 100)
							{
								Max[CtrlExpFocusPage] = 100;
							}
						}
						SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
					}
				}
			}
			else if(DataIndex == DataIndex_para2)
			{
				if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_object)
				{
					GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);
					if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
					{
						GetAlgor(EXP_Paratype[CtrlExpFocusPage], &EXP_Effect[CtrlExpFocusPage], &OFFON);
						ParaNum = GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]);
						if (Flag == 1)
						{
							if (EXP_ParaNum[CtrlExpFocusPage] > 0)
							{
								EXP_ParaNum[CtrlExpFocusPage]--;
							}
						}
						else if (Flag == 2)
						{
							if (EXP_ParaNum[CtrlExpFocusPage] < (ParaNum - 1))
							{
								EXP_ParaNum[CtrlExpFocusPage]++;
							}
						}
						set_pedal_algo_target(1, CtrlExpFocusPage, EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
					}
				}
				else if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
				{
					GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
					if (Flag == 1)
					{
						if (Curve[CtrlExpFocusPage] > 0)
						{
							Curve[CtrlExpFocusPage]--;
						}
					}
					else if (Flag == 2)
					{
						if (Curve[CtrlExpFocusPage] < 2)
						{
							Curve[CtrlExpFocusPage]++;
						}
					}
					SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
				}
			}
			else if (DataIndex == DataIndex_volume)
			{
				uint16_t set_EXPTarget;
				GetEXPControlTarget(1, &set_EXPTarget);
				if(CtrlExpFocusPage == CtrlExpFocusPage_volume)
				{
					if(Flag==1 || Flag==2)
					{
						if(set_EXPTarget == EXP_CONTROL_TYPE_VOL)
						{
							set_EXPTarget = EXP_CONTROL_TYPE_ALGOR_PARA;
						}
						else
						{
							set_EXPTarget = EXP_CONTROL_TYPE_VOL;
						}
					}

					SetEXPControlTarget(1, set_EXPTarget);	
				}
			}
		break;
        default:
        	break;
    }
}
static void _cbDialog(WM_MESSAGE * pMsg);

static void _cbDialog(WM_MESSAGE * pMsg) {
	WM_HWIN hItem;
	int     NCode;
	int     Id;
	uint8_t i;
	uint16_t CTRLMode[12] = {0,};
	static uint16_t EXP_Paratype[4] = { 0,0,0,0 };
	static uint16_t EXP_Effect[4] = { 0,0,0,0 };
	static uint16_t EXP_ParaNum[4] = { 0,0,0,0 };

	uint16_t Konb_Paratype = 0;
	uint16_t Konb_Effect = 0;
	uint16_t Konb_ParaNum = 0;

	uint16_t OFFON=0;

	uint8_t knobdata;
	uint8_t pagemax = 0;

	uint16_t Min[4] =  { 0,0,0,0 };
	uint16_t Max[4] =  { 0,0,0,0 };
	uint16_t Curve[4] =  { 0,0,0,0 };

	uint8_t ParaNum;
	char str[300];
	uint16_t EXPTarget;

	switch (pMsg->MsgId) {
	case WM_INIT_DIALOG:
	{		
		hItem = pMsg->hWin;
		WINDOW_SetBkColor(hItem, SetUserColor(COLOR_BK));

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_Back);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_BACK));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_Save);
		BUTTON_SetText(hItem, LoadString(STATIC_STR_SAVE));
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
        BUTTON_SetSkin(hItem, _DrawSkinFlex_TitleBTN);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_L_Arrow);
		BUTTON_SetText(hItem, "<");
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_R_Arrow);
		BUTTON_SetText(hItem, ">");
		BUTTON_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
		BUTTON_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_BUTTON_NonSense);
		WM_HideWindow(hItem);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_LISTBOX_0);
		LISTBOX_AddString(hItem, LoadString(STATIC_STR_CURRENT_SETTING));
		LISTBOX_AddString(hItem, LoadString(STATIC_STR_QAP_SETTING));
		LISTBOX_AddString(hItem, LoadString(STATIC_STR_CTRL_SETTING));
		LISTBOX_AddString(hItem, LoadString(STATIC_STR_EXP2_SETTING));
		LISTBOX_AddString(hItem, " ");
		LISTBOX_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);
        LISTBOX_SetItemDisabled(hItem, 4, 1);
		LISTBOX_SetTextAlign(hItem,  GUI_TA_HCENTER|GUI_TA_VCENTER);
		LISTBOX_SetOwnerDraw(hItem, _OwnerDraw);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_LISTBOX_1);	
		LISTBOX_AddString(hItem, "");
		LISTBOX_AddString(hItem, "");
		LISTBOX_AddString(hItem, "");
		LISTBOX_AddString(hItem, "");
		LISTBOX_AddString(hItem, "");		
		LISTBOX_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		LISTBOX_SetTextAlign(hItem,  GUI_TA_HCENTER|GUI_TA_VCENTER);
		LISTBOX_SetOwnerDraw(hItem, _OwnerDraw1);
		WM_HideWindow(hItem);
        hItem = WM_GetDialogItem(pMsg->hWin, ID_SWIPELIST_0);

        SWIPELIST_SetFont(hItem, SWIPELIST_FI_ITEM_TEXT, &GUI_Fontmp100ENCNRegular34);
        SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_UNSEL, SetUserColor(COLOR_BK));
        SWIPELIST_SetBkColor(hItem, SWIPELIST_CI_BK_ITEM_SEL,  SetUserColor(COLOR_BK));
        SWIPELIST_SetTextColor(hItem, SWIPELIST_CI_ITEM_HEADER_UNSEL,  SetUserColor(COLOR_TEXT_LIGHT));
        SWIPELIST_SetOwnerDraw(hItem, _DrawSkinFlex_SWIPELIST);
		CurSettingListDisplay(pMsg->hWin, ID_SWIPELIST_0);

		hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_Preset_Name);
		TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
		strcpy(str, LoadString(STATIC_STR_CTRLEXP));
		strcat(str, (char*)LoadPresetNumString(GetBankNum()));		
		strcat(str, "\n");
	  strcat(str, (char *)GetBankName(GetBankNum()));
		TEXT_SetText(hItem, str);
		TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
		TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular34);

		for(i=0;i<3;i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_TEXT_Para0_Name+i);
			TEXT_SetTextAlign(hItem, GUI_TA_HCENTER | GUI_TA_VCENTER);
			TEXT_SetText(hItem, "");
			TEXT_SetTextColor(hItem, SetUserColor(COLOR_TEXT_LIGHT));
			TEXT_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
		}

		for(i=0	; i<3 ;	i++)
		{
			hItem = WM_GetDialogItem(pMsg->hWin, ID_PROGBAR_Para0+i);
			PROGBAR_SetFont(hItem, &GUI_Fontmp100ENCNRegular30);
			PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
			PROGBAR_SetValue(hItem,0);
			PROGBAR_SetText(hItem, "");	
		}
	}
		break;
	case WM_PAINT:
	{
		GUI_SetColor(SetUserColor(COLOR_MAIN_LINE));
		GUI_DrawRect(CtrlExpListRect[0][0], CtrlExpListRect[0][1], CtrlExpListRect[0][2], CtrlExpListRect[0][3]);
		GUI_DrawRect(CtrlExpListRect[1][0], CtrlExpListRect[1][1], CtrlExpListRect[1][2], CtrlExpListRect[1][3]);
		CtrlExpFocusFunc(CtrlExpFocusIndex,0);
	}
		break;
	case WM_TIMER:

		break;
	case WM_NOTIFY_PARENT:
		Id = WM_GetId(pMsg->hWinSrc);
		NCode = pMsg->Data.v;
		switch (Id) 
		{
			case ID_BUTTON_Back:
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:

					break;
				case WM_NOTIFICATION_RELEASED:
					CtrlExp_BackState = NORMAL_WORKING_STATE;
					break;
				}
				break;
			case ID_BUTTON_Save:
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:

					break;
				case WM_NOTIFICATION_RELEASED:
					CtrlExp_BackState = SAVE_WORK_STATE;
					break;
				}
				break;
			case ID_BUTTON_L_Arrow:
				switch (NCode)
				{
				case WM_NOTIFICATION_CLICKED:
					CtrlExpFocusIndex = 11;
					break;
				case WM_NOTIFICATION_RELEASED:
					if(CtrlExpFocusPage>0)
					{
						CtrlExpFocusPage --;
					}					
					break;
				}
				break;
			case ID_BUTTON_R_Arrow:
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:
					CtrlExpFocusIndex = 15;
					break;
				case WM_NOTIFICATION_RELEASED:
					if(LIST1SelIndex == CTRL_INDEX)
					{
						pagemax = 2;
					}
					if((LIST2SelIndex == 0)||(LIST2SelIndex == 1))
					{
						pagemax = 3;
					}

					if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex == 0)
					{
						pagemax = CtrlExpFocusPage_volume;
					}

					if(CtrlExpFocusPage<pagemax)
					{
						CtrlExpFocusPage++;
					}
					break;
				}
				break;
			case ID_BUTTON_NonSense:
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:

					break;
				case WM_NOTIFICATION_RELEASED:

					break;
				}
				break;
			case ID_LISTBOX_0:
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:
					break;
				case WM_NOTIFICATION_RELEASED:
					hItem = WM_GetDialogItem(pMsg->hWin, ID_LISTBOX_0);
                    if((LISTBOX_GetSel(hItem) >= 0)&&(LISTBOX_GetSel(hItem) <= 4))
                    {
					LIST1SelIndex = LISTBOX_GetSel(hItem);
					LIST2SelIndex = 0;
					CtrlExpFocusIndex = 7;
					CtrlExpFocusPage = 0;
                    }
					break;
				}
				break;
			case ID_LISTBOX_1: 
				switch (NCode) {
				case WM_NOTIFICATION_CLICKED:
					break;
				case WM_NOTIFICATION_RELEASED:
					hItem = WM_GetDialogItem(pMsg->hWin, ID_LISTBOX_1);
                    if((LISTBOX_GetSel(hItem) >= 0)&&(LISTBOX_GetSel(hItem) < 4))
					{
                        LIST2SelIndex = LISTBOX_GetSel(hItem);
                        CtrlExpFocusIndex = 12;
                        CtrlExpFocusPage = 0;
					}
                    if((LIST1SelIndex == EXP2_INDEX)&&(LIST2SelIndex == 2))
					{
						HardwareParamter.exp1_flag=0;
						HardwareParamter.exp2_flag=1;
						CtrlExp_BackState = EXP_CALIBRATION_STATE;
					}

					break;
				}
				break;
		}
		break;

		case MY_MESSAGE_Para0_Tap:
		case MY_MESSAGE_Para1_Tap:
		case MY_MESSAGE_Para2_Tap:
			if (LIST1SelIndex != CURSETTING_INDEX) 
			{
				uint16_t encodeIdNum;
				if (CtrlExpFocusPage != CtrlExpFocusPage_volume)
				{
					if (pMsg->MsgId == MY_MESSAGE_Para0_Tap) 
					{
						CtrlExpFocusIndex = 12;
						encodeIdNum = ENCODE_ID_2;
						CtrlSet_touchClickMsg.leftPointX = 108;
					} 
					else if(pMsg->MsgId == MY_MESSAGE_Para1_Tap) 
					{
						CtrlExpFocusIndex = 13;
						encodeIdNum = ENCODE_ID_3;
						CtrlSet_touchClickMsg.leftPointX = 310;
					} 
					else if(pMsg->MsgId == MY_MESSAGE_Para2_Tap) 
					{
						CtrlExpFocusIndex = 14;
						encodeIdNum = ENCODE_ID_4;
						CtrlSet_touchClickMsg.leftPointX = 512;
					}
				}
				else
				{
					if(pMsg->MsgId == MY_MESSAGE_Para0_Tap)
					{
						CtrlExpFocusIndex = CtrlExpFocusIndex_volume;
					}
				}
				CtrlSet_touchClickMsg.curPlaceX = SET_State.x;
				CtrlSet_touchClickMsg.touchLength = 180;
				uint16_t touchClickChangeSta;
				if ((CtrlSet_touchClickMsg.curPlaceX - CtrlSet_touchClickMsg.leftPointX) > (CtrlSet_touchClickMsg.touchLength / 2))
				{
					touchClickChangeSta = 2;
				} 
				else 
				{
					touchClickChangeSta = 1;
				}
				CtrlExpFocusFunc(CtrlExpFocusIndex, 0);
				CtrlExpDataChangeFunc(CtrlExpFocusIndex, touchClickChangeSta);
			}
			break;			
		case MY_MESSAGE_Para0_DoubleClick:
		case MY_MESSAGE_Para1_DoubleClick:
		case MY_MESSAGE_Para2_DoubleClick:{
			if(LIST1SelIndex != CURSETTING_INDEX)
			{
				if (CtrlExpFocusPage != CtrlExpFocusPage_volume)
				{
					if(pMsg->MsgId == MY_MESSAGE_Para0_DoubleClick)
					{
						CtrlExpFocusIndex = 12;
					}
					else if(pMsg->MsgId == MY_MESSAGE_Para1_DoubleClick)
					{
						CtrlExpFocusIndex = 13;
					}
					else if(pMsg->MsgId == MY_MESSAGE_Para2_DoubleClick)
					{
						CtrlExpFocusIndex = 14;
					}
				}
			}
		}break;
		case MY_MESSAGE_Para0_SlideAdd:
		case MY_MESSAGE_Para0_SlideSub:
		case MY_MESSAGE_Para1_SlideAdd:
		case MY_MESSAGE_Para1_SlideSub:
		case MY_MESSAGE_Para2_SlideAdd:
		case MY_MESSAGE_Para2_SlideSub:{
			if(LIST1SelIndex != CURSETTING_INDEX)
			{
				if (CtrlExpFocusPage != CtrlExpFocusPage_volume)
				{
					if((pMsg->MsgId == MY_MESSAGE_Para0_SlideAdd)||(pMsg->MsgId == MY_MESSAGE_Para0_SlideSub))
					{
						CtrlExpFocusIndex = 12;
					}
					if((pMsg->MsgId == MY_MESSAGE_Para1_SlideAdd)||(pMsg->MsgId == MY_MESSAGE_Para1_SlideSub))
					{
						CtrlExpFocusIndex = 13;
					}
					if((pMsg->MsgId == MY_MESSAGE_Para2_SlideAdd)||(pMsg->MsgId == MY_MESSAGE_Para2_SlideSub))
					{
						CtrlExpFocusIndex = 14;
					}
				}
				else
				{
					if((pMsg->MsgId == MY_MESSAGE_Para0_SlideAdd)||(pMsg->MsgId == MY_MESSAGE_Para0_SlideSub))
					{
						CtrlExpFocusIndex = CtrlExpFocusIndex_volume;
					}
				}

				CtrlExpFocusFunc(CtrlExpFocusIndex,0);
				switch(LIST1SelIndex)
				{
					case QAP_INDEX:
						if(CtrlExpFocusIndex == 12)
						{
							if ((LIST2SelIndex == 0)||(LIST2SelIndex == 1)||(LIST2SelIndex == 2))
							{
								GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);
								knobdata = pMsg->Data.v*11/100;
								if(knobdata == 0)
								{
									Konb_Paratype = 0x00ff;
									SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, 0);
								}
								else if(knobdata<10)
								{
									Konb_Paratype = knobdata-1;
									GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);							
									SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, 0);
								}
								else if(knobdata==10)
								{
									Konb_Paratype = 12;
									SetKnobControl(LIST2SelIndex, Konb_Paratype, 0, 0);
								}
								else if(knobdata==11)
								{
									Konb_Paratype = 13;
									SetKnobControl(LIST2SelIndex, Konb_Paratype, 0, 0);
								}				                               
							}
						}
						else if(CtrlExpFocusIndex == 13)
						{
						}
						else if(CtrlExpFocusIndex == 14)
						{
							if((LIST2SelIndex == 0)||(LIST2SelIndex == 1)||(LIST2SelIndex == 2))
							{
								GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);

								if(Konb_Paratype<9)
								{
									GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);
									ParaNum = GetPareNum(Konb_Paratype, Konb_Effect);
									knobdata = pMsg->Data.v*(ParaNum-1)/100;
									SetKnobControl(LIST2SelIndex, Konb_Paratype, Konb_Effect, knobdata);
								}						
							}
						}
						break;
					case CTRL_INDEX:
                        GetCTRLModeBit(LIST2SelIndex,CTRLMode);
						if(CtrlExpFocusIndex == 12)
						{
							if(LIST2SelIndex < 3)
							{
								if(pMsg->Data.v<50)
								{
									CTRLMode[CtrlExpFocusPage*3] = 0;
								}
								else if(pMsg->Data.v>=50)
								{
									CTRLMode[CtrlExpFocusPage*3] = 1;
								}	
							}
						}
						else if(CtrlExpFocusIndex == 13)
						{
							if(LIST2SelIndex < 3)
							{
								if(pMsg->Data.v<50)
								{
									CTRLMode[CtrlExpFocusPage*3+1] = 0;
								}
								else if(pMsg->Data.v>=50)
								{
									CTRLMode[CtrlExpFocusPage*3+1] = 1;
								}	
							}
						}
						else if(CtrlExpFocusIndex == 14)
						{
                            if(LIST2SelIndex < 3)
							{
								if(pMsg->Data.v<50)
								{
									CTRLMode[CtrlExpFocusPage*3+2] = 0;
								}
								else if(pMsg->Data.v>=50)
								{
									CTRLMode[CtrlExpFocusPage*3+2] = 1;
								}	
							}
						}
						SetCTRLModeBit(LIST2SelIndex,CTRLMode);

						break;
					case EXP2_INDEX:
						if (CtrlExpFocusIndex == CtrlExpFocusIndex_para0)
						{
							if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_object)
							{
								GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);
								knobdata = pMsg->Data.v * 10 / 100;

								if (knobdata == exp_target_none)
								{
									EXP_Paratype[CtrlExpFocusPage] = EXP_Paratype_none;
								}
								else if (knobdata <= exp_target_algor_RVB)
								{
									EXP_Paratype[CtrlExpFocusPage] = knobdata - 1;
								}
								if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
								{
									GetAlgor(EXP_Paratype[CtrlExpFocusPage], &EXP_Effect[CtrlExpFocusPage], &OFFON);
									if (EXP_ParaNum[CtrlExpFocusPage] >= GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]))
									{
										EXP_ParaNum[CtrlExpFocusPage] = GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]) - 1;
									}
								}
								set_pedal_algo_target(1, CtrlExpFocusPage, EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
							}
							else if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
							{
								GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

								if (EXP_Paratype[CtrlExpFocusPage] != EXP_Paratype_none)
								{
									GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
									Min[CtrlExpFocusPage] = pMsg->Data.v * 100 / 100;
									SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
								}
							}
						}
						else if (CtrlExpFocusIndex == CtrlExpFocusIndex_para1)
						{
							if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
							{
								GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
								Max[CtrlExpFocusPage] = pMsg->Data.v * 100 / 100;
								SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
							}
						}
						else if (CtrlExpFocusIndex == CtrlExpFocusIndex_para2)
						{
							if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_object)
							{
								GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);
								if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
								{
									GetAlgor(EXP_Paratype[CtrlExpFocusPage], &EXP_Effect[CtrlExpFocusPage], &OFFON);
									ParaNum = GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]);
									EXP_ParaNum[CtrlExpFocusPage] = pMsg->Data.v * (ParaNum - 1) / 100;
									set_pedal_algo_target(1, CtrlExpFocusPage, EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]);
								}
							}
							else if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_range)
							{
								GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
								if (pMsg->Data.v < 30)
								{
									Curve[CtrlExpFocusPage] = 0;
								}
								else if (pMsg->Data.v > 70)
								{
									Curve[CtrlExpFocusPage] = 2;
								}
								else
								{
									Curve[CtrlExpFocusPage] = 1;
								}
								SetEXPAlgorControlPara(1, 1, Min, Max, Curve);
							}
						}
						else if (CtrlExpFocusIndex == CtrlExpFocusIndex_volume)
						{
							if (LIST2SelIndex == LIST2SelIndex_exp_ctrl_object)
							{
								uint16_t set_EXPTarget;
								if (pMsg->Data.v < 50)
								{
									set_EXPTarget = EXP_CONTROL_TYPE_ALGOR_PARA;
								}
								else
								{
									set_EXPTarget = EXP_CONTROL_TYPE_VOL;
								}
								SetEXPControlTarget(1, set_EXPTarget);
							}
						}
						break;	
					default:
					break;								
				}
			}
		}break;
	default:
		WM_DefaultProc(pMsg);
		break;
	}
}

uint16_t cnt = 0;
uint8_t SET_State_flag;

void CTRL_EXP_Set1ms(void)
{
	WM_HWIN hItem;
	uint8_t i = 0;
	uint16_t CTRLMode[12] = {0,};
	static uint16_t EXP_Paratype[4] = { 0,0,0,0 };
	static uint16_t EXP_Effect[4] = { 0,0,0,0 };
	static uint16_t EXP_ParaNum[4] = { 0,0,0,0 };
	static uint16_t EXPTarget;

	uint16_t Min[4] =  { 0,0,0,0 };
	uint16_t Max[4] =  { 0,0,0,0 };
	uint16_t Curve[4] =  { 0,0,0,0 };

	uint16_t Konb_Paratype = 0;
	uint16_t Konb_Effect = 0;
	uint16_t Konb_ParaNum = 0;

	uint16_t OFFON=0;
	static U8 Banknum_temp;

	int para_min = 0;
	int para_max = 0;
	uint16_t para_data;
	const uint8_t *Display;
	char str[350];
	char TextTemp[10];
	uint8_t val;
	uint8_t ParaNum;
	WM_SelectWindow(hWin_Set);

	if (SET_State_flag)
	{
		SET_State_flag = 0;
		CtrlExpTouchUserFunc(&SET_State);
	}

	CtrlExpFocusFunc(CtrlExpFocusIndex,0);
	if (GetBankNum() != Banknum_temp)
	{
		hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Preset_Name);
		strcpy(str, LoadString(STATIC_STR_CTRLEXP));
		strcat(str, (char*)LoadPresetNumString(GetBankNum()));		
		strcat(str, "\n");
		strcat(str, (char *)GetBankName(GetBankNum()));
		TEXT_SetText(hItem, str);
		Banknum_temp = GetBankNum();
		UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
	}
	if(LIST1SelIndex_pre!=LIST1SelIndex)
	{
		hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_0);
		LISTBOX_SetSel(hItem,LIST1SelIndex);
		LIST1SelIndex_pre=LIST1SelIndex;
		UI_redraw_flag = UI_redraw_flag>3 ? UI_redraw_flag:3;
	}
	if(LIST2SelIndex_pre!=LIST2SelIndex)
	{
		hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);
		LISTBOX_SetSel(hItem,LIST2SelIndex);
		LIST2SelIndex_pre=LIST2SelIndex;
		UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
	}
	if(CtrlExpFocusPage_pre!=CtrlExpFocusPage)
	{
		CtrlExpFocusPage_pre=CtrlExpFocusPage;
		UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
	}
	if(LIST1SelIndex==CURSETTING_INDEX)
	{
		GetCTRLMode(CTRLMode);
		for(U8 i=0; i<12; i++)
		{
			if(CTRLModeALL_temp[i] != CTRLMode[i])
			{
				CTRLModeALL_temp[i] = CTRLMode[i];
				UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
			}
		}
		for(U8 i=0; i<3; i++)
		{
			GetKnobControl(i, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);
			if(Konb_Paratype	!= Konb_Paratype_temp[i] 
				|| Konb_Effect !=Konb_Effect_temp[i] 
				|| Konb_ParaNum !=Konb_ParaNum_temp[i]	)
			{
				Konb_Paratype_temp[i] = Konb_Paratype;
				Konb_Effect_temp[i] = Konb_Effect;
				Konb_ParaNum_temp[i] = Konb_ParaNum;
				UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
			}
		}
		GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);
		for(U8 i=0; i<4; i++)
		{
			if( EXP2_Paratype_temp[i] !=  EXP_Paratype[i]||
				EXP2_Effect_temp[i] !=  EXP_Effect[i]||
				EXP2_ParaNum_temp[i] !=  EXP_ParaNum[i]
				)
			{
				EXP2_Paratype_temp[i] =  EXP_Paratype[i];
				EXP2_Effect_temp[i] =  EXP_Effect[i];
				EXP2_ParaNum_temp[i] =  EXP_ParaNum[i];				
				UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
			}
		}
		GetEXPControlTarget(1, &EXPTarget);
		if (EXP2_ControlTarget_temp != EXPTarget)
		{
			UI_redraw_flag = UI_redraw_flag>2 ? UI_redraw_flag:2;
		}
	}

	if(LIST1SelIndex==QAP_INDEX)
	{
		if((LIST2SelIndex==0)||(LIST2SelIndex==1)||(LIST2SelIndex==2))
		{
			GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);
			if(Konb_Paratype	!= Konb_Paratype_temp[LIST2SelIndex] 
				|| Konb_Effect !=Konb_Effect_temp[LIST2SelIndex] 
				|| Konb_ParaNum !=Konb_ParaNum_temp[LIST2SelIndex]	)
			{
				Konb_Paratype_temp[LIST2SelIndex] = Konb_Paratype;
				Konb_Effect_temp[LIST2SelIndex] = Konb_Effect;
				Konb_ParaNum_temp[LIST2SelIndex] = Konb_ParaNum;
				UI_redraw_flag = UI_redraw_flag>1 ? UI_redraw_flag:1;
			}
		}
	}

	if(LIST1SelIndex==CTRL_INDEX)
	{
		GetCTRLModeBit(LIST2SelIndex,CTRLMode);
		for(U8 i=0; i<12; i++)
		{
			if(CTRLMode_temp[LIST2SelIndex][i] != CTRLMode[i])
			{
				CTRLMode_temp[LIST2SelIndex][i] = CTRLMode[i];
				if(i<=2)
				{
					CtrlExpFocusPage = 0;
				}
				else if(i>2 && i<=5)
				{
					CtrlExpFocusPage = 1;
				}
				else if(i>5 && i<=8)
				{
					CtrlExpFocusPage = 2;
				}
				UI_redraw_flag = UI_redraw_flag>1 ? UI_redraw_flag:1;
				break;
			}
		}
	}
	if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex==0)
	{
		GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);
		for(U8 i=0; i<4; i++)
		{
			if( EXP2_Paratype_temp[i] !=  EXP_Paratype[i]||
				EXP2_Effect_temp[i] !=  EXP_Effect[i]||
				EXP2_ParaNum_temp[i] !=  EXP_ParaNum[i]
				)
			{
				CtrlExpFocusPage = i;
				EXP2_Paratype_temp[i] =  EXP_Paratype[i];
				EXP2_Effect_temp[i] =  EXP_Effect[i];
				EXP2_ParaNum_temp[i] =  EXP_ParaNum[i];
				UI_redraw_flag = UI_redraw_flag>1 ? UI_redraw_flag:1;
				break;
			}
		}

		GetEXPControlTarget(1, &EXPTarget);
		if (EXP2_ControlTarget_temp != EXPTarget)
		{
            EXP2_ControlTarget_temp = EXPTarget;
			UI_redraw_flag = UI_redraw_flag>1 ? UI_redraw_flag:1;
		}
	}
	if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex==1)
	{		
		GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
		for(U8 i=0; i<4; i++)
		{
			if( EXP2_Min_temp[i] !=  Min[i]||
				EXP2_Max_temp[i] !=  Max[i]||
				EXP2_Curve_temp[i] !=  Curve[i]
				)
			{
				CtrlExpFocusPage = i;
				EXP2_Min_temp[i] =  Min[i];
				EXP2_Max_temp[i] =  Max[i];
				EXP2_Curve_temp[i] =  Curve[i];
				UI_redraw_flag = UI_redraw_flag>1 ? UI_redraw_flag:1;
				break;
			}
		}
	}

	if(UI_redraw_flag != 0)
	{		
		if(UI_redraw_flag >= 2)
		{
			if(LIST1SelIndex == CURSETTING_INDEX)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);		
				WM_HideWindow(hItem);
                hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);		
				WM_HideWindow(hItem);
                hItem = WM_GetDialogItem(hWin_Set, ID_SWIPELIST_0);
                for (int i = 0;i < 10;i++)
				{
					SWIPELIST_DeleteItem(hItem, 0);
				}
                CurSettingListDisplay(hWin_Set, ID_SWIPELIST_0);
				WM_ShowWindow(hItem);
			}
			else if(LIST1SelIndex == QAP_INDEX)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_SWIPELIST_0);		
				WM_HideWindow(hItem);

				hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);
				LISTBOX_SetItemDisabled(hItem, 0, 0);
				LISTBOX_SetItemDisabled(hItem, 1, 0);
				LISTBOX_SetItemDisabled(hItem, 2, 0);
				LISTBOX_SetItemDisabled(hItem, 3, 1);
				LISTBOX_SetItemDisabled(hItem, 4, 1);
				LISTBOX_SetItemDisabled(hItem, 5, 1);
				AddPageNum(TextTemp, LoadString(STATIC_STR_QAPARA),0);
				LISTBOX_SetString(hItem, TextTemp, 0);
				AddPageNum(TextTemp, LoadString(STATIC_STR_QAPARA),1);
				LISTBOX_SetString(hItem, TextTemp, 1);
				AddPageNum(TextTemp, LoadString(STATIC_STR_QAPARA),2);
				LISTBOX_SetString(hItem, TextTemp, 2);
				LISTBOX_SetString(hItem, "", 3);
				LISTBOX_SetString(hItem, "", 4);
				LISTBOX_SetString(hItem, "", 5);
				WM_ShowWindow(hItem);
			}
			else if(LIST1SelIndex == CTRL_INDEX)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_SWIPELIST_0);		
				WM_HideWindow(hItem);

				hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);
				LISTBOX_SetItemDisabled(hItem, 0, 0);
				LISTBOX_SetItemDisabled(hItem, 1, 0);
				LISTBOX_SetItemDisabled(hItem, 2, 0);
				LISTBOX_SetItemDisabled(hItem, 3, 1);
				LISTBOX_SetItemDisabled(hItem, 4, 1);
				LISTBOX_SetItemDisabled(hItem, 5, 1);

				LISTBOX_SetString(hItem, LoadString(STATIC_STR_CTRL1_TRAGET), 0);
				LISTBOX_SetString(hItem, LoadString(STATIC_STR_CTRL2_TRAGET), 1);
				LISTBOX_SetString(hItem, LoadString(STATIC_STR_CTRL3_TRAGET), 2);
				LISTBOX_SetString(hItem, "", 3);
				LISTBOX_SetString(hItem, "", 4);
				LISTBOX_SetString(hItem, "", 5);
				WM_ShowWindow(hItem);	
			}
			else if(LIST1SelIndex == EXP2_INDEX)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_SWIPELIST_0);
				WM_HideWindow(hItem);

				hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);
				LISTBOX_SetItemDisabled(hItem, 0, 0);
				LISTBOX_SetItemDisabled(hItem, 1, 0);
				LISTBOX_SetItemDisabled(hItem, 2, 0);
				LISTBOX_SetItemDisabled(hItem, 3, 1);
				LISTBOX_SetItemDisabled(hItem, 4, 1);
				LISTBOX_SetItemDisabled(hItem, 5, 1);

				LISTBOX_SetString(hItem, LoadString(STATIC_STR_EXP_TRAGET), 0);
				LISTBOX_SetString(hItem, LoadString(STATIC_STR_EXP_RANGE), 1);
				LISTBOX_SetString(hItem, LoadString(STATIC_STR_CAL), 2);
				LISTBOX_SetString(hItem, "", 3);
				LISTBOX_SetString(hItem, "", 4);
				LISTBOX_SetString(hItem, "", 5);			
				WM_ShowWindow(hItem);
			}
		}

		if(UI_redraw_flag >= 1)
		{
			if(LIST1SelIndex==CURSETTING_INDEX)
			{			
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
				TEXT_SetText(hItem, " ");
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
				TEXT_SetText(hItem, " ");
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				TEXT_SetText(hItem, " ");
				for(i=0	; i<3 ;	i++)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0+i);
					PROGBAR_SetText(hItem, "");	
					PROGBAR_SetValue(hItem, 0);
				}
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
				WM_HideWindow(hItem);
			}
			if((LIST1SelIndex==QAP_INDEX)&&(LIST2SelIndex <  3))
			{
				GetKnobControl(LIST2SelIndex, &Konb_Paratype, &Konb_Effect, &Konb_ParaNum);

				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
				TEXT_SetText(hItem, LoadString(STATIC_STR_MODULE));

				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);		
				TEXT_SetText(hItem,  LoadString(STATIC_STR_CUR_EFFECT));

				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				TEXT_SetText(hItem, LoadString(STATIC_STR_PARA));

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0);
				PROGBAR_SetMinMax(hItem, 0, 11);
				if (Konb_Paratype < 9)
				{
					GetAlgor(Konb_Paratype, &Konb_Effect, &OFFON);
					PROGBAR_SetText(hItem, AlgorithmModule[Konb_Paratype]);
					val = Konb_Paratype+1;
				}
				else if (Konb_Paratype == 12)
				{
					PROGBAR_SetText(hItem,  LoadString(STATIC_STR_VOL));
					val = 10;
				}
				else if (Konb_Paratype == 13)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_TEMPO));
					val = 11;
				}
				else if (Konb_Paratype == 0x00ff)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					val = 0;
				}
				PROGBAR_SetValue(hItem, val);

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
				PROGBAR_SetMinMax(hItem, 0, 1);

				if (Konb_Paratype<9 )
				{
					PROGBAR_SetText(hItem, (char *)GetAlgorName(Konb_Paratype, Konb_Effect));	
					if(OFFON == 1)
					{
						PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
					}
					else
					{
						PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));	
					}
				}
				else 
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));	
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));									
				}
				PROGBAR_SetValue(hItem, 0);

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);	
				if (Konb_Paratype < 9)
				{
					ParaNum = GetPareNum(Konb_Paratype, Konb_Effect);
					PROGBAR_SetMinMax(hItem, 0, ParaNum-1);
					PROGBAR_SetValue(hItem, Konb_ParaNum);
					PROGBAR_SetText(hItem, (char *)GetParaName(Konb_Paratype, Konb_Effect, Konb_ParaNum));
				}
				else if ((Konb_Paratype == 12)||(Konb_Paratype == 13)||(Konb_Paratype == 0x00ff))
				{
					PROGBAR_SetMinMax(hItem, 0, 0);
					PROGBAR_SetValue(hItem, 0);
					PROGBAR_SetText(hItem, "OFF");
				}	
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
				WM_HideWindow(hItem);
			}
			if(LIST1SelIndex==CTRL_INDEX && LIST2SelIndex < 3)
			{
				GetCTRLModeBit(LIST2SelIndex,CTRLMode);				
				if(CtrlExpFocusPage == 0)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
					TEXT_SetText(hItem, "FX1");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
					TEXT_SetText(hItem, "FX2");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
					TEXT_SetText(hItem, "AMP");

					for(i=0	; i<3 ;	i++)
					{
						hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0+i);
						PROGBAR_SetMinMax(hItem, 0, 1);
						PROGBAR_SetValue(hItem,CTRLMode[i]);
						if (CTRLMode[i] == 1)
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_YES));						
						}
						else
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_NO));						
						}
					}
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
					BUTTON_SetText(hItem, "");
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);					
					BUTTON_SetText(hItem, ">");
				}
				else if(CtrlExpFocusPage == 1)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
					TEXT_SetText(hItem, "NR");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
					TEXT_SetText(hItem, "CAB");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
					TEXT_SetText(hItem, "EQ");
					for(i=0	; i<3 ;	i++)
					{
						hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0+i);
						PROGBAR_SetMinMax(hItem, 0, 1);
						PROGBAR_SetValue(hItem,CTRLMode[i+3]);
						if (CTRLMode[i+3] == 1)
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_YES));						
						}
						else
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_NO));						
						}
					}

					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);					
					BUTTON_SetText(hItem, "<");					

					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);					
					BUTTON_SetText(hItem, ">");
				}
				else if(CtrlExpFocusPage == 2)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
					TEXT_SetText(hItem, "FX3");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
					TEXT_SetText(hItem, "DLY");
					hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
					TEXT_SetText(hItem, "RVB");
					for(i=0	; i<3 ;	i++)
					{
						hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0+i);
						PROGBAR_SetMinMax(hItem, 0, 1);
						PROGBAR_SetValue(hItem,CTRLMode[i+6]);
						if (CTRLMode[i+6] == 1)
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_YES));						
						}
						else
						{
							PROGBAR_SetText(hItem, LoadString(STATIC_STR_NO));						
						}
					}
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);					
					BUTTON_SetText(hItem, "<");
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
					BUTTON_SetText(hItem, "");
				}
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);					
				WM_ShowWindow(hItem);					

				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);					
				WM_ShowWindow(hItem);
			}
			if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex==0 && CtrlExpFocusPage != CtrlExpFocusPage_volume)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_MODULE), CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_EFFECT), CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_PARA), CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0);
				GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

				PROGBAR_SetMinMax(hItem, exp_target_none, exp_target_algor_RVB);
				if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
				{
					GetAlgor(EXP_Paratype[CtrlExpFocusPage], EXP_Effect, &OFFON);
					PROGBAR_SetText(hItem, AlgorithmModule[EXP_Paratype[CtrlExpFocusPage]]);
					val = EXP_Paratype[CtrlExpFocusPage] + 1;
				}
				else if (EXP_Paratype[CtrlExpFocusPage] == EXP_Paratype_none)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					val = exp_target_none;
				}
				PROGBAR_SetValue(hItem, val);

				if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
				{
					GetAlgor(EXP_Paratype[CtrlExpFocusPage], EXP_Effect, &OFFON);
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
					if (OFFON == 1)
					{
						PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
					}
					else
					{
						PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
					}
					PROGBAR_SetMinMax(hItem, 0, 1);
					PROGBAR_SetText(hItem, (char *)GetAlgorName(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]));
					PROGBAR_SetValue(hItem, 0);

					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);
					ParaNum = GetPareNum(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage]);
					PROGBAR_SetMinMax(hItem, 0, ParaNum - 1);
					PROGBAR_SetText(hItem, (char *)GetParaName(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], EXP_ParaNum[CtrlExpFocusPage]));
					PROGBAR_SetValue(hItem, EXP_ParaNum[CtrlExpFocusPage]);
				}
				else if (EXP_Paratype[CtrlExpFocusPage] == EXP_Paratype_none)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
					PROGBAR_SetMinMax(hItem, 0, 1);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					PROGBAR_SetValue(hItem, 0);
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);
					PROGBAR_SetMinMax(hItem, 0, 1);
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					PROGBAR_SetValue(hItem, 0);
				}
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
				BUTTON_SetText(hItem, "<");
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
				BUTTON_SetText(hItem, ">");
				WM_ShowWindow(hItem);
				if (CtrlExpFocusPage == 0)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
					BUTTON_SetText(hItem, "");
				}
				if (CtrlExpFocusPage == 4)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
					BUTTON_SetText(hItem, "");
				}
			}
			if(CtrlExpFocusPage == CtrlExpFocusPage_volume)
			{
				GetEXPControlTarget(1, &EXPTarget);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
				TEXT_SetText(hItem, LoadString(STATIC_STR_VOL));
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				WM_HideWindow(hItem);

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0);
				PROGBAR_SetMinMax(hItem, 0, 1);
				if (EXPTarget == EXP_CONTROL_TYPE_VOL)
				{
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_ON));
					PROGBAR_SetValue(hItem, 1);
				}
				else
				{
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_DARK));
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					PROGBAR_SetValue(hItem, 0);
				}
				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
				WM_HideWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);
				WM_HideWindow(hItem);

				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
				BUTTON_SetText(hItem, "<");
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
				BUTTON_SetText(hItem, "");
			}
			else
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);
				WM_ShowWindow(hItem);
			}
			if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex==1 && CtrlExpFocusPage != CtrlExpFocusPage_volume)
			{
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para0_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_MIN),CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para1_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_MAX),CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);
				hItem = WM_GetDialogItem(hWin_Set, ID_TEXT_Para2_Name);
				AddPageNum(TextTemp, LoadString(STATIC_STR_CURVE),CtrlExpFocusPage);
				TEXT_SetText(hItem, TextTemp);

				GetEXPAlgorControlPara(1, 1, Min, Max, Curve);
				GetEXPControlAlgorTarget(1, EXP_Paratype, EXP_Effect, EXP_ParaNum);

				if (EXP_Paratype[CtrlExpFocusPage] <= EXP_Paratype_max_algor)
				{
					para_max = GetParaMaxVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], (uint8_t)EXP_ParaNum[CtrlExpFocusPage]);
					para_min = GetParaMainVal(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], (uint8_t)EXP_ParaNum[CtrlExpFocusPage]);
					para_data = (para_max - para_min)*Min[CtrlExpFocusPage]/100 + para_min;
					Display = GetParaValDisplay(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], (uint8_t)EXP_ParaNum[CtrlExpFocusPage], para_data);
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0);
					PROGBAR_SetMinMax(hItem, para_min, para_max);
					PROGBAR_SetValue(hItem, para_data);	
					PROGBAR_SetText(hItem, (const char*)Display);					

					para_data = (para_max - para_min)*Max[CtrlExpFocusPage]/100 + para_min;
					Display = GetParaValDisplay(EXP_Paratype[CtrlExpFocusPage], EXP_Effect[CtrlExpFocusPage], (uint8_t)EXP_ParaNum[CtrlExpFocusPage], para_data);							
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));				
					PROGBAR_SetMinMax(hItem, para_min, para_max);
					PROGBAR_SetValue(hItem, para_data);	
					PROGBAR_SetText(hItem, (const char*)Display);
				}	
				else
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para0);
					PROGBAR_SetMinMax(hItem, 0, 1);
					PROGBAR_SetValue(hItem, 0);	
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
					hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para1);
					PROGBAR_SetTextColor(hItem, 0, SetUserColor(COLOR_TEXT_LIGHT));
					PROGBAR_SetMinMax(hItem, 0, 1);
					PROGBAR_SetValue(hItem, 0);	
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_OFF));
				}

				hItem = WM_GetDialogItem(hWin_Set, ID_PROGBAR_Para2);
				PROGBAR_SetMinMax(hItem, 0, 2);
				PROGBAR_SetValue(hItem, Curve[CtrlExpFocusPage]);	
				if(Curve[CtrlExpFocusPage]==0)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_CURVELINE));
				}
				else if(Curve[CtrlExpFocusPage]==1)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_CURVEEXP));
				}
				else if(Curve[CtrlExpFocusPage]==2)
				{
					PROGBAR_SetText(hItem, LoadString(STATIC_STR_CURVELOG));
				}
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
				BUTTON_SetText(hItem, "<");		
				WM_ShowWindow(hItem);
				hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
				BUTTON_SetText(hItem, ">");		
				WM_ShowWindow(hItem);
				if (CtrlExpFocusPage == 0)
				{
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_L_Arrow);
					BUTTON_SetText(hItem, "");				
				}
				if (CtrlExpFocusPage == 3)
				{					
					hItem = WM_GetDialogItem(hWin_Set, ID_BUTTON_R_Arrow);
					BUTTON_SetText(hItem, "");
				}
			}
			if(LIST1SelIndex == EXP2_INDEX && LIST2SelIndex==2)
			{	
			}
		}		
	}
	UI_redraw_flag = 0;
	if(CtrlExpFocusIndex_pre!=CtrlExpFocusIndex)
	{
		if((CtrlExpFocusIndex>=2)&&(CtrlExpFocusIndex<=6))
		{
			LIST1FocusIndex = CtrlExpFocusIndex-2;
			LIST2FocusIndex = 0xff;
		}
		else if((CtrlExpFocusIndex>=7)&&(CtrlExpFocusIndex<=10))
		{
			LIST1FocusIndex = 0xff;
			LIST2FocusIndex = CtrlExpFocusIndex-7;			
		}
		else
		{
			LIST1FocusIndex = 0xff;
			LIST2FocusIndex = 0xff;	
		}
		hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_0);
		LISTBOX_SetOwnerDraw(hItem, _OwnerDraw);
		hItem = WM_GetDialogItem(hWin_Set, ID_LISTBOX_1);
		LISTBOX_SetOwnerDraw(hItem, _OwnerDraw1);
		CtrlExpFocusIndex_pre=CtrlExpFocusIndex;
	}

	if(CtrlExp_BackState != CTLR_EXP_SET_STATE)
	{
		StateSele(CtrlExp_BackState);
		CtrlExp_BackState = CTLR_EXP_SET_STATE;
	}
	Wah_ONOFF();
	GUI_Exec();
}

static WM_HWIN CreateCTRLEXPWorkWindow(void) {
	uint8_t i;
	LIST1FocusIndex = 0xff;
	LIST2FocusIndex = 0xff;
	LIST1SelIndex = 0;
	LIST2SelIndex = 0;
	LIST1SelIndex_pre = 0xff;
	LIST2SelIndex_pre = 0xff;
	CtrlExpFocusIndex = 0;
	CtrlExpFocusIndex_pre = 0;
	CtrlExpFocusPage = 0;
	UI_redraw_flag = 3;

	para_rect.x0 = CtrlExpFocusRectXY[1][0];
	para_rect.y0 = CtrlExpFocusRectXY[1][1];
	para_rect.x1 = CtrlExpFocusRectXY[3][2];
	para_rect.y1 = CtrlExpFocusRectXY[3][3];

	for(i=0;i<3;i++)
	{
		GetKnobControl(i, &Konb_Paratype_temp[i], &Konb_Effect_temp[i], &Konb_ParaNum_temp[i]);
        GetCTRLModeBit(i,CTRLMode_temp[i]);
	}
	GetCTRLMode(CTRLModeALL_temp);	

	GetEXPControlAlgorTarget(1, EXP2_Paratype_temp, EXP2_Effect_temp, EXP2_ParaNum_temp);
	GetEXPAlgorControlPara(1, 1, EXP2_Min_temp, EXP2_Max_temp, EXP2_Curve_temp);
	GetEXPControlTarget(1, &EXP2_ControlTarget_temp);
	hWin_Set = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
	return hWin_Set;
}

void CTRL_EXP_SetInit(void)
{
	CreateCTRLEXPWorkWindow();
	GUI_Exec();
}

void CTRL_EXP_SetDeInit(void)
{	
	GUI_EndDialog(hWin_Set, 0);
}

uint32_t CTRL_EXP_SetProcess(void * Message, uint8_t flag)
{
	t_msg *msg = ((t_msg *)Message);
	if (msg->u64.type == TOUCH_TYPE)
	{
		SET_State_flag = 1;
		SET_State.x = ((int)(msg->u64.time & 0x0000ffff));
		SET_State.y = 480 - (int)(msg->u64.time >> 16);
		SET_State.Pressed = msg->u64.val;
		SET_State.Layer = msg->u64.spec;

		if (is_para_slide)
		{
			force_point_locate_in_rect((uint32_t *)&(SET_State.x), (uint32_t *)&(SET_State.y), para_rect.x0, para_rect.y0, para_rect.x1, para_rect.y1);
		}

		GUI_TOUCH_StoreStateEx(&SET_State);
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
#endif /* AMPERO_FLEX_PRIMARY */
