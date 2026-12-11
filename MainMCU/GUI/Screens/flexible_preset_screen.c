/* Full-screen, touch-only editor for the opt-in flexible DSP engine.
 * The draft is independent of both the active DSP chain and legacy banks. */
#ifdef AMPERO_FLEX_CHAIN
#include "flexible_preset_screen.h"
#include "flexible_preset.h"
#ifdef AMPERO_IR_USB
#include "ir_usb_bank.h"
#endif
#ifdef AMPERO_NAM_BANK
#include "nam_bank.h"
#endif
#ifdef AMPERO_FLEX_NAM
#include "nam_bank_wire.h"
#endif
#include "algorithm_id_map.h"
#include "preset_edit_screen.h"
#include "ui_text_and_theme.h"
#include <string.h>
#include "flex_swipe.h"

enum {
    ROOT = GUI_ID_USER + 0x50, BACK, LIBRARY, APPLY, STATUS, SLOT,
    GROUP = SLOT + 9, PREV, MODEL, NEXT, LEFT, TOGGLE, RIGHT,
    PARAM, MINUS, VALUE, PLUS, MEM_PREV, MEM, MEM_NEXT, LOAD, SAVE,
    BLANK, DUAL, DRIVE, END, SAVE_CURRENT,
    PICK_BACK, PICK_CANCEL, PICK_PREV, PICK_NEXT, PICK_TITLE, PICK_FIRST,
    PICK_LAST=PICK_FIRST+11, ADJUST_CANCEL, ADJUST_KEEP, ADJUST_PREV, ADJUST_NEXT,
    ADJUST_STEP1, ADJUST_STEP10, ADJUST_STEP100, ADJUST_ROW_FIRST
};
enum { ADJUST_ROWS=3, ROW_NAME=0, ROW_MINUS=1, ROW_BAR=2, ROW_PLUS=3,
       ROW_WIDGETS=4, ADJUST_END=ADJUST_ROW_FIRST+ADJUST_ROWS*ROW_WIDGETS,
       HEADER_Y=2, HEADER_HEIGHT=66, ROW_Y=76, ROW_PITCH=82, ROW_HEIGHT=69, BAR_X=320, BAR_WIDTH=380
};

static const GUI_WIDGET_CREATE_INFO layout[] = {
    {WINDOW_CreateIndirect, "", ROOT, 0, 0, 800, 480, 0, 0, 0}
};
static const char *const groups[] = {"FX1","DRV","AMP","NR","CAB","EQ","MOD","DLY","RVB","NAM"};
static WM_HWIN win;
static FlexWireChain draft;
static unsigned selected, parameter, memory, library, confirm;
static unsigned step=1;
static unsigned adjust_return, adjust_step_before, adjust_first, adjust_page;
#ifdef AMPERO_FLEX_PRIMARY
static unsigned home_request, home_control, home_bind;
static FlexSwipe value_swipe;
static unsigned swipe_start, swipe_dirty, preview_sent, swipe_knob;
static uint16_t learn_seen[FLEX_WIRE_SLOTS];
static uint32_t swipe_time;
static FlexWireSlot adjust_audible;
#endif
static uint16_t adjust_before[FLEX_WIRE_KNOBS];
enum { EDIT, CATEGORIES, MODELS, PARAMETERS, MEMORIES, ADJUST, QUICK_SLOTS, QUICK_PARAMS };
enum { PICK_ROWS=PICK_LAST-PICK_FIRST+1, MODEL_CACHE=256+10, CAT_USER_IR=10, CAT_EMPTY=11 };
static unsigned picker, pick_category, pick_page, model_count;
/* High byte is the firmware group; low byte is its stable model number. */
static uint16_t model_ids[MODEL_CACHE];

static unsigned display_group(unsigned group,unsigned model)
{
#ifdef AMPERO_CHLORINE_PREVIEW
    /* The preview catalog's persisted IDs never move. Only the Free Chain
     * browser and its slot colors use these functional categories. */
    if(group==6) {
        if(model>=43 && model<=45) return 3; /* Denoise / Noise Red / Hum Red */
        if(model>=35 && model<=37) return 1; /* Overdrive / Distortion / Fuzz */
        if(model==34 || model==39 || (model>=40 && model<=42)) return 0;
        /* Dynamics and pitch/synth are FX1; Record Sim stays in MOD. */
    }
#else
    (void)model;
#endif
    return group;
}

static const char *const category_names[] = {
    "FX1", "Drive", "Amp", "Noise reduction", "Factory CAB", "EQ",
    "Modulation", "Delay", "Reverb", "NAM A2 Lite", "User IR", "Empty slot"
};
_Static_assert(sizeof(category_names)/sizeof(category_names[0])==PICK_ROWS,"picker grid");
#ifdef AMPERO_FLEX_PRIMARY
static unsigned draft_status;
static uint32_t draft_bank;
#else
static int initialized;
#endif

static void digits(char *out, unsigned n)
{
    if (n >= 10) { digits(out,n / 10); out += strlen(out); }
    out[0] = (char)('0' + n % 10); out[1] = 0;
}

/* Reuse the device's fonts. Measure each line so a two-line slot never
 * gets sized as though it were a one-line label. Leave room for the border. */
static const GUI_FONT *fit_font(char *text, int width, int height)
{
    static const GUI_FONT *const sizes[] = {
        &GUI_Fontmp100ENCNRegular60, &GUI_FontExo2Bold42,
        &GUI_Fontmp100ENCNRegular34, GUI_FONT_32_ASCII, &GUI_Fontmp100ENCNRegular30,
        GUI_FONT_24_ASCII, GUI_FONT_20_ASCII, GUI_FONT_16_ASCII, GUI_FONT_13_ASCII,
        GUI_FONT_10_ASCII
    };
    const GUI_FONT *saved=GUI_GetFont();
    unsigned lines=1;
    for (const char *p=text; *p; ++p) if (*p=='\n') ++lines;
    unsigned i;
    for (i=0; i+1<GUI_COUNTOF(sizes); ++i) {
        GUI_SetFont(sizes[i]);
        if (GUI_GetFontSizeY()+(int)(lines-1)*GUI_GetFontDistY()>height) continue;
        char *line=text;
        for (;;) {
            char *next=strchr(line,'\n');
            if (next) *next=0;
            int fits=GUI_GetStringDistX(line)<=width;
            if (next) *next='\n';
            if (!fits) break;
            if (!next) goto found;
            line=next+1;
        }
    }
found:
    GUI_SetFont(saved);
    return sizes[i];
}

static void set_text(WM_HWIN h, int id, char *text, int width, int height)
{
    WM_HWIN label=WM_GetDialogItem(h,id);
    TEXT_SetFont(label,fit_font(text,width-8,height-6));
    TEXT_SetText(label,text);
}

/* Stock edit palette (emWin BGR), plus violet for NAM. Keep the
 * category outline even for bypassed slots; their fill follows the theme. */
static const struct { GUI_COLOR fill, edge; } slot_colors[] = {
    {0x004e4e7e,0x007f7fe8}, {0x00756340,0x00e8c47f},
    {0x00584333,0x00ec9c61}, {0x00494949,0x00e4e4e4},
    {0x00485863,0x007fbde8}, {0x0060613f,0x00e4e87f},
    {0x00546b4e,0x0096e87f}, {0x004a3c5c,0x00b789ef},
    {0x00354c4b,0x005bcac5}, {0x0057375a,0x00c17fe2}
};
_Static_assert(GUI_COUNTOF(slot_colors)==GUI_COUNTOF(groups),"slot group palette");

static unsigned count(const FlexWireSlot *s);

static unsigned bar_position(const FlexWireSlot *s,unsigned k,unsigned span)
{
    unsigned lo=FlexPresetKnobMin(s,k), hi=FlexPresetParamMax(s,k), v=s->knobs[k];
    if(hi>UINT16_MAX) hi=UINT16_MAX;
    if(hi<=lo || v<=lo) return 0;
    if(v>=hi) return span;
    return ((v-lo)*span+(hi-lo)/2)/(hi-lo);
}

static unsigned adjust_page_count(unsigned n)
{
    return (n+ADJUST_ROWS-1)/ADJUST_ROWS;
}

/* Balance shorter pages: 4 controls are 2+2, not 3+1. */
static unsigned adjust_page_start(unsigned n,unsigned page)
{
    unsigned pages=adjust_page_count(n);
    if(!pages) return 0;
    unsigned extra=n%pages;
    return page*(n/pages)+(page<extra?page:extra);
}

static unsigned adjust_rows(unsigned n)
{
#ifdef AMPERO_FLEX_PRIMARY
    if(home_control) return 1;
#endif
    return adjust_page_start(n,adjust_page+1)-adjust_first;
}

/* Keep the theme hue, but dim the accent so white labels remain readable. */
static GUI_COLOR parameter_fill(GUI_COLOR accent)
{
    return ((accent & 0x00fefefeu)>>1) + ((accent & 0x00f8f8f8u)>>3);
}

static void draw_parameter_fill(const WIDGET_ITEM_DRAW_INFO *item,unsigned row,GUI_COLOR accent)
{
    const FlexWireSlot *s=&draft.slots[selected];
    unsigned k=pick_page*PICK_ROWS+row;
    int x=item->x0+3, y=item->y0+3;
    int width=item->x1-3-x+1;
    if(k>=count(s) || width<=0 || y>item->y1-3) return;
    unsigned pos=bar_position(s,k,(unsigned)width);
    if(!pos) return;
    GUI_SetColor(parameter_fill(accent));
    GUI_FillRect(x,y,x+(int)pos-1,item->y1-3);
}

/* Match the stock title buttons, but use the whole control and a larger
 * buffer so model names in the picker aren't cut to 19 bytes. */
static int draw_button(const WIDGET_ITEM_DRAW_INFO *item)
{
    GUI_COLOR saved_color=GUI_GetColor();
    if(item->Cmd==WIDGET_ITEM_DRAW_BACKGROUND) {
        GUI_SetColor(SetUserColor(COLOR_BK));
        GUI_FillRect(item->x0,item->y0,item->x1,item->y1);
        int pressed=BUTTON_IsPressed(item->hWin);
        GUI_COLOR fill=SetUserColor(pressed?COLOR_BTN1_PRESSED:COLOR_BTN1_UNPRESSED);
        GUI_COLOR edge=SetUserColor(COLOR_BTN1_LINE);
        unsigned id=WM_GetId(item->hWin);
        unsigned pick_row=id-PICK_FIRST;
        int meter=picker==PARAMETERS && pick_row<PICK_ROWS;
        if(meter) {
            /* A dark track separates the fill even in the darker themes.
             * Keep a visibly different track while pressing the button. */
            fill=SetUserColor(COLOR_BTN1_UNPRESSED);
            if(!pressed) fill=(fill & 0x00fefefeu)>>1;
        }
        unsigned slot=id-SLOT;
        if(slot<FLEX_WIRE_SLOTS) {
            const FlexWireSlot *s=&draft.slots[slot];
            unsigned group=display_group(s->category,s->model);
            if(group<GUI_COUNTOF(slot_colors)) {
                edge=slot_colors[group].edge;
                if(s->on && !pressed) fill=slot_colors[group].fill;
            }
        }
        GUI_SetColor(fill);
        GUI_FillRoundedRect(item->x0,item->y0,item->x1,item->y1,3);
        if(meter) draw_parameter_fill(item,pick_row,edge);
        unsigned row_id=id-ADJUST_ROW_FIRST;
        if(picker==ADJUST && row_id<ADJUST_ROWS*ROW_WIDGETS && row_id%ROW_WIDGETS==ROW_BAR) {
            const FlexWireSlot *s=&draft.slots[selected];
            unsigned k=adjust_first+row_id/ROW_WIDGETS;
            if(k<count(s)) {
                int x=item->x0+8, y=item->y1-10;
                unsigned span=(unsigned)(item->x1-8-x);
                unsigned pos=bar_position(s,k,span);
                GUI_SetColor(edge);
                GUI_FillRect(x,y,x+(int)span,y+3);
                GUI_SetColor(GUI_WHITE);
                if(pos) GUI_FillRect(x,y,x+(int)pos,y+3);
                GUI_FillRect(x+(int)pos-2,y-3,x+(int)pos+2,y+6);
            }
        }
        GUI_SetColor(edge);
        GUI_DrawRoundedRect(item->x0,item->y0,item->x1,item->y1,3);
    } else if(item->Cmd==WIDGET_ITEM_DRAW_TEXT) {
        char title[64];
        const GUI_FONT *font=GUI_GetFont();
        GUI_RECT area={item->x0+4,item->y0+3,item->x1-4,item->y1-3};
        unsigned row_id=(unsigned)WM_GetId(item->hWin)-ADJUST_ROW_FIRST;
        if(row_id<ADJUST_ROWS*ROW_WIDGETS && row_id%ROW_WIDGETS==ROW_BAR)
            area.y1-=16;
        BUTTON_GetText(item->hWin,title,sizeof title);
        GUI_SetColor(GUI_WHITE);
        GUI_SetFont(fit_font(title,area.x1-area.x0+1,area.y1-area.y0+1));
        int mode=GUI_SetTextMode(GUI_TM_TRANS);
        GUI_DispStringInRect(title,&area,GUI_TA_HCENTER|GUI_TA_VCENTER);
        GUI_SetTextMode(mode);
        GUI_SetFont(font);
    } else return BUTTON_DrawSkinFlex(item);
    GUI_SetColor(saved_color);
    return 0;
}

void FlexScreenStyleButton(WM_HWIN button)
{
    BUTTON_SetSkin(button,draw_button);
}

static void btn(WM_HWIN h, int id, int x, int y, int w, int height, const char *title)
{
    WM_HWIN b = BUTTON_CreateEx(x,y,w,height,h,WM_CF_SHOW,0,id);
    BUTTON_SetText(b,title);
    FlexScreenStyleButton(b);
}

static void text_box(WM_HWIN h,int id,int x,int y,int w,int height)
{
    WM_HWIN t=TEXT_CreateEx(x,y,w,height,h,WM_CF_SHOW,0,id,"");
    TEXT_SetTextColor(t,GUI_WHITE);
    TEXT_SetTextAlign(t,GUI_TA_HCENTER|GUI_TA_VCENTER);
}

static void label(WM_HWIN h, int id, const char *s)
{
    BUTTON_SetText(WM_GetDialogItem(h,id),s);
}

static void notice(WM_HWIN h, const char *s)
{
    char text[96];
    strncpy(text,s,sizeof text-1);
    text[sizeof text-1]=0;
    set_text(h,STATUS,text,776,58);
}

static unsigned count(const FlexWireSlot *s)
{
    unsigned n;
    if (s->category==FLEX_NAM_CATEGORY || !FlexPresetModelAvailable(s->category,s->model)) return 0;
    n = FlexPresetKnobCount(s);
    return n > sizeof(s->knobs)/sizeof(s->knobs[0]) ?
        sizeof(s->knobs)/sizeof(s->knobs[0]) : n;
}

/* Names returned by the legacy catalog and USB banks have different lengths.
 * Keep the slot/index prefix visible and truncate only the display copy. */
void FlexScreenModelLabel(const FlexWireSlot *s, char *out, unsigned cap)
{
    const char *name = "Unavailable";
    unsigned n = 0;
#ifdef AMPERO_IR_USB
    char ir_label[25];
    if (s->category==FLEX_IR_CATEGORY && s->model>=FLEX_IR_FACTORY) {
        strcpy(out,"IR "); digits(out+3,s->model-FLEX_IR_FACTORY+1);
        n=strlen(out); out[n++]=':'; out[n++]=' ';
        name=IrUsbName(s->model,ir_label)?ir_label:"(empty)";
    } else
#endif
    if (s->category==FLEX_NAM_CATEGORY) {
        strcpy(out,"NAM "); digits(out+4,s->model);
        n=strlen(out); out[n++]=':'; out[n++]=' ';
#ifdef AMPERO_NAM_BANK
        char nam_label[NAM_BANK_NAME];
        if (NamBankName(s->model,nam_label)) {
            unsigned j=0;
            while(n+1<cap && j<sizeof nam_label && nam_label[j]) {
                unsigned char ch=(unsigned char)nam_label[j++];
                out[n++]=(ch>=32 && ch<=126)?(char)ch:'?';
            }
            out[n]=0;
            return;
        }
#endif
    } else {
        const char *model=(const char *)GetAlgorName(s->category,s->model);
        if (model) name=model;
    }
    while (n+1<cap && *name) {
        unsigned char ch=(unsigned char)*name++;
        out[n++]=(ch>=32 && ch<=126)?(char)ch:'?';
    }
    out[n]=0;
}
static void show(WM_HWIN h,int id,int visible)
{
    WM_HWIN b=WM_GetDialogItem(h,id);
    if (visible) WM_ShowWindow(b); else WM_HideWindow(b);
}

static unsigned current_category(const FlexWireSlot *s)
{
    if (s->category==FLEX_IR_CATEGORY && s->model>=FLEX_IR_FACTORY) return CAT_USER_IR;
    return s->category<=FLEX_NAM_CATEGORY ? display_group(s->category,s->model) : CAT_EMPTY;
}

static void append_models(unsigned category,unsigned group,unsigned first,unsigned end)
{
    for(unsigned m=first; m<end && model_count<MODEL_CACHE && m<=UINT8_MAX; ++m) {
        if(category!=CAT_USER_IR && display_group(group,m)!=category) continue;
        if(FlexPresetModelAvailable(group,m)) model_ids[model_count++]=(uint16_t)(group<<8 | m);
    }
}

static void list_models(unsigned c)
{
    model_count=0;
    if(c==CAT_EMPTY) return;
    unsigned g=c==CAT_USER_IR ? FLEX_IR_CATEGORY : c;
    unsigned first=0, end=FlexPresetModelCount(g);
    if(c==CAT_USER_IR) first=FLEX_IR_FACTORY;
    else if(g==FLEX_IR_CATEGORY && end>FLEX_IR_FACTORY) end=FLEX_IR_FACTORY;
#ifdef AMPERO_FLEX_NAM
    if(g==FLEX_NAM_CATEGORY) {first=1;end=NAM_BANK_SLOTS+1;}
#endif
    append_models(c,g,first,end);
#ifdef AMPERO_CHLORINE_PREVIEW
    /* Keep native entries first, then include any port listed here from MOD. */
    if(c==0 || c==1 || c==3) append_models(c,6,34,46);
#endif
}

static void open_models(const FlexWireSlot *s,unsigned c)
{
    picker=MODELS; pick_category=c; pick_page=0;
    list_models(c);
    unsigned active=s->category<<8 | s->model;
    for(unsigned i=0; i<model_count; ++i)
        if(model_ids[i]==active) {pick_page=i/PICK_ROWS;break;}
}

static unsigned entries(const FlexWireSlot *s)
{
    switch (picker) {
    case CATEGORIES: return PICK_ROWS;
    case MODELS: return model_count;
    case QUICK_SLOTS: return FLEX_WIRE_SLOTS+1;
    case QUICK_PARAMS:
    case PARAMETERS: return count(s);
    case MEMORIES: return FLEX_PRESET_COUNT;
    default: return 0;
    }
}

static void refresh_picker(WM_HWIN h,const FlexWireSlot *s)
{
    char t[31];
    unsigned total=entries(s);
    show(h,PICK_BACK,picker==MODELS || picker==QUICK_PARAMS);
    label(h,PICK_BACK,picker==QUICK_PARAMS ? "Slots" : "Categories");
    show(h,PICK_CANCEL,picker!=ADJUST);
    label(h,PICK_CANCEL,picker==PARAMETERS ? "Done" : "Cancel");
    for(int id=ADJUST_CANCEL;id<ADJUST_END;++id)
        if(picker!=ADJUST) show(h,id,0);
    if (picker==ADJUST) {
        unsigned n=count(s), rows=adjust_rows(n);
        show(h,PICK_TITLE,1);
        strcpy(t,"Slot "); digits(t+5,selected+1);
        strcat(t,"  |  "); digits(t+strlen(t),adjust_first+1);
        if(rows>1 && adjust_first+1<n) {
            strcat(t,"-"); digits(t+strlen(t),adjust_first+rows<n?adjust_first+rows:n);
        }
        strcat(t," / "); digits(t+strlen(t),n);
        set_text(h,PICK_TITLE,t,352,HEADER_HEIGHT);
        show(h,PICK_PREV,0);
        show(h,PICK_NEXT,0);
        for (unsigned i=0;i<PICK_ROWS;++i) show(h,PICK_FIRST+i,0);
        show(h,ADJUST_CANCEL,1);
        show(h,ADJUST_KEEP,1);
        for(int id=ADJUST_STEP1;id<=ADJUST_STEP100;++id) show(h,id,1);
        show(h,ADJUST_PREV,rows>1 && adjust_page>0);
        show(h,ADJUST_NEXT,rows>1 && adjust_page+1<adjust_page_count(n));
#ifdef AMPERO_FLEX_PRIMARY
        label(h,ADJUST_KEEP,home_control?"Apply":"Keep edits");
#endif
        for(unsigned i=0;i<ADJUST_ROWS;++i) {
            unsigned k=adjust_first+i;
            int base=ADJUST_ROW_FIRST+i*ROW_WIDGETS;
            int visible=i<rows && k<n;
            for(int j=0;j<ROW_WIDGETS;++j) show(h,base+j,visible);
            if(!visible) continue;
            char name[64];
            strncpy(name,FlexPresetKnobName(s,k),sizeof name-1);
            name[sizeof name-1]=0;
            set_text(h,base+ROW_NAME,name,226,ROW_HEIGHT);
            digits(t,s->knobs[k]);
            label(h,base+ROW_BAR,t);
            WM_InvalidateWindow(WM_GetDialogItem(h,base+ROW_BAR));
        }
        label(h,ADJUST_STEP1,step==1 ? "> Step 1" : "Step 1");
        label(h,ADJUST_STEP10,step==10 ? "> Step 10" : "Step 10");
        label(h,ADJUST_STEP100,step==100 ? "> Step 100" : "Step 100");
        return;
    }
    show(h,PICK_TITLE,1);
    strcpy(t,"Slot "); digits(t+5,selected+1);
    if(picker==MEMORIES) strcpy(t,"Presets");
    else if(picker==QUICK_SLOTS) strcpy(t,"Choose slot");
    else if(picker==QUICK_PARAMS) strcpy(t,"Choose control");
    strcat(t,"  |  "); digits(t+strlen(t),pick_page+1); strcat(t," / ");
    digits(t+strlen(t),total ? (total+PICK_ROWS-1)/PICK_ROWS : 1);
    set_text(h,PICK_TITLE,t,352,HEADER_HEIGHT);
    show(h,PICK_PREV,pick_page!=0);
    show(h,PICK_NEXT,(pick_page+1)*PICK_ROWS<total);
    for (unsigned i=0;i<PICK_ROWS;++i) {
        unsigned index=pick_page*PICK_ROWS+i;
        show(h,PICK_FIRST+i,index<total);
        if(index>=total) continue;
        switch(picker) {
        case CATEGORIES: label(h,PICK_FIRST+i,category_names[index]); break;
        case MODELS: {
            unsigned g=model_ids[index]>>8, model=model_ids[index]&255u;
            const FlexWireSlot item={.category=g,.model=model};
            int same=s->category==g && s->model==model;
            if(same) { t[0]='>'; t[1]=' '; }
            FlexScreenModelLabel(&item,t+(same?2:0),sizeof t-(same?2:0));
            label(h,PICK_FIRST+i,t);
            break;
        }
        case QUICK_SLOTS: {
            if(index==FLEX_WIRE_SLOTS) { label(h,PICK_FIRST+i,"Auto assign"); break; }
            const FlexWireSlot *slot=&draft.slots[index];
            digits(t,index+1); strcat(t,". ");
            unsigned prefix=strlen(t);
            if(count(slot)) FlexScreenModelLabel(slot,t+prefix,sizeof t-prefix);
            else strcat(t,"No controls");
            label(h,PICK_FIRST+i,t);
            break;
        }
        case QUICK_PARAMS:
        case PARAMETERS:
            digits(t,index+1); strcat(t,". ");
            strncat(t,FlexPresetKnobName(s,index),sizeof t-strlen(t)-10);
            strcat(t," : "); digits(t+strlen(t),s->knobs[index]);
            label(h,PICK_FIRST+i,t);
            if(picker==PARAMETERS) WM_InvalidateWindow(WM_GetDialogItem(h,PICK_FIRST+i));
            break;
        case MEMORIES:
            strcpy(t,"Memory "); digits(t+7,index+1); label(h,PICK_FIRST+i,t); break;
        default: break;
        }
    }
}

static void refresh(WM_HWIN h)
{
    char t[32];
    FlexWireSlot *s = &draft.slots[selected];
    int valid = FlexPresetModelAvailable(s->category,s->model);
    unsigned n = count(s);
    show(h,BACK,!picker);
    show(h,LIBRARY,!picker);
    show(h,APPLY,!picker);
#ifdef AMPERO_FLEX_PRIMARY
    show(h,SAVE_CURRENT,!picker);
#endif
    for (int id=SLOT; id<END; ++id)
        show(h,id,!picker && ((id >= MEM_PREV) == !!library));
    if (picker) { refresh_picker(h,s); return; }
    for (int id=PICK_BACK;id<ADJUST_END;++id) show(h,id,0);
    for (unsigned i=0; i<9; ++i) {
        const FlexWireSlot *e = &draft.slots[i];
        char *p = t;
        if (i == selected) *p++ = '>';
        *p++ = (char)('1'+i);
        *p++ = '\n';
        unsigned group=display_group(e->category,e->model);
        strcpy(p,group<GUI_COUNTOF(groups)?groups[group]:"-");
        label(h,SLOT+i,t);
        WM_InvalidateWindow(WM_GetDialogItem(h,SLOT+i));
    }
    label(h,LIBRARY,library ? "Edit slots" : "Presets");
#ifdef AMPERO_FLEX_PRIMARY
    label(h,SAVE_CURRENT,confirm==SAVE_CURRENT ? "Confirm save" : "Save patch");
#endif
    unsigned group=display_group(s->category,s->model);
    label(h,GROUP,group<GUI_COUNTOF(groups)?groups[group]:"Empty");
    if (valid) FlexScreenModelLabel(s,t,sizeof t);
    label(h,MODEL,valid ? t : "Choose an effect...");
    label(h,TOGGLE,valid ? (s->on ? "Enabled" : "Bypassed") : "Empty");
    if (parameter >= n) parameter=0;
    label(h,PARAM,n ? FlexPresetKnobName(s,parameter) : "No parameter");
    if (n) {
        digits(t,s->knobs[parameter]);
        strcat(t,"  (x"); digits(t+strlen(t),step); strcat(t,")");
        label(h,VALUE,t);
    } else label(h,VALUE,"-");
    strcpy(t,"Memory "); digits(t+7,memory+1); strcat(t," / 64"); label(h,MEM,t);
#ifdef AMPERO_FLEX_PRIMARY
    label(h,SAVE,confirm==SAVE ? "Confirm save" : "Save copy");
#else
    label(h,SAVE,confirm==SAVE ? "Confirm save" : "Save draft");
#endif
    label(h,LOAD,confirm==LOAD ? "Confirm load" : "Load draft");
    label(h,BLANK,confirm==BLANK ? "Confirm blank" : "Blank");
    label(h,DUAL,confirm==DUAL ? "Confirm delay" : "Dual delay");
    label(h,DRIVE,confirm==DRIVE ? "Confirm drive" : "Stacked drive");
}

static void open_adjust(const FlexWireSlot *s, unsigned next);

static void build(WM_HWIN h)
{
    WINDOW_SetBkColor(h,SetUserColor(COLOR_BK));
#ifdef AMPERO_FLEX_PRIMARY
    btn(h,BACK,8,HEADER_Y,155,HEADER_HEIGHT,"Back");
    btn(h,SAVE_CURRENT,376,HEADER_Y,195,HEADER_HEIGHT,"Save patch");
#else
    btn(h,BACK,8,HEADER_Y,155,HEADER_HEIGHT,"Back to stock");
#endif
    btn(h,LIBRARY,172,HEADER_Y,195,HEADER_HEIGHT,"Presets");
    btn(h,APPLY,580,HEADER_Y,212,HEADER_HEIGHT,"Apply draft");
    for (unsigned i=0;i<9;++i) btn(h,SLOT+i,8+i*87,74,84,78,"");
    btn(h,GROUP,8,158,150,70,"");
    btn(h,PREV,166,158,78,70,"<");
    btn(h,MODEL,252,158,450,70,"");
    btn(h,NEXT,710,158,82,70,">");
    btn(h,LEFT,8,240,240,62,"Move left");
    btn(h,TOGGLE,260,240,280,62,"");
    btn(h,RIGHT,552,240,240,62,"Move right");
    btn(h,PARAM,8,314,340,70,"");
    btn(h,MINUS,356,314,86,70,"-");
    btn(h,VALUE,450,314,248,70,"");
    btn(h,PLUS,706,314,86,70,"+");
    btn(h,MEM_PREV,60,90,100,72,"<");
    btn(h,MEM,172,90,456,72,"");
    btn(h,MEM_NEXT,640,90,100,72,">");
    btn(h,LOAD,60,184,332,70,"Load draft");
    btn(h,SAVE,408,184,332,70,"Save draft");
    btn(h,BLANK,8,300,250,72,"Blank");
    btn(h,DUAL,274,300,250,72,"Dual delay");
    btn(h,DRIVE,540,300,252,72,"Stacked drive");
    btn(h,PICK_BACK,8,HEADER_Y,205,HEADER_HEIGHT,"Categories");
    btn(h,PICK_CANCEL,580,HEADER_Y,212,HEADER_HEIGHT,"Cancel");
    btn(h,PICK_PREV,8,372,320,44,"Previous page");
    btn(h,PICK_NEXT,472,372,320,44,"Next page");
    text_box(h,PICK_TITLE,224,HEADER_Y,352,HEADER_HEIGHT);
    for (unsigned i=0;i<PICK_ROWS;++i) {
        btn(h,PICK_FIRST+i,8+(i%2)*396,72+(i/2)*50,388,47,"");
    }
    btn(h,ADJUST_CANCEL,8,HEADER_Y,205,HEADER_HEIGHT,"Cancel");
    btn(h,ADJUST_KEEP,580,HEADER_Y,212,HEADER_HEIGHT,"Keep edits");
    for(unsigned i=0;i<ADJUST_ROWS;++i) {
        int y=ROW_Y+i*ROW_PITCH, base=ADJUST_ROW_FIRST+i*ROW_WIDGETS;
        text_box(h,base+ROW_NAME,8,y,226,ROW_HEIGHT);
        btn(h,base+ROW_MINUS,240,y,72,ROW_HEIGHT,"-");
        btn(h,base+ROW_BAR,BAR_X,y,BAR_WIDTH,ROW_HEIGHT,"");
        btn(h,base+ROW_PLUS,708,y,84,ROW_HEIGHT,"+");
    }
    btn(h,ADJUST_PREV,8,340,124,62,"< Prev");
    btn(h,ADJUST_STEP1,140,340,164,62,"");
    btn(h,ADJUST_STEP10,312,340,176,62,"");
    btn(h,ADJUST_STEP100,496,340,164,62,"");
    btn(h,ADJUST_NEXT,668,340,124,62,"Next >");
    text_box(h,STATUS,12,416,776,58);
#ifdef AMPERO_FLEX_PRIMARY
    if (home_control && draft_status==FLEX_WIRE_OK) {
        if(home_bind || !FlexQuickResolve(&draft,home_control-1,&selected,&parameter)) {
            picker=QUICK_SLOTS; pick_page=0;
        } else open_adjust(&draft.slots[selected],EDIT);
        refresh(h);
        notice(h,picker==ADJUST ? "Swipe the bar to listen. Apply keeps it; Cancel restores it." : "Choose the effect slot to assign.");
        return;
    }
#endif
    refresh(h);
#ifdef AMPERO_FLEX_PRIMARY
    if (draft_status!=FLEX_WIRE_OK)
        notice(h,"Active patch could not be loaded. This draft starts empty.");
    else if (FlexPrimaryOmissions())
        notice(h,"Some legacy effects did not migrate. Review slots before saving.");
    else if (!FlexPrimaryCurrentWritable())
        notice(h,"Factory patch is read-only. Save a copy in Presets.");
    else
        notice(h,"Edit a slot. Apply to hear it; Save patch to keep it.");
#else
    notice(h,"Tap a slot, then its category. Apply to hear changes.");
#endif
}

static const char *failure(unsigned rc)
{
    switch (rc) {
    case FLEX_WIRE_MEMORY: return "Not enough DSP memory. Remove or replace an effect.";
    case FLEX_WIRE_UNSUPPORTED: return "Model unavailable or preset incompatible (check any USB IR/NAM slot).";
    case FLEX_WIRE_BUSY: return "DSP busy. Try again.";
    default: return "Operation failed. Check DSP connection or preset memory.";
    }
}

static int choose(FlexWireSlot *s, int dir)
{
    list_models(current_category(s));
    if(model_count<2) return 0;
    unsigned active=s->category<<8 | s->model, i=0;
    while(i<model_count && model_ids[i]!=active) ++i;
    if(i==model_count) return 0;
    for(unsigned n=1;n<model_count;++n) {
        i=(i+(dir<0?model_count-1:1))%model_count;
        unsigned g=model_ids[i]>>8, m=model_ids[i]&255u;
#ifdef AMPERO_IR_USB
        if(g==FLEX_IR_CATEGORY && m>=FLEX_IR_FACTORY) {
            char label[25];
            if(!IrUsbName(m,label)) continue;
        }
#endif
        return FlexPresetSetModel(s,g,m)==FLEX_WIRE_OK;
    }
    return 0;
}

static const char *picker_hint(void)
{
    switch (picker) {
    case CATEGORIES: return "Choose an effect category, or Empty slot.";
    case MODELS: return model_count ? category_names[pick_category] : "No available models here. Go back to Categories.";
    case QUICK_SLOTS: return "Choose the effect slot to assign.";
    case QUICK_PARAMS: return "Choose a parameter for this Home control.";
    case PARAMETERS: return "Choose a parameter to edit. Done returns to the chain.";
    case MEMORIES: return "Choose a memory, then Load draft or Save copy.";
    case ADJUST:
#ifdef AMPERO_FLEX_PRIMARY
        if(home_control) return "Swipe the bar to listen. Apply keeps it; Cancel restores it.";
        return "Swipe a bar to listen. Keep edits retains all changes.";
#endif
        return "Use - / + to edit. Keep edit adds it to the draft.";
    default: return "Draft only. Tap Apply to hear it.";
    }
}
static void adjust_value(FlexWireSlot *s, int decrease)
{
    if (parameter<count(s)) {
        unsigned lo=FlexPresetKnobMin(s,parameter);
        unsigned hi=FlexPresetParamMax(s,parameter);
        unsigned v=s->knobs[parameter];
        if (hi>65535) hi=65535;
        if (hi<lo) return;
        if (decrease) v=v<step ? 0 : v-step;
        else v+=step;
        s->knobs[parameter]=v<lo ? lo : v>hi ? hi : v;
        /* Switching a delay from milliseconds to tempo subdivisions
         * can shrink the valid range of another knob in this slot. */
        for (unsigned k=0;k<count(s);++k) {
            unsigned limit=FlexPresetParamMax(s,k);
            if (s->knobs[k]>limit) s->knobs[k]=limit;
        }
    }
}

static void open_adjust(const FlexWireSlot *s, unsigned next)
{
    memcpy(adjust_before,s->knobs,sizeof s->knobs);
#ifdef AMPERO_FLEX_PRIMARY
    FlexWireChain sounding;
    preview_sent=0;
    if(FlexPrimaryGetDraft(&sounding)==FLEX_WIRE_OK) adjust_audible=sounding.slots[selected];
#endif
    adjust_step_before=step;
    adjust_return=next;
    adjust_page=0;
#ifdef AMPERO_FLEX_PRIMARY
    if(home_control) adjust_first=parameter;
    else
#endif
    {
        unsigned n=count(s);
        while(adjust_page+1<adjust_page_count(n) && adjust_page_start(n,adjust_page+1)<=parameter)
            ++adjust_page;
        adjust_first=adjust_page_start(n,adjust_page);
    }
    picker=ADJUST;
}

static unsigned pick_release(FlexWireSlot *s,int id)
{
    if (picker==ADJUST) {
        switch (id) {
        case ADJUST_CANCEL:
#ifdef AMPERO_FLEX_PRIMARY
            if(preview_sent) {
                FlexWireChain restore=draft;
                restore.slots[selected]=adjust_audible;
                unsigned rc=FlexPrimaryLiveSlot(&restore,selected);
                if(rc!=FLEX_WIRE_OK) return rc;
                preview_sent=0;
            }
#endif
            memcpy(s->knobs,adjust_before,sizeof s->knobs);
            step=adjust_step_before;
            /* fall through */
        case ADJUST_KEEP:
#ifdef AMPERO_FLEX_PRIMARY
            if (home_control) {
                if (id==ADJUST_CANCEL) { FlexScreenClose(); return FLEX_WIRE_OK; }
                unsigned rc=FlexPrimaryApplyQuick(&draft);
                if (rc==FLEX_WIRE_OK) FlexScreenClose();
                return rc;
            }
#endif
            picker=adjust_return;
            pick_page=parameter/PICK_ROWS;
            break;
        case ADJUST_PREV:
            if(adjust_rows(count(s))>1 && adjust_page)
                adjust_first=adjust_page_start(count(s),--adjust_page);
            break;
        case ADJUST_NEXT:
            if(adjust_rows(count(s))>1 && adjust_page+1<adjust_page_count(count(s)))
                adjust_first=adjust_page_start(count(s),++adjust_page);
            break;
        case ADJUST_STEP1: step=1; break;
        case ADJUST_STEP10: step=10; break;
        case ADJUST_STEP100: step=100; break;
        default: {
            unsigned row_id=(unsigned)id-ADJUST_ROW_FIRST;
            if(row_id>=adjust_rows(count(s))*ROW_WIDGETS) break;
            unsigned knob=adjust_first+row_id/ROW_WIDGETS, action=row_id%ROW_WIDGETS;
            if(knob>=count(s) || (action!=ROW_MINUS && action!=ROW_PLUS)) break;
            parameter=knob;
            adjust_value(s,action==ROW_MINUS);
#ifdef AMPERO_FLEX_PRIMARY
            if(FlexPrimaryLiveTarget(&draft,selected)) {
                preview_sent=1;
                return FlexPrimaryLiveSlot(&draft,selected);
            }
#endif
            break;
        }
        }
        return FLEX_WIRE_OK;
    }
    if (id==PICK_CANCEL) {
#ifdef AMPERO_FLEX_PRIMARY
        if(home_control) { FlexScreenClose(); return FLEX_WIRE_OK; }
#endif
        picker=EDIT;
        return FLEX_WIRE_OK;
    }
    if (id==PICK_BACK && picker==QUICK_PARAMS) { picker=QUICK_SLOTS; pick_page=0; return FLEX_WIRE_OK; }
    if (id==PICK_BACK && picker==MODELS) { picker=CATEGORIES; pick_page=0; return FLEX_WIRE_OK; }
    unsigned n=entries(s);
    if (id==PICK_PREV && pick_page) --pick_page;
    else if (id==PICK_NEXT && (pick_page+1)*PICK_ROWS<n) ++pick_page;
    else if (id>=PICK_FIRST && id<PICK_FIRST+PICK_ROWS) {
        unsigned k=pick_page*PICK_ROWS+(unsigned)(id-PICK_FIRST);
        if (k>=n) return FLEX_WIRE_OK;
#ifdef AMPERO_FLEX_PRIMARY
        if(picker==QUICK_SLOTS) {
            if(k==FLEX_WIRE_SLOTS) {
                draft.quick[home_control-1]=(FlexQuick){0};
                unsigned rc=FlexPrimaryApplyQuick(&draft);
                if(rc==FLEX_WIRE_OK) FlexScreenClose();
                return rc;
            }
            if(count(&draft.slots[k])) { selected=k; picker=QUICK_PARAMS; pick_page=0; }
            return FLEX_WIRE_OK;
        }
        if(picker==QUICK_PARAMS) {
            draft.quick[home_control-1]=(FlexQuick){selected+1,s->category,s->model,k};
            unsigned rc=FlexPrimaryApplyQuick(&draft);
            if (rc==FLEX_WIRE_OK) FlexScreenClose();
            return rc;
        }
#endif
        if(picker==CATEGORIES && k!=CAT_EMPTY) { open_models(s,k); return FLEX_WIRE_OK; }
        if(picker==CATEGORIES || picker==MODELS) {
            unsigned g=picker==CATEGORIES ? FLEX_WIRE_EMPTY : model_ids[k]>>8;
            unsigned m=picker==CATEGORIES ? 0 : model_ids[k]&255u;
            /* Re-selecting the current model must retain knobs and bypass. */
            if (s->category!=g || s->model!=m) {
                FlexWireSlot next;
                if(g!=FLEX_WIRE_EMPTY && !FlexPresetModelAvailable(g,m)) return FLEX_WIRE_UNSUPPORTED;
#ifdef AMPERO_IR_USB
                if(g==FLEX_IR_CATEGORY && m>=FLEX_IR_FACTORY) {
                    char name[25];
                    if(!IrUsbName(m,name)) return FLEX_WIRE_UNSUPPORTED;
                }
#endif
                unsigned rc=FlexPresetSetModel(&next,g,m);
                if(rc!=FLEX_WIRE_OK) return rc;
                *s=next;
                /* Don't reattach an old assignment if its model reappears. */
#ifdef AMPERO_FLEX_PRIMARY
                FlexAssignmentsSlotChanged(&draft.assign,selected+1,0);
#endif
                for(unsigned q=0;q<FLEX_QUICK_COUNT;++q)
                    if(draft.quick[q].slot==selected+1)
                        draft.quick[q]=(FlexQuick){.slot=UINT8_MAX};
                parameter=0;
            }
        } else if(picker==PARAMETERS) {
            parameter=k;
            open_adjust(s,PARAMETERS);
            return FLEX_WIRE_OK;
        } else if(picker==MEMORIES) memory=k;
        picker=EDIT;
    }
    return FLEX_WIRE_OK;
}

static void released(WM_HWIN h, int id)
{
    FlexWireSlot *s=&draft.slots[selected];
    unsigned rc=FLEX_WIRE_OK;
    unsigned was=confirm;
    const char *msg="Draft only. Tap Apply to hear it.";
    confirm=0;
#ifdef AMPERO_FLEX_PRIMARY
    if (GetBankNum()!=draft_bank && id!=BACK) {
        if(home_control) { FlexScreenClose(); return; }
        draft_bank=GetBankNum();
        FlexPrimaryLearnUpdate(NULL,learn_seen);
        draft_status=FlexPrimaryGetDraft(&draft);
        if(draft_status!=FLEX_WIRE_OK) FlexPresetInit(&draft,0);
        selected=parameter=0; library=0; picker=EDIT;
        refresh(h);
        notice(h,"Patch changed. The editor now shows the recalled patch.");
        return;
    }
#endif
    if (picker) {
        rc=pick_release(s,id);
        if(!win) return;
        refresh(h);
        notice(h,rc==FLEX_WIRE_OK ? picker_hint() : failure(rc));
        return;
    }
    if (id>=SLOT && id<SLOT+FLEX_WIRE_SLOTS) {
        selected=id-SLOT; parameter=0;
        if(draft.slots[selected].category==FLEX_WIRE_EMPTY) { picker=CATEGORIES; pick_page=0; }
        msg="Tap category, model or parameter to see choices.";
    }
    else switch (id) {
    case BACK:
#ifdef AMPERO_FLEX_PRIMARY
        FlexScreenClose();
        return;
#else
        rc=FlexPresetExit();
        if (rc==FLEX_WIRE_OK) { FlexScreenClose(); return; }
        break;
#endif
#ifdef AMPERO_FLEX_PRIMARY
    case SAVE_CURRENT:
        if (!FlexPrimaryCurrentWritable()) {
            library=1;
            msg="Factory patch is read-only. Save a copy in Presets.";
        } else if (!FlexPrimaryDraftIsApplied(&draft)) {
            msg="Apply this exact draft successfully before saving the patch.";
        } else if (was!=SAVE_CURRENT) {
            confirm=SAVE_CURRENT;
            msg="Tap Confirm save to replace this patch with the draft.";
        } else {
            rc=FlexPrimarySaveCurrent(&draft);
            msg="Saved to the current patch.";
        }
        break;
#endif
    case LIBRARY:
        library=!library; msg=library ? "Load or save a memory, or start from an example." : "Tap a slot to edit."; break;
    case APPLY:
        rc=FlexPresetApply(&draft);
#ifdef AMPERO_FLEX_PRIMARY
        if (rc==FLEX_WIRE_OK) {
            draft_status=FlexPrimaryGetDraft(&draft);
            FlexPrimaryLearnUpdate(NULL,learn_seen);
        }
        msg=FlexPrimaryCurrentWritable() ? "Applied. Save patch to keep it."
                                         : "Applied. Factory patch is read-only.";
#else
        msg="Applied to DSP. Save in Presets to keep this chain.";
#endif
        break;
    case GROUP: picker=CATEGORIES; pick_page=0; break;
    case MODEL:
        if(s->category==FLEX_WIRE_EMPTY) { picker=CATEGORIES; pick_page=0; }
        else open_models(s,current_category(s));
        break;
    case PREV: case NEXT:
        if (!choose(s,id==PREV ? -1 : 1)) msg="No other model. Tap the category to change it.";
        else {
#ifdef AMPERO_FLEX_PRIMARY
            FlexAssignmentsSlotChanged(&draft.assign,selected+1,0);
#endif
            for(unsigned q=0;q<FLEX_QUICK_COUNT;++q)
                if(draft.quick[q].slot==selected+1)
                    draft.quick[q]=(FlexQuick){.slot=UINT8_MAX};
        }
        parameter=0; break;
    case TOGGLE: if (s->category<10) s->on=!s->on; break;
    case LEFT: case RIGHT:
        if ((id==LEFT && selected>0) || (id==RIGHT && selected<8)) {
            unsigned to=id==LEFT ? selected-1 : selected+1;
            FlexWireSlot tmp=*s; *s=draft.slots[to]; draft.slots[to]=tmp;
#ifdef AMPERO_FLEX_PRIMARY
            FlexAssignmentsSlotChanged(&draft.assign,selected+1,to+1);
#endif
            for(unsigned q=0;q<FLEX_QUICK_COUNT;++q) {
                if(draft.quick[q].slot==selected+1) draft.quick[q].slot=to+1;
                else if(draft.quick[q].slot==to+1) draft.quick[q].slot=selected+1;
            }
            selected=to;
        } break;
    case PARAM: if (count(s)) { picker=PARAMETERS; pick_page=parameter/PICK_ROWS; } break;
    case VALUE:
        if (parameter<count(s)) open_adjust(s,EDIT);
        break;
    case MINUS: case PLUS:
        adjust_value(s,id==MINUS);
#ifdef AMPERO_FLEX_PRIMARY
        if(FlexPrimaryLiveTarget(&draft,selected)) rc=FlexPrimaryLiveSlot(&draft,selected);
#endif
        break;
    case MEM: picker=MEMORIES; pick_page=memory/PICK_ROWS; break;
    case MEM_PREV: memory=(memory+FLEX_PRESET_COUNT-1)%FLEX_PRESET_COUNT; msg="Select a memory, then Load or Save."; break;
    case MEM_NEXT: memory=(memory+1)%FLEX_PRESET_COUNT; msg="Select a memory, then Load or Save."; break;
    case LOAD: case SAVE:
#ifdef AMPERO_FLEX_PRIMARY
        if(id==SAVE && memory<FLEX_LEGACY_MEMORY_COUNT) {
            const FlexAssignments unset={0};
            if(memcmp(&draft.assign,&unset,sizeof unset)) {
                notice(h,"Use Memory 9-64 to save CTRL / EXP assignments.");
                return;
            }
        }
#endif
    /* fall through to the shared confirmation and action path. */
    case BLANK: case DUAL: case DRIVE:
        if (was!=(unsigned)id) {
            confirm=id; msg=id==SAVE ? "Tap Confirm save to overwrite this memory." : "Tap again to replace the draft. Live sound is unchanged."; break;
        }
        if (id==SAVE) { rc=FlexPresetSave(memory,&draft); msg="Saved to selected memory."; }
        else if (id==LOAD) { rc=FlexPresetLoad(memory,&draft); msg="Loaded into draft. Tap Apply to hear it."; }
        else { FlexPresetInit(&draft,id==DUAL ? 1 : id==DRIVE ? 2 : 0); msg="Example loaded. Tap Apply to hear it."; }
        if (rc==FLEX_WIRE_OK && id!=SAVE) { library=0; selected=0; parameter=0; }
        break;
    default: return;
    }
    refresh(h);
    notice(h,rc==FLEX_WIRE_OK ? (picker ? picker_hint() : msg) : failure(rc));
}

#ifdef AMPERO_FLEX_PRIMARY
void FlexScreenTick(uint32_t now)
{
    if(!win || GetBankNum()!=draft_bank) return;
    unsigned done=FlexPrimaryLearnUpdate(&draft,learn_seen);
    if(done) {
        unsigned k=FlexLearnKnob(draft.slots[selected].category,draft.slots[selected].model);
        if((done&(1u<<selected)) && k<FLEX_WIRE_KNOBS) {
            if(picker==ADJUST) {
                adjust_before[k]=0;
                adjust_audible.knobs[k]=0;
            }
            if(value_swipe.state!=FLEX_SWIPE_IDLE && swipe_knob==k) {
                swipe_dirty=0;
                value_swipe.state=FLEX_SWIPE_IGNORE;
            }
        }
        refresh(win);
    }
    if(!swipe_dirty || (uint32_t)(now-swipe_time)<30) return;
    swipe_dirty=0;
    swipe_time=now;
    if(GetBankNum()!=draft_bank) return;
    unsigned rc=FLEX_WIRE_UNSUPPORTED;
    if(FlexPrimaryLiveTarget(&draft,selected)) {
        if(picker==ADJUST) preview_sent=1;
        rc=FlexPrimaryLiveSlot(&draft,selected);
    }
    notice(win,rc==FLEX_WIRE_OK ? "Live preview. Save patch to keep the sound." :
           rc==FLEX_WIRE_UNSUPPORTED ? "Draft only. Apply this chain to hear changes." : failure(rc));
}

int FlexScreenTouch(int x,int y,int pressed,uint32_t now)
{
    if(!win) return 0;
    if(value_swipe.state==FLEX_SWIPE_IDLE) {
        if(!pressed) return 0;
        unsigned k=parameter;
        if(picker==ADJUST) {
            if(x<BAR_X || x>=BAR_X+BAR_WIDTH || y<ROW_Y) return 0;
            unsigned row=(y-ROW_Y)/ROW_PITCH;
            if(row>=adjust_rows(count(&draft.slots[selected])) || (y-ROW_Y)%ROW_PITCH>=ROW_HEIGHT) return 0;
            k=adjust_first+row;
        } else if(picker!=EDIT || library || x<450 || x>=698 || y<314 || y>=384) return 0;
        if(k>=count(&draft.slots[selected])) return 0;
        value_swipe=(FlexSwipe){x,y,FLEX_SWIPE_WAIT};
        swipe_knob=k;
        swipe_start=draft.slots[selected].knobs[k];
        swipe_time=now-30u;
    } else if(!pressed) {
        unsigned state=value_swipe.state;
        value_swipe.state=FLEX_SWIPE_IDLE;
        if(swipe_dirty) FlexScreenTick(swipe_time+30);
        if(state==FLEX_SWIPE_WAIT && picker==EDIT && GetBankNum()==draft_bank) released(win,VALUE);
    } else {
        int delta=flex_swipe_move(&value_swipe,x,y);
        if(value_swipe.state==FLEX_SWIPE_DRAG && GetBankNum()==draft_bank) {
            FlexWireSlot *s=&draft.slots[selected];
            unsigned lo=FlexPresetKnobMin(s,swipe_knob), hi=FlexPresetParamMax(s,swipe_knob);
            if(hi>UINT16_MAX) hi=UINT16_MAX;
            unsigned width=picker==ADJUST?BAR_WIDTH-20:220;
            if(FlexPresetChangeValue(s,swipe_knob,flex_swipe_value(swipe_start,lo,hi,width,delta))) {
                parameter=swipe_knob;
                swipe_dirty=1;
                refresh(win);
            }
        }
    }
    return 1;
}
#endif

static void callback(WM_MESSAGE *m)
{
    switch (m->MsgId) {
    case WM_INIT_DIALOG: build(m->hWin); break;
    case WM_NOTIFY_PARENT:
        if (m->Data.v==WM_NOTIFICATION_RELEASED) released(m->hWin,WM_GetId(m->hWinSrc));
        break;
    default: WM_DefaultProc(m); break;
    }
}

void FlexScreenOpen(void)
{
    if (win) return;
#ifdef AMPERO_FLEX_PRIMARY
    value_swipe.state=FLEX_SWIPE_IDLE;
    swipe_dirty=0;
    home_control=home_request;
    home_request=0;
    draft_bank=GetBankNum();
    FlexPrimaryLearnUpdate(NULL,learn_seen);
    draft_status=FlexPrimaryGetDraft(&draft);
    if(home_control && draft_status!=FLEX_WIRE_OK) return;
    if (draft_status!=FLEX_WIRE_OK) FlexPresetInit(&draft,0);
    selected=0; parameter=0;
#else
    if (!initialized) { FlexPresetInit(&draft,0); initialized=1; }
#endif
    library=0; confirm=0; picker=EDIT;
    win=GUI_CreateDialogBox(layout,GUI_COUNTOF(layout),callback,WM_HBKWIN,0,0);
    if (win) WM_MakeModal(win);
}
#ifdef AMPERO_FLEX_PRIMARY
void FlexScreenRequestHome(unsigned control,int bind)
{
    if(control>=FLEX_QUICK_COUNT) return;
    home_request=control+1;
    home_bind=bind!=0;
}
#endif
void FlexScreenClose(void)
{
    if (win) { WM_HWIN closing=win; win=0; GUI_EndDialog(closing,0); }
}
int FlexScreenIsOpen(void) { return win!=0; }
#endif
