/*
 * 将脚踏开关动作映射为预设切换、效果控制及循环录音等操作。
 * Maps footswitch actions to preset selection, effect control and looper operations.
 */

#include "FS_FunDef.h"
#ifdef AMPERO_FLEX_PRIMARY
#include "flexible_preset.h"
#endif

static void SelePatch1(uint16_t HoldFlag, uint32_t tick);
static void SelePatch2(uint16_t HoldFlag, uint32_t tick);
static void SelePatch3(uint16_t HoldFlag, uint32_t tick);
static void SelePatchInc(uint16_t HoldFlag, uint32_t tick);
static void SelePatchDec(uint16_t HoldFlag, uint32_t tick);
static void SeleBankInc(uint16_t HoldFlag, uint32_t tick);
static void SeleBankhDec(uint16_t HoldFlag, uint32_t tick);
static void OpenLoop(uint16_t HoldFlag, uint32_t tick);
static void OpenDrum(uint16_t HoldFlag, uint32_t tick);
static void OpenTuner(uint16_t HoldFlag, uint32_t tick);
static void CTRL_TAP(uint16_t HoldFlag, uint32_t tick);
static void Fs_FX1OnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_FX2OnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_AMPOnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_NROnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_CABOnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_EQOnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_FX3OnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_DLYOnOff(uint16_t HoldFlag, uint32_t tick);
static void Fs_RVBOnOff(uint16_t HoldFlag, uint32_t tick);
static void FS_NOP(uint16_t HoldFlag, uint32_t tick);

void SeleBank(uint16_t BankNum, uint16_t PatchNum, uint16_t HoldFlag, uint32_t tick);
void SelePatch(uint16_t BankNum, uint16_t PatchNum, uint16_t HoldFlag, uint32_t tick);
static void SelePatchIncAndTap(uint16_t HoldFlag, uint32_t tick);
static void SelePatchDecAndCtrl(uint16_t HoldFlag, uint32_t tick);
FS_t FS1_Fun_Click[FS_MAX_FUN] = {
	SelePatch1,
	SelePatch2,
	SelePatch3,
	OpenLoop,
	OpenDrum,
	OpenTuner,
	SeleBankInc,
	SeleBankhDec,
	CTRL_TAP,
	SelePatchIncAndTap,
	SelePatchDecAndCtrl,
	Fs_FX1OnOff,
	Fs_FX2OnOff,
	Fs_AMPOnOff,
	Fs_NROnOff,
	Fs_CABOnOff,
	Fs_EQOnOff,
	Fs_FX3OnOff,
	Fs_DLYOnOff,
	Fs_RVBOnOff,
	FS_NOP,
};

static void LOOP_REC_PLAY(uint16_t HoldFlag, uint32_t tick);
static void LOOP_STOP(uint16_t HoldFlag, uint32_t tick);
static void LOOP_PAGE(uint16_t HoldFlag, uint32_t tick);
static void DRUM_ON_OFF(uint16_t HoldFlag, uint32_t tick);
static void DRUM_PAGE(uint16_t HoldFlag, uint32_t tick);
static void TUNER_PAGE(uint16_t HoldFlag, uint32_t tick);
static void BANK_INC(uint16_t HoldFlag, uint32_t tick);
static void BANK_DEC(uint16_t HoldFlag, uint32_t tick);
static void TAP_TEMPO(uint16_t HoldFlag, uint32_t tick);
static void PATCH_INC(uint16_t HoldFlag, uint32_t tick);
static void PATCH_DEC(uint16_t HoldFlag, uint32_t tick);
static void EXP_ON_OFF(uint16_t HoldFlag, uint32_t tick);

static void FS_CTRL_1(uint16_t HoldFlag, uint32_t tick);
static void FS_CTRL_2(uint16_t HoldFlag, uint32_t tick);
static void FS_CTRL_3(uint16_t HoldFlag, uint32_t tick);

FS_t FS_L_R_Fun_Click[FS_MAX_FUN] = {
    FS_CTRL_1,
    FS_CTRL_2,
    FS_CTRL_3,
	LOOP_REC_PLAY,
	LOOP_STOP,
	LOOP_PAGE,
	DRUM_ON_OFF,
	DRUM_PAGE,
	TUNER_PAGE,
	BANK_INC,
	BANK_DEC,
	TAP_TEMPO,
	PATCH_INC,
	PATCH_DEC,
	Fs_FX1OnOff,
	Fs_FX2OnOff,
	Fs_AMPOnOff,
	Fs_NROnOff,
	Fs_CABOnOff,
	Fs_EQOnOff,
	Fs_FX3OnOff,
	Fs_DLYOnOff,
	Fs_RVBOnOff,
};

void FS_L_R_FUN_Proces(uint16_t HoldFlag, uint16_t FS_Num, uint32_t tick)
{
#line 111
	_assert_((FS_Num == 11) || (FS_Num == 13));
#line 106

	uint16_t FS_Fun = 0;
	GetFS_Fun(FS_Num, &FS_Fun);
	FS_L_R_Fun_Click[FS_Fun](HoldFlag, tick);
}

void FS_FUN_Proces(uint16_t HoldFlag, uint16_t FS_Num, uint32_t tick)
{
	uint16_t FS_Fun = 0;
	GetFS_Fun(FS_Num, &FS_Fun);
	FS1_Fun_Click[FS_Fun](HoldFlag, tick);
}

static void LOOP_REC_PLAY(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t State;
	GetLoopState(&State, 1);
	if (State == 0)
	{
		SetLoopState(1);
	}
	else if (State == 1)
	{
		SetLoopState(2);
	}
	else if (State == 2)
	{
		SetLoopState(3);
	}
	else if (State == 3)
	{
		SetLoopState(2);
	}
	else if (State == 4)
	{
		SetLoopState(2);
	}
	else if(State == 5)
	{
		SetLoopState(1);	
	}
}

static void LOOP_STOP(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t State;
	GetLoopState(&State, 1);
	#if 0	
	if(State == 1 || State == 3)
	{
		SetLoopState(5);
	}
	else 
	{
		SetLoopState(4);
	}
	#endif
	SetLoopState(4);
}

static void LOOP_PAGE(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=LOOP_WORK_STATE)
	{
		StateSele(LOOP_WORK_STATE);
	}
	else
	{
		StateSele(GetPageUpState());
	}
}

static void DRUM_ON_OFF(uint16_t HoldFlag, uint32_t tick)
{
	uint8_t  Drumonoff;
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
}

static void DRUM_PAGE(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=DRUM_WORK_STATE)
	{
		StateSele(DRUM_WORK_STATE);
	}
	else
	{
		StateSele(GetPageUpState());
	}
}

static void TUNER_PAGE(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=TUNER_WORK_STATE)
	{
		TunerONOFF(1);
		StateSele(TUNER_WORK_STATE);
	}
	else
	{
		TunerONOFF(0);
		StateSele(GetPageUpState());
	}
}

static void BANK_INC(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag,PreBankVal;
	GetBankPreSeleFlag(&BankPreSeleFlag); 

	if((BankPreSeleFlag == 0))
	{
		BankNum = GetBankNum();

		PatchNum = BankNum - ((int)(BankNum/3))*3;
		BankNum += 3;

		if(BankNum >= TOTAL_BANK_NUM)
			BankNum = PatchNum;
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	}
	else
	{
		if((GetState() == NORMAL_WORKING_STATE)||(GetState() == LOCKED_STATE))
		{
			GetPreBankVal(&PreBankVal);	
			PatchNum = PreBankVal - ((int)(PreBankVal/3))*3;
			PreBankVal += 3;

			if(PreBankVal >= TOTAL_BANK_NUM)
				PreBankVal = PatchNum;
			SetPreBankVal(PreBankVal);
		}
	}
}

static void BANK_DEC(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag,PreBankVal;
	GetBankPreSeleFlag(&BankPreSeleFlag); 

	if((BankPreSeleFlag == 0))
	{
		BankNum = GetBankNum();
		PatchNum = BankNum - ((int)(BankNum/3))*3;
		if(BankNum >= 3)
			BankNum -= 3;
		else
			if(PatchNum == 0)
				BankNum = TOTAL_BANK_NUM  - 3 ;
			else if(PatchNum == 1)
				BankNum = TOTAL_BANK_NUM  - 2 ;
			else 
				BankNum = TOTAL_BANK_NUM  - 1 ;	
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	}
	else
	{
		if((GetState() == NORMAL_WORKING_STATE)||(GetState() == LOCKED_STATE))
		{
			GetPreBankVal(&PreBankVal);	
			PatchNum = PreBankVal - ((int)(PreBankVal/3))*3;
			if(PreBankVal >= 3)
				PreBankVal -= 3;
			else
				if(PreBankVal == 0)
					PreBankVal = TOTAL_BANK_NUM  - 3 ;
				else if(PatchNum == 1)
					PreBankVal = TOTAL_BANK_NUM  - 2 ;
				else 
					PreBankVal = TOTAL_BANK_NUM  - 1 ;	
			SetPreBankVal(PreBankVal);
		}
	}
}

static void TAP_TEMPO(uint16_t HoldFlag, uint32_t tick)
{
	static uint32_t temiTickCun=0, temiTick=0;
	uint16_t BpmVal;
	uint16_t TepTempoTime;
	uint16_t synconoff;
	static uint16_t BpmVal_save = 0;
	static uint8_t flag=1;

	GetBpmSync(&synconoff);

	if(flag == 1)
	{
		GetDrumBpmVal(&BpmVal_save);
		flag=0;
	}

	if(HoldFlag == 0)
	{
		if(temiTickCun == 0)
		{
			SetTapTemmpoVal(500);
			temiTick = tick;
			temiTickCun++;
		}
		else
		{
			if((tick - temiTick)>3000)
			{
				temiTick = tick;
				return;
			}
			else if((tick - temiTick)>1500)
				TepTempoTime = 1500;
			else if((tick - temiTick)<240)
				TepTempoTime = 240;
			else
				TepTempoTime = (tick - temiTick);

			SetTapTemmpoVal(TepTempoTime);

			BpmVal = (uint16_t)((float)(60000.f/TepTempoTime)+0.5f);
			if(BpmVal>250)
				BpmVal = 250;
			if(BpmVal<40)
				BpmVal = 40;

			if (synconoff == 1)
			{
				SetDrumBpmVal(BpmVal);
			}

			temiTick = tick;
		}	
	}
	else
	{
		flag=1;
		temiTick = temiTickCun=0;
	}
}

static void PATCH_INC(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
	BankNum = GetBankNum();
	BankNum++;
	if(BankNum > (TOTAL_BANK_NUM-1))
		BankNum = 0;
	ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void PATCH_DEC(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
	BankNum = GetBankNum();
	if(BankNum > 0)
	{
		BankNum--;
	}
	else
	{
		BankNum = TOTAL_BANK_NUM-1;
	}
	ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void EXP_ON_OFF(uint16_t HoldFlag, uint32_t tick)
{
}

static void SelePatch1(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag,PreBankVal;

	GetBankPreSeleFlag(&BankPreSeleFlag); 
	GetPreBankVal(&PreBankVal);	
	BankNum = GetBankNum();

	if((PreBankVal != BankNum)&&(BankPreSeleFlag == 1))
	{
		BankNum = PreBankVal;
	}

	PatchNum = BankNum - ((int)(BankNum/3))*3;

	if((PatchNum != 0)||(PreBankVal != GetBankNum()))
	{
		BankNum = (((int)(BankNum/3))*3) + 0;
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	}
}

static void SelePatch2(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag,PreBankVal;

	GetBankPreSeleFlag(&BankPreSeleFlag); 
	GetPreBankVal(&PreBankVal);	
	BankNum = GetBankNum();

	if((PreBankVal != BankNum)&&(BankPreSeleFlag == 1))
	{
		BankNum = PreBankVal;
	}

	PatchNum = BankNum - ((int)(BankNum/3))*3;

	if((PatchNum != 1)||(PreBankVal != GetBankNum()))
	{
		BankNum = (((int)(BankNum/3))*3) + 1;
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	}
}

static void SelePatch3(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag,PreBankVal;

	GetBankPreSeleFlag(&BankPreSeleFlag); 
	GetPreBankVal(&PreBankVal);	
	BankNum = GetBankNum();

	if((PreBankVal != BankNum)&&(BankPreSeleFlag == 1))
	{
		BankNum = PreBankVal;
	}

	PatchNum = BankNum - ((int)(BankNum/3))*3;

	if((PatchNum != 2)||(PreBankVal != GetBankNum()))
	{
		BankNum = (((int)(BankNum/3))*3) + 2;
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	}
}

static void SelePatchIncAndTap(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
    if(HardwareParamter.FsMode[1] == 0)
    {
        BankNum = GetBankNum();
        BankNum++;
        if(BankNum > (TOTAL_BANK_NUM-1))
            BankNum = 0;

        ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
    }
    else
    {
        TAP_TEMPO(HoldFlag,tick);
    }
}

static void SelePatchDecAndCtrl(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
    if(HardwareParamter.FsMode[0] == 0)
    {
        BankNum = GetBankNum();

        if(BankNum > 0)
        {
            BankNum--;
        }
        else
        {
            BankNum = TOTAL_BANK_NUM-1;
        }	
        ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
    }
    else
    {
        FS_CTRL_1(HoldFlag,tick);
    }
}

static void SelePatchInc(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
	BankNum = GetBankNum();
	BankNum++;
	if(BankNum > (TOTAL_BANK_NUM-1))
		BankNum = 0;

	ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void SelePatchDec(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum;
	BankNum = GetBankNum();

	if(BankNum > 0)
	{
		BankNum--;
	}
	else
	{
		BankNum = TOTAL_BANK_NUM-1;
	}

	ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void SeleBankInc(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
	uint16_t BankPreSeleFlag;
	GetBankPreSeleFlag(&BankPreSeleFlag); 

	BankNum = GetBankNum();

	PatchNum = BankNum - ((int)(BankNum/3))*3;
	BankNum += 3;

	if(BankNum >= TOTAL_BANK_NUM)
		BankNum = PatchNum;
	ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void SeleBankhDec(uint16_t HoldFlag, uint32_t tick)
{
	uint32_t BankNum, PatchNum;
		BankNum = GetBankNum();
		PatchNum = BankNum - ((int)(BankNum/3))*3;
		if(BankNum >= 3)
			BankNum -= 3;
		else
			if(PatchNum == 0)
				BankNum = TOTAL_BANK_NUM  - 3 ;
			else if(PatchNum == 1)
				BankNum = TOTAL_BANK_NUM  - 2 ;
			else 
				BankNum = TOTAL_BANK_NUM  - 1 ;	
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
}

static void OpenLoop(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=LOOP_WORK_STATE)
	{
		StateSele(LOOP_WORK_STATE);
	}
	else
	{
		StateSele(GetPageUpState());
	}
}

static void OpenDrum(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=DRUM_WORK_STATE)
	{
		StateSele(DRUM_WORK_STATE);
	}
	else
	{
		StateSele(GetPageUpState());
	}
}

static void OpenTuner(uint16_t HoldFlag, uint32_t tick)
{
	if(GetState()!=TUNER_WORK_STATE)
	{
		TunerONOFF(1);
		StateSele(TUNER_WORK_STATE);
	}
	else
	{
		TunerONOFF(0);
		StateSele(GetPageUpState());
	}
}

static void FS_NOP(uint16_t HoldFlag, uint32_t tick)
{
	__NOP();
}

static void CTRL_TAP(uint16_t HoldFlag, uint32_t tick)
{
	static uint32_t temiTickCun=0, temiTick=0;
	uint16_t CTRLMode[MAX_ALGOR_NUM];
	uint16_t Algor;
	uint16_t OFFON;
	uint16_t TepTempoTime;

	if(HoldFlag == 0)
	{
		if(HardwareParamter.PresetPara.CTRL_TAP_Flag!=0)
		{
			if(temiTickCun == 0)
			{
				SetTapTemmpoVal(500);
				temiTick = tick;
				temiTickCun++;
			}
			else
			{
				if((tick - temiTick)>3000)
				{
					temiTick = tick;
					return;
				}
				else if((tick - temiTick)>1500)
					TepTempoTime = 1500;
				else if((tick - temiTick)<240)
					TepTempoTime = 240;
				else
					TepTempoTime = (tick - temiTick);

				SetTapTemmpoVal(TepTempoTime);

				temiTick = tick;
			}
		}
		else
		{
#ifdef AMPERO_FLEX_PRIMARY
            FS_CTRL_1(HoldFlag,tick);
            return;
#endif
			GetCTRLModeBit(0,CTRLMode);
			for(int i=0;i<MAX_ALGOR_NUM;i++)
			{
				if(i>=FX1_ALGOR_NUM && i<=REVB_ALGOR_NUM)
				{
					GetAlgor(i, &Algor, &OFFON);
					if(CTRLMode[i] == 1)
						AlgorOFFON(i,  Algor,  !OFFON);
				}
			}
			uint16_t CTRL_TAP_Fun;
			GetCTRL_ModeLED(&CTRL_TAP_Fun);
			CTRL_TAP_Fun = !CTRL_TAP_Fun;
			SetCTRL_ModeLED(CTRL_TAP_Fun);
		}
	}
	else
	{
		uint16_t CTRL_TAP_Fun;
		GetCTRL_TAP_Fun(&CTRL_TAP_Fun);

		CTRL_TAP_Fun = !CTRL_TAP_Fun;

		SetCTRL_TAP_Fun(CTRL_TAP_Fun);

		if(CTRL_TAP_Fun == 1)
			temiTick = temiTickCun=0;
	}
}

void SeleBank(uint16_t BankNum, uint16_t PatchNum, uint16_t HoldFlag, uint32_t tick)
{
	if(BankNum < TOTAL_BANK_NUM)
		ReadParaSet(BankNum, 1, (PresetPara_t*)&HardwareParamter.PresetPara);
	else
		while(1)
			__NOP();
}

void SelePatch(uint16_t BankNum, uint16_t PatchNum, uint16_t HoldFlag, uint32_t tick)
{
	switch(PatchNum)
	{
		case 0:
			SelePatch1(0, 0);
			break;
		case 1:
			SelePatch2(0, 0);
			break;
		case 2:
			SelePatch3(0, 0);
			break;
		default:
			SelePatch1(0, 0);
			break;
	}
}

static void Fs_FX1OnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(FX1_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(FX1_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_FX2OnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(FX2_DRV_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(FX2_DRV_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_AMPOnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(AMP_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(AMP_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_NROnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(NR_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(NR_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_CABOnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(IR_CAB_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(IR_CAB_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_EQOnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(EQ_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(EQ_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_FX3OnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(FX3_MOD_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(FX3_MOD_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_DLYOnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(DLY_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(DLY_ALGOR_NUM, Algor, !OFFON);
}

static void Fs_RVBOnOff(uint16_t HoldFlag, uint32_t tick)
{
	uint16_t Algor;
	uint16_t OFFON;
	GetAlgor(REVB_ALGOR_NUM, &Algor, &OFFON);
	SetAlgor(REVB_ALGOR_NUM, Algor, !OFFON);
}

void CTRL_FUNC(uint16_t index)
{
    uint16_t Algor;
	uint16_t OFFON;
    uint16_t CTRLMode[MAX_ALGOR_NUM];
    GetCTRLModeBit(index,CTRLMode);
    for(int i=0;i<MAX_ALGOR_NUM;i++)
    {
        if(i>=FX1_ALGOR_NUM && i<=REVB_ALGOR_NUM)
        {
            GetAlgor(i, &Algor, &OFFON);
            if(CTRLMode[i] == 1)
                AlgorOFFON(i,  Algor,  !OFFON);
        }
    }
}

static void FS_CTRL_1(uint16_t HoldFlag, uint32_t tick)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)HoldFlag;
    (void)tick;
    if(FlexPrimaryRunCtrl(0)!=FLEX_WIRE_OK) return;
#else
    CTRL_FUNC(0);
#endif
    uint16_t CTRL_TAP_Fun;
    GetCTRL_ModeLED(&CTRL_TAP_Fun);
    SetCTRL_ModeLED(!CTRL_TAP_Fun);
}

static void FS_CTRL_2(uint16_t HoldFlag, uint32_t tick)
{
#ifdef AMPERO_FLEX_PRIMARY
    if(FlexPrimaryRunCtrl(1)!=FLEX_WIRE_OK) return;
#else
    CTRL_FUNC(1);
#endif
	uint16_t CTRL2_FS_Fun;
    GetCTRL2_FS(&CTRL2_FS_Fun);
    SetCTRL2_FS(!CTRL2_FS_Fun);
}

static void FS_CTRL_3(uint16_t HoldFlag, uint32_t tick)
{
#ifdef AMPERO_FLEX_PRIMARY
    if(FlexPrimaryRunCtrl(2)!=FLEX_WIRE_OK) return;
#else
    CTRL_FUNC(2);
#endif
	uint16_t CTRL3_FS_Fun;
    GetCTRL3_FS(&CTRL3_FS_Fun);
    SetCTRL3_FS(!CTRL3_FS_Fun);
}
