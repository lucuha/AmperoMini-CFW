/*
 * 管理 MCU 的预设、全局音频设置与效果参数，并将变更同步给 DSP。
 * Manages presets, global audio settings and effect parameters on the MCU and sends changes to the DSP.
 */

#define APP_ASSERT_FILE "..\\..\\Drivers\\audio\\audio.c"
#include "audio.h"
#ifdef AMPERO_FLEX_CHAIN
#include "flexible_preset.h"
#ifdef AMPERO_FLEX_PRIMARY
#include "legacy_flex_migration.h"
#include "flexible_primary_store.h"
static uint16_t primary_omitted;
static uint8_t primary_recall_failed;
uint8_t FlexPrimaryRecallFailed(void){return primary_recall_failed;}
static uint8_t primary_recall_failure(void)
{
    primary_recall_failed=1;
    /* Preset navigation may already have advanced the preview, not audio. */
    SetPreBankVal(GetBankNum());
    return 1;
}
uint16_t FlexPrimaryOmissions(void){return primary_omitted;}
#endif
#endif
#include "AudioToMidi.h"
#include "effect_parameter_defaults.h"
#include "st7701_panel.h"
#include "looper_screen.h"

StructAudio_t StructAudio;

extern void NOP(void);

static void GlobalSave(void)
{
	StructAudio.GlobalSavetime = 10;
}

const uint16_t AudioAlgorCun[MAX_ALGOR_NUM] ={
	FX1_ALGOR_AMOUNT,FX2_DRV_ALGOR_AMOUNT,AMP_ALGOR_AMOUNT,
	NR_ALGOR_AMOUNT,IR_CAB_ALGOR_AMOUNT	,EQ_ALGOR_AMOUNT,
	FX3_MOD_ALGOR_AMOUNT,DLY_ALGOR_AMOUNT,	REVB_ALGOR_AMOUNT,
	DRUM_ALGOR_AMOUNT,	LOOP_ALGOR_AMOUNT,	Tuner_ALGOR_AMOUNT,
};

static void DefaultGlobalPara(GlobalPara_t * GlobalPara)
{
	for(int i=0;i<(sizeof(HardwareParamter.GlobalPara));i++)
		((uint8_t *)(&HardwareParamter.GlobalPara))[i] = 0;

	GlobalPara->BankNum = 0;

	GlobalPara->InputGain = 20;

	GlobalPara->UnbalOutputGain = 1;
	GlobalPara->BalOutputGain = 0;
	GlobalPara->UnbalOutputCABState = 0;
	GlobalPara->LCDBacklight = 50;
	GlobalPara->LCDContrast = 50;
	GlobalPara->USBMIDI_CH = 0;

	GlobalPara->USBAudioRec = 0x0101;

	GlobalPara->IRWavNum = 0;
	GlobalPara->DrumStyle = 0;
	GlobalPara->DrumBpm = 120;
	GlobalPara->DrumVol = 52;
	GlobalPara->LoopPRE_POST = 0;
	GlobalPara->LoopSpeed = 0;
	GlobalPara->LoopRev = 0;
	GlobalPara->LoopRecLevel = 255;
	GlobalPara->LoopLevel = 255;
	GlobalPara->TunerPitchVal = 440;
	GlobalPara->TunerMode = 0;

	GlobalPara->FS_Click[0] = FS_PATCH_DEC;
	GlobalPara->FS_Click[1] = FS_PATCH_INC;
	GlobalPara->FS_Click[2] = FS_None;
	GlobalPara->FS_Click[3] = FS_None;

	GlobalPara->FS_Hold[0] = FS_CTRL_TAP;
	GlobalPara->FS_Hold[1] = FS_CTRL_TAP;
	GlobalPara->FS_Hold[2] = FS_None;
	GlobalPara->FS_Hold[3] = FS_None;

	GlobalPara->FS1AndFS2_Click = FS_Tuner_OFFON;
	GlobalPara->FS2AndFS3_Click = FS_None;
	GlobalPara->FS3AndFS4_Click = FS_None;

	GlobalPara->Reserve[GLOBAL_LOOPERFS1_FUNC] = LOOPER_FS_RECPLAY;
	GlobalPara->Reserve[GLOBAL_LOOPERFS2_FUNC] = LOOPER_FS_STOPCLEAR;
	GlobalPara->Reserve[GLOBAL_LOOPERFS3_FUNC] = FS_None;
	GlobalPara->Reserve[GLOBAL_LOOPERFS4_FUNC] = FS_None;
	GlobalPara->Reserve[DISPLAY_SLEEP_TIME] = 5;

	GlobalPara->Reserve[EQ_ONOFF] = 0;
	for(uint8_t i=0;i<EQ_PARA_SIZE;i++)
	{
		GlobalPara->Reserve[EQ_PARA+i] = GetParaDefaultValGlobalEQ(i);
	}

	GlobalPara->NoCAB_Isolate = 0x0000;

	GlobalPara->BankPreSeleFlag = 0;

	GlobalPara->EXP2ConnectType = 0;

	GlobalPara->ExternalFS_L_Click = FS_L_R_CTRL1;
	GlobalPara->ExternalFS_L_Hold = FS_None;
	GlobalPara->ExternalFS_R_Click = FS_L_R_TAP_TEMPO;
	GlobalPara->ExternalFS_R_Hold = FS_None;
	GlobalPara->ExternalFS_L_AndFS_R_Click = FS_None;

	GlobalPara->USB_IN_Gain = 20;

	GlobalPara->USB_OUT_Gain = 20;

	GlobalPara->NameNumSel = 0;

	GlobalPara->DreamLoopSync = 1;

	GlobalPara->Reserve[GLOBAL_SKINTYPE] = 0;
	GlobalPara->Reserve[GLOBAL_LANGUAGETYPE] = 0;
	GlobalPara->Reserve[GLOBAL_BPM_SYNC] = 0;

	GlobalPara->Reserve[DISPLAY_SLEEP_TIME] = 5;

	for(int i=GLOBAL_MAX;i<(sizeof(GlobalPara->Reserve)/sizeof(GlobalPara->Reserve[0]));i++)
		GlobalPara->Reserve[i] = 0;

	GlobalPara->gamedata.curLevel = 1;
	GlobalPara->gamedata.curScore = 0;
	GlobalPara->gamedata.curBgmVol = 6;
	GlobalPara->gamedata.curKeySoundVol = 8;
	GlobalPara->gamedata.CRC = 0;
	memset((void *)GlobalPara->gamedata.userInfo, 
			0, 
		sizeof(GlobalPara->gamedata.userInfo));
}

static void DefaultEXPCalibrationData(EXPCalibration_t * EXPCalibration)
{
	EXPCalibration->EXPCalibrationMin[0] = 10;
	EXPCalibration->EXPCalibrationMax[0] = 150;
	EXPCalibration->EXPTrigger[0] = 160;

	EXPCalibration->EXPCalibrationMin[1] = 10;
	EXPCalibration->EXPCalibrationMax[1] = 150;
	EXPCalibration->EXPTrigger[1] = 255;
}

static void DefaultPresetPara(PresetPara_t * PresetPara)
{
	StrCopy(PresetPara->PresetName, (uint8_t *)"DefaultPresetPara");

	PresetPara->PatchVol = 255;
	PresetPara->volPosition = 0;

	for(int i = 0; i<ALGOR_TYPE_NUM; i++)
	{
		PresetPara->AlgorProcessSequence[i] = i;
	}

	uint16_t algorEncode;
	for(int i=FX1_ALGOR_NUM;i<=(REVB_ALGOR_NUM);i++)
	{
		AlgorNumberToEncode(i, 0, &algorEncode);
		PresetPara->LoadAlgorNum[i] = algorEncode;	
	}

	PresetPara->LoadAlgorNum[DRUM_ALGOR_NUM] = 0;
	PresetPara->LoadAlgorNum[LOOP_ALGOR_NUM] = 0;
	PresetPara->LoadAlgorNum[Tuner_ALGOR_NUM] = 0;

	for(int i = 0; i<9; i++)
	{
		for(int j=0;j<GetPareNum(i, PresetPara->LoadAlgorNum[i]);j++)
		{
			PresetPara->AlgorPresetPara[i][j] = \
				GetParaDefaultValue(i, PresetPara->LoadAlgorNum[i], j);
		}

		PresetPara->AlgorOFFON[i] = ALGOR_OFF;
	}

	PresetPara->EXPTarget[0] = EXP_CONTROL_TYPE_ALGOR_PARA;
	PresetPara->EXPTarget[1] = EXP_CONTROL_TYPE_ALGOR_PARA;

	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		PresetPara->EXPTargetAlgorMode[0][i] = 0x00FF;
		PresetPara->EXPTargetAlgorEffect[0][i] = 0;
		PresetPara->EXPTargetAlgorEffectParaNum[0][i] = 0;
	}
	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		PresetPara->EXPTargetAlgorMode[1][i] = 0x00FF;
		PresetPara->EXPTargetAlgorEffect[1][i] = 0;
		PresetPara->EXPTargetAlgorEffectParaNum[1][i] = 0;
	}

	for(int i=0;i<EXP_NUM;i++)
	{
		PresetPara->EXPTargetVolMin[i] = 0;
		PresetPara->EXPTargetVolMax[i] = 100;
		PresetPara->EXPTargetVolCurve[i] = EXP_CURVE_LINE;
	}

	for(int i=0;i<EXP_NUM;i++)
	{
		for(int j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			PresetPara->EXPTargetAlgorMin[i][j] = 0;
			PresetPara->EXPTargetAlgorMax[i][j] = 100;
			PresetPara->EXPTargetAlgorCurve[i][j] = EXP_CURVE_LINE;
		}
	}

	PresetPara->CTRL_TAP_Flag = 0;

	PresetPara->CTRL_Fun = 0;

	PresetPara->CTRL_LED = 0;

	PresetPara->TepTempoTime = (60000/120);

	PresetPara->CTRLFunModel[FX1_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[FX2_DRV_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[AMP_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[NR_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[IR_CAB_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[EQ_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[FX3_MOD_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[DLY_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[REVB_ALGOR_NUM] = 1;
	PresetPara->CTRLFunModel[DRUM_ALGOR_NUM] = 0;
	PresetPara->CTRLFunModel[LOOP_ALGOR_NUM] = 0;
	PresetPara->CTRLFunModel[Tuner_ALGOR_NUM] = 0;

	PresetPara->QuickAccessKnobTargetMode[0] = 0x00FF;
	PresetPara->QuickAccessKnobTargetEffect[0] = 0;
	PresetPara->QuickAccessKnobTargetAlgorParaNum[0] = 0;
	PresetPara->QuickAccessKnobTargetMode[1] = 0x00FF;
	PresetPara->QuickAccessKnobTargetEffect[1] = 0;
	PresetPara->QuickAccessKnobTargetAlgorParaNum[1] = 0;
	PresetPara->QuickAccessKnobTargetMode[2] = 0x00FF;
	PresetPara->QuickAccessKnobTargetEffect[2] = 0;
	PresetPara->QuickAccessKnobTargetAlgorParaNum[2] = 0;

	PresetPara->FileNum = 0;
}

static void PresetParaCheck(PresetPara_t * PresetPara)
{
	uint32_t flag = 0;
	uint32_t para;

	for(flag=0;flag<NAME_SIZE;flag++)
	{
		if(PresetPara->PresetName[flag]!='\0')
		{
			if(PresetPara->PresetName[flag]>127)
			{
				flag = NAME_SIZE;
				break;
			}
		}
		else
		{
			break;
		}
	}
	if(flag>0 && flag<NAME_SIZE)
	{
		__NOP();
	}
	else
	{
		StrCopy(PresetPara->PresetName, (uint8_t *)"DefaultPresetPara");
	}

	int Flag = 0;
	for(int i=0;i<(DRUM_ALGOR_NUM);i++)
	{
		Flag=0;
		for(int j=0;j<(DRUM_ALGOR_NUM);j++)
		{
			if(PresetPara->AlgorProcessSequence[j] == i)
			{
				Flag++;
			}
		}
		if(Flag != 1)
		{
			for(int i = 0; i<ALGOR_TYPE_NUM; i++)
			{
				PresetPara->AlgorProcessSequence[i] = i;
			}
		}
	}

	if(PresetPara->PatchVol>255)
		PresetPara->PatchVol=255;

	for(int i=FX1_ALGOR_NUM;i<=(REVB_ALGOR_NUM);i++)
	{
		if(PresetPara->LoadAlgorNum[i]>=AudioAlgorCun[i])
			PresetPara->LoadAlgorNum[i]= 0;
	}

	if(PresetPara->LoadAlgorNum[DRUM_ALGOR_NUM]!=0)
		PresetPara->LoadAlgorNum[DRUM_ALGOR_NUM]= 0;
	if(PresetPara->LoadAlgorNum[LOOP_ALGOR_NUM]!=0)
		PresetPara->LoadAlgorNum[LOOP_ALGOR_NUM]= 0;
	if(PresetPara->LoadAlgorNum[Tuner_ALGOR_NUM]!=0)
		PresetPara->LoadAlgorNum[Tuner_ALGOR_NUM]= 0;

	for(int i = 0; i<9; i++)
	{
		for(int j=0;j<GetPareNum(i, PresetPara->LoadAlgorNum[i]);j++)
		{
			para = GetParaMaxVal(i, PresetPara->LoadAlgorNum[i], j);

			if(PresetPara->AlgorPresetPara[i][j] > para)
			{
				PresetPara->AlgorPresetPara[i][j] = \
					GetParaDefaultValue(i, PresetPara->LoadAlgorNum[i], j);
			}
		}

		if(PresetPara->AlgorOFFON[i]>1)
			PresetPara->AlgorOFFON[i]= ALGOR_OFF;
	}

	if(PresetPara->EXPTarget[0]!=EXP_CONTROL_TYPE_ALGOR_PARA)
		PresetPara->EXPTarget[0]= EXP_CONTROL_TYPE_ALGOR_PARA;
	if(PresetPara->EXPTarget[1]>EXP_CONTROL_TYPE_ALGOR_PARA)
		PresetPara->EXPTarget[1]= EXP_CONTROL_TYPE_ALGOR_PARA;

	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		if(PresetPara->EXPTargetAlgorMode[0][i]>8)
			if(PresetPara->EXPTargetAlgorMode[0][i]!=0xff)
				PresetPara->EXPTargetAlgorMode[0][i] = 0x00FF;
		if(PresetPara->EXPTargetAlgorMode[0][i]<=8)
		{
			if(PresetPara->EXPTargetAlgorEffect[0][i]!=\
			   PresetPara->LoadAlgorNum[PresetPara->EXPTargetAlgorMode[0][i]])
				PresetPara->EXPTargetAlgorEffect[0][i] = \
					PresetPara->LoadAlgorNum[PresetPara->EXPTargetAlgorMode[0][i]];

			if(PresetPara->EXPTargetAlgorEffectParaNum[0][i]>\
			   GetPareNum(PresetPara->EXPTargetAlgorMode[0][i],\
						   PresetPara->EXPTargetAlgorEffect[0][i]))
				PresetPara->EXPTargetAlgorEffectParaNum[0][i] = 0;
		}
	}
	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		if(PresetPara->EXPTargetAlgorMode[1][i]>8)
			if(PresetPara->EXPTargetAlgorMode[1][i]!=0xff)
			PresetPara->EXPTargetAlgorMode[1][i] = 0x00FF;

		if(PresetPara->EXPTargetAlgorMode[1][i]<=8)
		{
			if(PresetPara->EXPTargetAlgorEffect[1][i]!=\
			   PresetPara->LoadAlgorNum[PresetPara->EXPTargetAlgorMode[1][i]])
				PresetPara->EXPTargetAlgorEffect[1][i] = \
					PresetPara->LoadAlgorNum[PresetPara->EXPTargetAlgorMode[1][i]];

			if(PresetPara->EXPTargetAlgorEffectParaNum[1][i]>\
			   GetPareNum(PresetPara->EXPTargetAlgorMode[1][i],\
						   PresetPara->EXPTargetAlgorEffect[1][i]))
				PresetPara->EXPTargetAlgorEffectParaNum[1][i] = 0;
		}
	}

	for(int i=0;i<EXP_NUM;i++)
	{
		if(PresetPara->EXPTargetVolMin[i]>100)
			PresetPara->EXPTargetVolMin[i]= 0;
		if(PresetPara->EXPTargetVolMax[i]>100)
			PresetPara->EXPTargetVolMax[i]= 100;
		if(PresetPara->EXPTargetVolCurve[i]>EXP_CURVE_LOG)
			PresetPara->EXPTargetVolCurve[i]= EXP_CURVE_LINE;
	}

	for(int i=0;i<EXP_NUM;i++)
	{
		for(int j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(PresetPara->EXPTargetAlgorMin[i][j]>100)
				PresetPara->EXPTargetAlgorMin[i][j]= 0;
			if(PresetPara->EXPTargetAlgorMax[i][j]>100)
				PresetPara->EXPTargetAlgorMax[i][j]= 100;
			if(PresetPara->EXPTargetAlgorCurve[i][j]>EXP_CURVE_LOG)
				PresetPara->EXPTargetAlgorCurve[i][j]= EXP_CURVE_LINE;
		}
	}

	if(PresetPara->CTRL_TAP_Flag>1)
		PresetPara->CTRL_TAP_Flag = 0;

	if(PresetPara->CTRL_Fun>2)
		PresetPara->CTRL_Fun = 0;

	if(PresetPara->CTRL_LED>1)
		PresetPara->CTRL_LED = 0;

	if(PresetPara->TepTempoTime>(60000/40) || PresetPara->TepTempoTime<(60000/250))
		PresetPara->TepTempoTime = (60000/120);

	if(PresetPara->CTRLFunModel[FX1_ALGOR_NUM]>7)
		PresetPara->CTRLFunModel[FX1_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[FX2_DRV_ALGOR_NUM]>7)
		 PresetPara->CTRLFunModel[FX2_DRV_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[AMP_ALGOR_NUM]>7)
		PresetPara->CTRLFunModel[AMP_ALGOR_NUM] = 0;
	if(PresetPara->CTRLFunModel[NR_ALGOR_NUM]>7)
		PresetPara->CTRLFunModel[NR_ALGOR_NUM] = 0;
	if(PresetPara->CTRLFunModel[IR_CAB_ALGOR_NUM]>7)
		PresetPara->CTRLFunModel[IR_CAB_ALGOR_NUM] = 0;
	if(PresetPara->CTRLFunModel[EQ_ALGOR_NUM]>7)
		 PresetPara->CTRLFunModel[EQ_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[FX3_MOD_ALGOR_NUM]>7)
		 PresetPara->CTRLFunModel[FX3_MOD_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[DLY_ALGOR_NUM]>7)
		 PresetPara->CTRLFunModel[DLY_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[REVB_ALGOR_NUM]>7)
		 PresetPara->CTRLFunModel[REVB_ALGOR_NUM]= 0;
	if(PresetPara->CTRLFunModel[DRUM_ALGOR_NUM]>1)
		PresetPara->CTRLFunModel[DRUM_ALGOR_NUM] = 0;
	if(PresetPara->CTRLFunModel[LOOP_ALGOR_NUM]>1)
		PresetPara->CTRLFunModel[LOOP_ALGOR_NUM] = 0;
	if(PresetPara->CTRLFunModel[Tuner_ALGOR_NUM]>1)
		 PresetPara->CTRLFunModel[Tuner_ALGOR_NUM]= 0;

	if(PresetPara->QuickAccessKnobTargetMode[0]>13)
		if(PresetPara->QuickAccessKnobTargetMode[0]!=0xff)
		PresetPara->QuickAccessKnobTargetMode[0]= 0x00FF;
	if(PresetPara->QuickAccessKnobTargetMode[0]<8)
	{
		if(PresetPara->QuickAccessKnobTargetEffect[0]!=\
		   PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[0]])
			PresetPara->QuickAccessKnobTargetEffect[0]= \
				PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[0]];

		if(PresetPara->QuickAccessKnobTargetAlgorParaNum[0]>\
		   GetPareNum(PresetPara->QuickAccessKnobTargetMode[0],\
					  PresetPara->QuickAccessKnobTargetEffect[0]))
			PresetPara->QuickAccessKnobTargetAlgorParaNum[0]= 0;
	}

	if(PresetPara->QuickAccessKnobTargetMode[1]>13)
		if(PresetPara->QuickAccessKnobTargetMode[1]!=0xff)
		PresetPara->QuickAccessKnobTargetMode[1]= 0x00FF;
	if(PresetPara->QuickAccessKnobTargetMode[1]<8)
	{
		if(PresetPara->QuickAccessKnobTargetEffect[1]!=\
		   PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[1]])
			PresetPara->QuickAccessKnobTargetEffect[1]= \
				PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[1]];

		if(PresetPara->QuickAccessKnobTargetAlgorParaNum[1]>\
		   GetPareNum(PresetPara->QuickAccessKnobTargetMode[1],\
					  PresetPara->QuickAccessKnobTargetEffect[1]))
			 PresetPara->QuickAccessKnobTargetAlgorParaNum[1]= 0;
	}

	if(PresetPara->QuickAccessKnobTargetMode[2]>13)
		if(PresetPara->QuickAccessKnobTargetMode[2]!=0xff)
		PresetPara->QuickAccessKnobTargetMode[2]= 0x00FF;
	if(PresetPara->QuickAccessKnobTargetMode[2]<8)
	{
		if(PresetPara->QuickAccessKnobTargetEffect[2]!=\
		   PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[2]])
			PresetPara->QuickAccessKnobTargetEffect[2]= 
				PresetPara->LoadAlgorNum[PresetPara->QuickAccessKnobTargetMode[2]];

		if(PresetPara->QuickAccessKnobTargetAlgorParaNum[2]>\
		   GetPareNum(PresetPara->QuickAccessKnobTargetMode[2],\
					  PresetPara->QuickAccessKnobTargetEffect[2]))
			 PresetPara->QuickAccessKnobTargetAlgorParaNum[2]= 0;
	}

	if(PresetPara->FileNum>=IR_WAV_MAX_NUM)
		PresetPara->FileNum = 0;
}

static void GlobalParaCheck(GlobalPara_t * GlobalPara)
{
	if(GlobalPara->BankNum >= TOTAL_BANK_NUM)
		GlobalPara->BankNum = USER_BANK_NUM_MIN;

	if(GlobalPara->InputGain > 40)
		GlobalPara->InputGain = 20;

	if(GlobalPara->UnbalOutputGain>1)
		GlobalPara->UnbalOutputGain= 0;
	if(GlobalPara->BalOutputGain>1)
		GlobalPara->BalOutputGain= 0;
	if(GlobalPara->UnbalOutputCABState)
		GlobalPara->UnbalOutputCABState= 0;
	if(GlobalPara->LCDBacklight>100)
		GlobalPara->LCDBacklight= 50;
	if(GlobalPara->LCDContrast>100)
		GlobalPara->LCDContrast= 50;
	if(GlobalPara->USBMIDI_CH>16)
		GlobalPara->USBMIDI_CH= 0;

	if((GlobalPara->USBAudioRec&0x00ff)>1)
		GlobalPara->USBAudioRec = (GlobalPara->USBAudioRec&0xff00) | 1;
	if(((GlobalPara->USBAudioRec>>8)&0x00ff)>1)
		GlobalPara->USBAudioRec= ((GlobalPara->USBAudioRec&0x00ff) | (1<<8));

	if(GlobalPara->IRWavNum>=IR_WAV_MAX_NUM)
		GlobalPara->IRWavNum= 0;
	if(GlobalPara->DrumStyle>=DRUM_MAX_NUM)
		GlobalPara->DrumStyle= 0;
	if(GlobalPara->DrumBpm>250 || GlobalPara->DrumBpm<40)
		GlobalPara->DrumBpm= 120;
	if(GlobalPara->DrumVol>255)
		GlobalPara->DrumVol= 255;
	if(GlobalPara->LoopPRE_POST>1)
		GlobalPara->LoopPRE_POST= 0;
	if(GlobalPara->LoopSpeed>1)
		GlobalPara->LoopSpeed= 0;
	if(GlobalPara->LoopRev>1)
		GlobalPara->LoopRev= 0;
	if(GlobalPara->LoopRecLevel>255)
		GlobalPara->LoopRecLevel= 255;
	if(GlobalPara->LoopLevel>255)
		GlobalPara->LoopLevel= 255;
	if((GlobalPara->TunerPitchVal>475) || (GlobalPara->TunerPitchVal<415))
		GlobalPara->TunerPitchVal= 441;
	if(GlobalPara->TunerMode>2)
		GlobalPara->TunerMode= 0;

	if(GlobalPara->FS_Click[0]>=FS_MAX_FUN)
		GlobalPara->FS_Click[0]= FS_PATCH_DEC;
	if(GlobalPara->FS_Click[1]>=FS_MAX_FUN)
		GlobalPara->FS_Click[1]= FS_PATCH_INC;
	if(GlobalPara->FS_Click[2]>=FS_MAX_FUN)
		GlobalPara->FS_Click[2]= FS_None;
	if(GlobalPara->FS_Click[3]>=FS_MAX_FUN)
		GlobalPara->FS_Click[3]= FS_None;

	if(GlobalPara->FS_Hold[0]>=FS_MAX_FUN)
		GlobalPara->FS_Hold[0]= FS_CTRL_TAP;
	if(GlobalPara->FS_Hold[1]>=FS_MAX_FUN)
		GlobalPara->FS_Hold[1]= FS_CTRL_TAP;
	if(GlobalPara->FS_Hold[2]>=FS_MAX_FUN)
		GlobalPara->FS_Hold[2]= FS_None;
	if(GlobalPara->FS_Hold[3]>=FS_MAX_FUN)
		GlobalPara->FS_Hold[3]= FS_None;

	if(GlobalPara->FS1AndFS2_Click>=FS_MAX_FUN)
		GlobalPara->FS1AndFS2_Click= FS_Tuner_OFFON;
	if(GlobalPara->FS2AndFS3_Click>=FS_MAX_FUN)
		GlobalPara->FS2AndFS3_Click= FS_None;
	if(GlobalPara->FS3AndFS4_Click>=FS_MAX_FUN)
		GlobalPara->FS3AndFS4_Click= FS_None;

	if(GlobalPara->Reserve[GLOBAL_LOOPERFS1_FUNC] > LOOPER_FS_MAX_FUN)
		GlobalPara->Reserve[GLOBAL_LOOPERFS1_FUNC] = LOOPER_FS_RECPLAY;
	if(GlobalPara->Reserve[GLOBAL_LOOPERFS2_FUNC] > LOOPER_FS_MAX_FUN)
		GlobalPara->Reserve[GLOBAL_LOOPERFS2_FUNC] = LOOPER_FS_STOPCLEAR;
	if(GlobalPara->Reserve[GLOBAL_LOOPERFS3_FUNC] > LOOPER_FS_MAX_FUN)
		GlobalPara->Reserve[GLOBAL_LOOPERFS3_FUNC] = FS_None;	
	if(GlobalPara->Reserve[GLOBAL_LOOPERFS4_FUNC] > LOOPER_FS_MAX_FUN)
		GlobalPara->Reserve[GLOBAL_LOOPERFS4_FUNC] = FS_None;	
	if(GlobalPara->Reserve[DISPLAY_SLEEP_TIME] > 8)
		GlobalPara->Reserve[DISPLAY_SLEEP_TIME] = 5;
	if(GlobalPara->Reserve[EQ_ONOFF] > 1)
		GlobalPara->Reserve[EQ_ONOFF] = 0;	

	for(uint8_t i=0;i<EQ_PARA_SIZE;i++)
	{
		if(GlobalPara->Reserve[EQ_PARA+i] > GetParaMaxValGlobalEQ(i)||\
			GlobalPara->Reserve[EQ_PARA+i] < GetParaMinValGlobalEQ(i))
		{
			GlobalPara->Reserve[EQ_PARA+i] = GetParaDefaultValGlobalEQ(i);
		}
	}

	if((GlobalPara->NoCAB_Isolate&0x00ff)>1)
		GlobalPara->NoCAB_Isolate &= 0xff00;
	if(((GlobalPara->NoCAB_Isolate>>8)&0x00ff)>1)
		GlobalPara->NoCAB_Isolate &= 0x00ff;

	if(GlobalPara->BankPreSeleFlag>1)
		GlobalPara->BankPreSeleFlag = 0;

	if(GlobalPara->EXP2ConnectType>2)
		GlobalPara->EXP2ConnectType = 0;

	if(GlobalPara->ExternalFS_L_Click>FS_MAX_FUN)
		GlobalPara->ExternalFS_L_Click = FS_L_R_CTRL1;
	if(GlobalPara->ExternalFS_L_Hold>FS_MAX_FUN)
		GlobalPara->ExternalFS_L_Hold = FS_None;
	if(GlobalPara->ExternalFS_R_Click>FS_MAX_FUN)
		GlobalPara->ExternalFS_R_Click = FS_L_R_TAP_TEMPO;
	if(GlobalPara->ExternalFS_R_Hold > FS_MAX_FUN)
		GlobalPara->ExternalFS_R_Hold = FS_None;
	if(GlobalPara->ExternalFS_L_AndFS_R_Click>FS_MAX_FUN)
		GlobalPara->ExternalFS_L_AndFS_R_Click = FS_None;

	if(GlobalPara->USB_IN_Gain > 40)
		GlobalPara->USB_IN_Gain = 20;

	if(GlobalPara->USB_OUT_Gain > 26)
		GlobalPara->USB_OUT_Gain = 20;

	if(GlobalPara->NameNumSel > 1)
		GlobalPara->NameNumSel = 0;

	if(GlobalPara->DreamLoopSync > 1)
		GlobalPara->DreamLoopSync = 1;
	if(GlobalPara->Reserve[GLOBAL_SKINTYPE] >= SKINCOLOR_NUM)
	{
		GlobalPara->Reserve[GLOBAL_SKINTYPE] = 0;
	}
	if(GlobalPara->Reserve[GLOBAL_LANGUAGETYPE] > 8)
	{
		GlobalPara->Reserve[GLOBAL_LANGUAGETYPE] = 0;
	}
	if(GlobalPara->Reserve[GLOBAL_BPM_SYNC] > 1)
	{
		GlobalPara->Reserve[GLOBAL_BPM_SYNC] = 0;
	}
	for(int i=GLOBAL_MAX;i<(sizeof(GlobalPara->Reserve)/sizeof(GlobalPara->Reserve[0]));i++)
		GlobalPara->Reserve[i] = 0;

	if(GlobalPara->gamedata.curLevel > 9)
		GlobalPara->gamedata.curLevel = 1;
	if(GlobalPara->gamedata.curScore > 1073741824)
		GlobalPara->gamedata.curScore = 0;
	if(GlobalPara->gamedata.curBgmVol > 9)
		 GlobalPara->gamedata.curBgmVol = 6;
	if(GlobalPara->gamedata.curKeySoundVol > 9)
		GlobalPara->gamedata.curKeySoundVol = 8;
}

static void EXPCalibrationDataCheck(EXPCalibration_t * EXPCalibration)
{
	if(EXPCalibration->EXPCalibrationMin[0]<70)
		 EXPCalibration->EXPCalibrationMin[0]= 70;
	if(EXPCalibration->EXPCalibrationMax[0]<150)
		EXPCalibration->EXPCalibrationMax[0]= 700;
	if(EXPCalibration->EXPTrigger[0]<200)
		 EXPCalibration->EXPTrigger[0]= 750;

	if(EXPCalibration->EXPCalibrationMin[1] > 50)
		 EXPCalibration->EXPCalibrationMin[1]= 10;
	if(EXPCalibration->EXPCalibrationMax[1] < 100)
		EXPCalibration->EXPCalibrationMax[1] = 150;
	if(EXPCalibration->EXPTrigger[1] > 255)
		 EXPCalibration->EXPTrigger[1]= 255;
}

uint32_t timeout;
int boot_i;
int boot_flag;

/* With no splash, the DSP boot stub may not yet accept the first select.
   Check for a running application before ever retrying the boot command. */
static int wait_for_boot_dsp(Fun_t service)
{
    enum { boot_timeout_ms = 5000, retry_ms = 100, settle_ms = 40 };
    const uint32_t start = GetSysTime();
    uint32_t sent_at = start;
    int selected = ADSP_BootSelect(1);
    do {
        if (GetSysTime() - sent_at >= settle_ms) {
            ++boot_i;
            if (ADSP_CheckRun()) return 1;
            if (!selected && GetSysTime() - sent_at >= retry_ms) {
                selected = ADSP_BootSelect(1);
                sent_at = GetSysTime();
            }
        }
        if (service) service();
        NOP();
    } while (GetSysTime() - start < boot_timeout_ms);
    return 0;
}

void AudioInit(HardwareParamter_t *HardwareParamter, Fun_t Fun)
{
    ControlSPI_Init(TRANSFER_BAUDRATE);
    if (Fun) Fun();
    boot_flag = wait_for_boot_dsp(Fun);
    if (!boot_flag) {
#line 866
        _assert_(0);
#line 684
    }

	SetSendToPC();
	if(ReadGlobalData(&HardwareParamter->GlobalPara) == 1)
	{
		DefaultGlobalPara(&HardwareParamter->GlobalPara);
	}
	if (Fun)
		Fun();

	GlobalParaCheck(&HardwareParamter->GlobalPara);
	if (Fun)
		Fun();

	EXPCalibration_t EXPCalibration;
	if(ReadEXPCalibrationData(&EXPCalibration) == 1)
		DefaultEXPCalibrationData(&EXPCalibration);
	else
		EXPCalibrationDataCheck(&EXPCalibration);

	HardwareParamter->EXPCalibration = EXPCalibration;
	SetPDLADThreshold(EXPCalibration.EXPCalibrationMin[0], EXPCalibration.EXPCalibrationMax[0], EXPCalibration.EXPTrigger[0]);
	if (Fun)
		Fun();

	SetUnbalOutputGain(HardwareParamter->GlobalPara.UnbalOutputGain);
	SetBalOutputGain(HardwareParamter->GlobalPara.BalOutputGain);
	if (Fun)
		Fun();

	drum_init();

	if (Fun)
		Fun();

	SetTouchUnLock();
	if (Fun)
		Fun();

	StructAudio.GlobalSavetime = 0;
	if (Fun)
		Fun();

	WorkState(0);
	if (Fun)
		Fun();

    SetDrumBpmVal(HardwareParamter->GlobalPara.DrumBpm);

	SetUSBAudioRecSelect(0, (HardwareParamter->GlobalPara.USBAudioRec&0x00ff));
	SetUSBAudioRecSelect(1, ((HardwareParamter->GlobalPara.USBAudioRec>>8)&0x00ff));

	SetUnbalOutputCABState(HardwareParamter->GlobalPara.UnbalOutputCABState);
	if (Fun)
		Fun();

	SetInputGain(HardwareParamter->GlobalPara.InputGain);
	if (Fun)
		Fun();

	uint16_t LoopState;
	GetLoopState(&LoopState, 1);
	SetDreamLoopSync(HardwareParamter->GlobalPara.DreamLoopSync);
	DrumONOFF(HardwareParamter->DrumState);
	SetDrumType(HardwareParamter->GlobalPara.DrumStyle);
	if(HardwareParamter->GlobalPara.DrumBpm>250)
		HardwareParamter->GlobalPara.DrumBpm=250;

	SetDrumVol(HardwareParamter->GlobalPara.DrumVol);
	SetLoopPlayVol(HardwareParamter->GlobalPara.LoopLevel);
	SetLoopRecVol(HardwareParamter->GlobalPara.LoopRecLevel);
	SetLoopPRE_POST(HardwareParamter->GlobalPara.LoopPRE_POST);
	SetLoopPlaySpeed(HardwareParamter->GlobalPara.LoopSpeed);
	SetLoopPlayOrder(HardwareParamter->GlobalPara.LoopRev);
	SetBpmSync(HardwareParamter->GlobalPara.Reserve[GLOBAL_BPM_SYNC]);
	if (Fun)
		Fun();

	SetGlobalVol(0);
	if (Fun)
		Fun();

	ReadParaSet(HardwareParamter->GlobalPara.BankNum, 1, &HardwareParamter->PresetPara);
	if (Fun)
		Fun();

	SetGlobalEQPara(0,HardwareParamter->GlobalPara.Reserve[EQ_PARA]);
	if (Fun)
		Fun();

	SetPatchVol(HardwareParamter->PresetPara.PatchVol);
	if (Fun)
		Fun();

	SetNoCAB_Isolate(HardwareParamter->GlobalPara.NoCAB_Isolate);

	WorkState(1);
	if (Fun)
		Fun();

	ClearSendToPC();
	if (Fun)
		Fun();
}

void Reset_ADSP(HardwareParamter_t *HardwareParamter, Fun_t Fun)
{
	hintProcess(NULL);

	uint32_t timeout;

	ControlSPI_Init(TRANSFER_BAUDRATE);
	Fun();

    SPI_FlagPinInit();    
	Fun();

    ADSP_RstPinInit(); 
    ADSP_Disable();
	Fun();

	Fun();Fun();Fun();Fun();Fun();Fun();
    ADSP_Enable();
    H_Delay(10);

	timeout=GetSysTime();
    while(!ADSP_BootSelect(1))
    {
		Fun();
		if((GetSysTime() - timeout)>8000)
#line 1080
			_assert_(0);
#line 817
    }

	timeout = GetSysTime();
    while(!ADSP_CheckRun())
    {
		Fun();
		if((GetSysTime() - timeout)>16000)
#line 1091
			_assert_(0);
#line 827
    }
	SetSendToPC();
	WorkState(0);
	Fun();

	SetUSBAudioRecSelect(0, (HardwareParamter->GlobalPara.USBAudioRec&0x00ff));
	SetUSBAudioRecSelect(1, ((HardwareParamter->GlobalPara.USBAudioRec>>8)&0x00ff));

	SetUnbalOutputCABState(HardwareParamter->GlobalPara.UnbalOutputCABState);
	Fun();

	SetInputGain(HardwareParamter->GlobalPara.InputGain);
	Fun();

	uint16_t LoopState;
	GetLoopState(&LoopState, 1);
	SetDreamLoopSync(HardwareParamter->GlobalPara.DreamLoopSync);
	SetLoopPlayVol(HardwareParamter->GlobalPara.LoopLevel);
	SetLoopRecVol(HardwareParamter->GlobalPara.LoopRecLevel);
	SetLoopPRE_POST(HardwareParamter->GlobalPara.LoopPRE_POST);
	SetLoopPlaySpeed(HardwareParamter->GlobalPara.LoopSpeed);
	SetLoopPlayOrder(HardwareParamter->GlobalPara.LoopRev);
	SetBpmSync(HardwareParamter->GlobalPara.Reserve[GLOBAL_BPM_SYNC]);
	Fun();

	SetGlobalVol(GetADVal(ADC0_3));
	Fun();

	ReadParaSet(HardwareParamter->GlobalPara.BankNum, 1, &HardwareParamter->PresetPara);
	Fun();

	SetPatchVol(HardwareParamter->PresetPara.PatchVol);
	Fun();

	SetTapTemmpoVal(HardwareParamter->PresetPara.TepTempoTime);
	Fun();

	SetNoCAB_Isolate(HardwareParamter->GlobalPara.NoCAB_Isolate);

	WorkState(1);
	Fun();

	ClearSendToPC();
	Fun();
}

static const uint32_t FS_LED_FunOFF[FS_NUM]={
	FS1_OFF,
	FS2_OFF,
};
static const uint32_t FS_LED_Blue[FS_NUM]={
	FS1_BLUE,
	FS2_BLUE,
};
static const uint32_t FS_LED_Cyan[FS_NUM]={
	FS1_CYAN,
	FS2_CYAN,
};
static const uint32_t FS_LED_Green[FS_NUM]={
	FS1_GREEN,
	FS2_GREEN,
};
static const uint32_t FS_LED_Red[FS_NUM]={
	FS1_RED,
	FS2_RED,
};
static const uint32_t LOOPER_FS_LED_RED[FS_NUM]={
	FS1_RED,
	FS2_RED,
};
static const uint32_t LOOPER_FS_LED_GREEN[FS_NUM]={
	FS1_GREEN,
	FS2_GREEN,
};
static const uint32_t LOOPER_FS_LED_BLUE[FS_NUM]={
	FS1_BLUE,
	FS2_BLUE,
};
static const uint32_t LOOPER_FS_LED_WHITE[FS_NUM]={
	FS1_WHITE,
	FS2_WHITE,
};
static const uint32_t LOOPER_FS_LED_YELLOW[FS_NUM]={
	FS1_YELLOW,
	FS2_YELLOW,
};
static const uint32_t LOOPER_FS_LED_PURPLE[FS_NUM]={
	FS1_PURPLE,
	FS2_PURPLE,
};
static const uint32_t LOOPER_FS_LED_Cyan[FS_NUM]={
	FS1_CYAN,
	FS2_CYAN,
};

uint32_t testtime;

static void LEDProc(void)
{
	static uint32_t TepTempoTimeOld[FS_NUM] = { 0,0,};;
	static uint16_t CTRL_ModeLEDOld[FS_NUM] = { 0xffff,0xffff,};
    static uint16_t OldFsMODE[FS_NUM] = { 0xff,0xff,};
	uint16_t State;
	static uint16_t StateOld=0xffff;

	if (GetState() == MP100_TEST_STATE)
	{
		if (HardwareParamter.PageUpFunState == EXP_CALIBRATION_STATE)
		{
			for (int i=0; i<FS_NUM; i++)
			{
				OldFsMODE[i] = 0xff;
			}			
		}
	}
	else if(GetState() != LOOP_WORK_STATE)
	{
		State = 1;
		if(State != StateOld)
		{
			for(int i=0;i<FS_NUM;i++)
			{
				OldFsMODE[i] = 0xff;
				CTRL_ModeLEDOld[i] = 0xffff;
			}

			StateOld = State;
		}
        if(OldFsMODE[0]!=HardwareParamter.FsMode[0])
        {
            if(HardwareParamter.FsMode[0] == 0)
            {
                SetLEDState(FS_LED_FunOFF[0], LED_STATE_OFF, 0);
                SetLEDState(FS_LED_Cyan[0], LED_STATE_ON, 0);
            }
            OldFsMODE[0]=HardwareParamter.FsMode[0];
            CTRL_ModeLEDOld[0] = 0XFF;
        } 
        else
        {
            if(HardwareParamter.FsMode[0] == 1)
            {
                uint16_t CTRL_ModeLED;
                GetCTRL_ModeLED(&CTRL_ModeLED);
                if(CTRL_ModeLEDOld[0] != CTRL_ModeLED)
                {
                    if(CTRL_ModeLED == 0)
                    {
                        SetLEDState(FS_LED_FunOFF[0], LED_STATE_OFF, 0);
                        SetLEDState(FS_LED_Green[0], LED_STATE_ON, 0);
                    }
                    else
                    {
                        SetLEDState(FS_LED_FunOFF[0], LED_STATE_OFF, 0);
                        SetLEDState(FS_LED_Red[0], LED_STATE_ON, 0);
                    }
                    CTRL_ModeLEDOld[0] = CTRL_ModeLED;
                }  
            }
        }
        if(OldFsMODE[1]!=HardwareParamter.FsMode[1])
        {
            if(HardwareParamter.FsMode[1] == 0)
            {
                SetLEDState(FS_LED_FunOFF[1], LED_STATE_OFF, 0);
                SetLEDState(FS_LED_Cyan[1], LED_STATE_ON, 0);
            }
            OldFsMODE[1]=HardwareParamter.FsMode[1];
            TepTempoTimeOld[1] = 0xff;
        } 
        else
        {
            if(HardwareParamter.FsMode[1] == 1)
            {
                uint16_t TepTempoTime;
                GetTapTemmpoVal(&TepTempoTime);

                if(TepTempoTimeOld[1] != TepTempoTime)
                {
                    SetLEDState(FS_LED_FunOFF[1], LED_STATE_OFF, 0);

                    SetLEDState(FS_LED_Blue[1], 
                                LED_STATE_FLASH, 
                                TepTempoTime/2);

                    TepTempoTimeOld[1] = TepTempoTime;
                }
            }
        }
	}
	else
	{
		static uint16_t SpeedOld=0xff;
		static uint8_t DrumonoffOld=0xff;
		static uint16_t OrderOld=0xff;
		static uint16_t LoopStateOld=0xff;
		static uint16_t FS_FUN_PRE[FS_NUM] = {0xff,0xff,};
		uint16_t FS_FUN;
		uint16_t LoopState;
		uint16_t Speed;
		uint16_t Progress;
		uint16_t Time;
		uint16_t Order;
		uint8_t Drumonoff;
		static uint8_t redraw_flag = 0;
		State = 0;

		if(State != StateOld)
		{
			for(int i=0;i<FS_NUM;i++)
				SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);

			LoopStateOld=0xff;
			OrderOld=0xff;
			SpeedOld=0xff;
			DrumonoffOld =0xff;
			FS_FUN_PRE[0] = 0xff;
			FS_FUN_PRE[1] = 0xff;
			StateOld = State;
			redraw_flag = 1;
		}

		GetLoopState(&LoopState, 0);
		GetLoopPlayProgress(&Progress, 0);
		if(LoopState == LOOPSTATE_PLAY)
		{
			GetLoopRecTime(&Time);
			if(Progress >= Time)
			{
				LoopStateOld =0xff;
			}
		}

		for(int i=0;i<FS_NUM;i++)
		{
			GetLooperFS_Fun(i,&FS_FUN);
			if(FS_FUN_PRE[i] != FS_FUN)
			{
				FS_FUN_PRE[i] = FS_FUN;
				SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
				redraw_flag = 1;
			}
		}

		for(int i=0;i<FS_NUM;i++)
		{			
			switch(FS_FUN_PRE[i])
			{
				case LOOPER_FS_RECPLAY:
				case LOOPER_FS_DRUMLOOPER_PLAY:	

					if(LoopStateOld != LoopState || LoopState == 0||(redraw_flag == 1))
					{
						switch(LoopState)
						{
							case 1:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_RED[i], LED_STATE_ON, 0);
								break;
							case 2:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_ON, 0);
								break;
							case 3:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_BLUE[i], LED_STATE_ON, 0);
								break;
							case 4:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_FLASH, 200);
								break;
							default:
								if(LoopClearFlag == 1)
								{
									SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
									SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_FLASH, 50);
								}
								else
								{
									SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								}
								break;
						}
						if(LoopStateOld == 0xff)
						{
							SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
						}
					}
					break;
				case LOOPER_FS_STOPCLEAR:	
				case LOOPER_FS_DRUMLOOPER_STOP:						
					if(LoopStateOld != LoopState || LoopState == 0||(redraw_flag == 1))
					{						
						switch(LoopState)
						{
							case 1:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								break;
							case 2:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_ON, 0);
								break;
							case 3:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_ON, 0);
								break;
							case 4:
								SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_FLASH, 200);
								break;					
							default:
								if(LoopClearFlag == 1)
								{
									SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
									SetLEDState(LOOPER_FS_LED_GREEN[i], LED_STATE_FLASH, 50);
								}
								else
								{
									SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
								}
								break;
						}
						if(LoopStateOld == 0xff)
						{
							SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
						}
					}

					break;
				case LOOPER_FS_12SPD:
					GetLoopPlaySpeed(&Speed);
					if(SpeedOld != Speed||(redraw_flag == 1))
					{
						if(Speed == 0)
						{
							SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
						}	
						else if(Speed == 1)
						{
							SetLEDState(LOOPER_FS_LED_YELLOW[i], LED_STATE_ON, 0);
						}
					}
					break;
				case LOOPER_FS_REV:
					GetLoopPlayOrder(&Order);
					if(OrderOld != Order||(redraw_flag == 1))
					{
						if(Order == 0)
						{
							SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
						}	
						else if(Order == 1)
						{
							SetLEDState(LOOPER_FS_LED_WHITE[i], LED_STATE_ON, 0);
						}
					}
				break;
				case LOOPER_FS_FX:	
					if(redraw_flag == 1)
					{
						SetLEDState(LOOPER_FS_LED_PURPLE[i], LED_STATE_ON, 0);	
					}
				break;
				case LOOPER_FS_DURM_ONOFF:
					GetDrumONOFF(&Drumonoff);
					if(DrumonoffOld != Drumonoff||(redraw_flag == 1))
					{
						if(Drumonoff == 0)
						{
							SetLEDState(FS_LED_FunOFF[i], LED_STATE_OFF, 0);
						}	
						else if(Drumonoff == 1)
						{
							SetLEDState(LOOPER_FS_LED_Cyan[i], LED_STATE_ON, 0);
						}
					}
				break;			
			}
		}	
		redraw_flag = 0;
		if((LoopStateOld != 0xf)&&(LoopStateOld != LoopState))
		{
			if(LoopStateOld == 0xff)
			{
				H_Delay(10);
			}
			LoopStateOld = 0xf;
		}
		else
		{
			LoopStateOld = LoopState;
		}
		SpeedOld = Speed;
		OrderOld = Order;
		DrumonoffOld = Drumonoff;
	}
}

void AlogParaPro_1ms(void)
{
	if(StructAudio.GlobalSavetime != 0)
	{
		StructAudio.GlobalSavetime--;
		if(StructAudio.GlobalSavetime == 0)
		{
			WriteGlobalData((GlobalPara_t *)(&HardwareParamter.GlobalPara));
		}
	}

	LEDProc();
}

uint8_t GetWorkState(void)
{	
	return (uint8_t)HardwareParamter.WorkState;
}

void WorkState(uint8_t State)
{
#line 1706
	_assert_(State<=5);
#line 1250

	if(ADSP_SetWorkState(State)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetWorkState(State)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
	if(State == 0)
	{
		__NOP();
	}
	else if(State == 1)
	{
		__NOP();
	}
	else if(State == 2)
	{
		__NOP();
	}
	HardwareParamter.WorkState = State;
}

void SetAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)AlgorType;(void)Algor;(void)OFFON;
    return;
#endif
#line 1752
	_assert_(AlgorType < MAX_ALGOR_NUM);
	_assert_(Algor < AudioAlgorCun[AlgorType]);
	_assert_(OFFON <= 1);
#line 1285
	uint16_t OldLoadAlgor = HardwareParamter.PresetPara.LoadAlgorNum[AlgorType];
	if(OldLoadAlgor != Algor)
	{
		for(int j=0;j<GetPareNum(AlgorType, Algor);j++)
		{
			HardwareParamter.PresetPara.AlgorPresetPara[AlgorType][j] = \
				GetParaDefaultValue(AlgorType, Algor, j);
		}
	}
	else if((AlgorType != IR_CAB_ALGOR_NUM))
	{
		if(!((AlgorType == FX1_ALGOR_NUM || AlgorType == FX2_DRV_ALGOR_NUM || AlgorType == AMP_ALGOR_NUM) && OldLoadAlgor >= 55))
		{
			if(HardwareParamter.PresetPara.AlgorOFFON[AlgorType] == OFFON)
			{
				return;
			}
		}
	}

	HardwareParamter.PresetPara.LoadAlgorNum[AlgorType] = Algor;
	HardwareParamter.PresetPara.AlgorOFFON[AlgorType] = OFFON;
	if(OFFON == 1)
	{
		if((AlgorType == IR_CAB_ALGOR_NUM) )
		{
			SetIRWavNum(Algor,OFFON);
		}
	}
	if(((AlgorType == FX1_ALGOR_NUM) || ((AlgorType == FX2_DRV_ALGOR_NUM)) || (AlgorType == AMP_ALGOR_NUM)) )
	{
		if(Algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
		{
			SetCloneNamNum(AlgorType,Algor,OFFON);
		}
	}
	uint16_t AlgorPresetPara_Temp[ALGOR_PARA_NUM];
	for(int i=0;i<(GetPareNum(AlgorType, Algor));i++)
	{
		AlgorPresetPara_Temp[i] = \
		MCUParaValToADSPParaVal(AlgorType, Algor,  i, \
		HardwareParamter.PresetPara.AlgorPresetPara[AlgorType][i]);
	}

	if(ADSP_SetAlgorParam(AlgorType, Algor, OFFON, AlgorPresetPara_Temp)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetAlgorParam(AlgorType, Algor, OFFON, AlgorPresetPara_Temp)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
	SetWarningFlag();

	if(!GetSendToPC())
	{
		ReturnAlgor( AlgorType,  Algor,  OFFON);

		uint16_t i,temp,paraVaule[1];
		temp = GetPareNum( AlgorType, Algor);
		for(i = 0;i < temp;i++)
		{
			GetPara( AlgorType,  Algor, i, paraVaule);
			ReturnPara( AlgorType,  Algor,  i,  paraVaule[0]);
		}
	}

	uint16_t Paratype;
	uint16_t Effect;
	uint16_t ParaNum;
	for(int i=0; i<(QAKnob_NUM);i++)
	{
		GetKnobControl(i, &Paratype, &Effect, &ParaNum);
		if(Paratype < 9)
		{
			if(Paratype == AlgorType)
			{
				if(Algor != Effect)
				{
					SetKnobControl(i, Paratype, Algor, 0);
				}
			}
		}
	}
	static uint16_t EXP_Paratype1[4] = { 0xff,0xff,0xff,0xff };
	static uint16_t EXP_Effect1[4] = { 0,0,0,0 };
	static uint16_t EXP_ParaNum1[4] = { 0,0,0,0 };
	for(int i=0; i<(EXP_NUM);i++)
	{
		for(int j=0; j<(4);j++)
		{
			GetEXPControlAlgorTarget(i, EXP_Paratype1, EXP_Effect1, EXP_ParaNum1);
			if(EXP_Paratype1[j] < 9)
			{
				if((EXP_Paratype1[j] == AlgorType))
				{
					if((Algor != EXP_Effect1[j]))
					{
						EXP_Effect1[j] = Algor;
						EXP_ParaNum1[j] = 0;
						set_pedal_algo_target(i, j, EXP_Paratype1[j], EXP_Effect1[j], EXP_ParaNum1[j]);
					}
				}
			}
		}
	}
}

void GetAlgor(uint16_t AlgorType, uint16_t *algor, uint16_t *OFFON)
{
#line 1933
	_assert_(AlgorType < MAX_ALGOR_NUM);
#line 1402

	*algor = HardwareParamter.PresetPara.LoadAlgorNum[AlgorType];
	*OFFON = HardwareParamter.PresetPara.AlgorOFFON[AlgorType];
}

void GetIRWavNum(uint16_t *IRWavNum)
{
	*IRWavNum = HardwareParamter.GlobalPara.IRWavNum;
}

void SetIRWavNum(uint16_t IRWavNum, uint16_t OFFON)
{
#line 1966
	_assert_(IRWavNum < IR_WAV_MAX_NUM);
#line 1417

	if(IRWavNum >= IR_WAV_MAX_NUM)
		IRWavNum = (IR_WAV_MAX_NUM - 1);

	ReadFlashIRData(IRWavNum, &IRWav);

	if(OFFON)
	{
		if(ADSP_LoadIRData((uint8_t *)IRWav.IR_WavData, sizeof(IRWav.IR_WavData))==0)
		{
			int i;
			for(i=0;i<10;i++)
			{
				H_Delay(5);
				if(ADSP_LoadIRData((uint8_t *)IRWav.IR_WavData, sizeof(IRWav.IR_WavData))==1)
					break;
			}
			if(i>=10)
				Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
		}
	}
	HardwareParamter.GlobalPara.IRWavNum = IRWavNum;
	GlobalSave();
}

void SetCloneNamNum(uint16_t AlgorType,uint16_t CloneNamNum, uint16_t OFFON)
{
	uint32_t cloneAlgoIdx;
	uint32_t DataFlag = 0;

	switch (AlgorType)
	{
	case FX1_ALGOR_NUM:
		cloneAlgoIdx = CloneNamNum - (FX1_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN);
		break;
	case FX2_DRV_ALGOR_NUM:
		cloneAlgoIdx = CloneNamNum - (FX2_DRV_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN);
		break;
	case AMP_ALGOR_NUM:
		cloneAlgoIdx = (CloneNamNum + AMP_CLONE_NUM_MIN) - (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN);
		break;	
	default:
		break;
	} 

	if(!CheckUserCloneNam(cloneAlgoIdx))
	{
		ReadFlashCloneData(cloneAlgoIdx, &CloneNam);
	}
	else
	{
		memset(CloneNam.Clone_NamData, 0, sizeof(CloneNam.Clone_NamData));
	}

	if(OFFON)
	{
		for(int i = 0; i < 2048; i++) 
		{
			if(CloneNam.Clone_NamData[i] != 0x00000000 && CloneNam.Clone_NamData[i] != 0xFFFFFFFF) 
			{
				DataFlag = 1;
				break;
			}
		}

		if(DataFlag == 0) 
		{
			memset(CloneNam.Clone_NamData, 0, sizeof(CloneNam.Clone_NamData));
		}

		if(ADSP_LoadCloneData((uint8_t *)CloneNam.Clone_NamData, sizeof(CloneNam.Clone_NamData))==0)
		{
			int i;
			for(i=0;i<10;i++)
			{
				H_Delay(5);
				if(ADSP_LoadCloneData((uint8_t *)CloneNam.Clone_NamData, sizeof(CloneNam.Clone_NamData))==1)
					break;
			}
			if(i>=10)
			{
				Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
			}
		}
	}

	GlobalSave();
}

void AlgorOFFON(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)AlgorType;(void)Algor;(void)OFFON;
    return;
#endif
#line 2099
	_assert_(AlgorType < MAX_ALGOR_NUM);
	_assert_(Algor < AudioAlgorCun[AlgorType]);
	_assert_(OFFON <= 1);
#line 1513
	uint16_t OldLoadAlgor = HardwareParamter.PresetPara.LoadAlgorNum[AlgorType];

	if(OldLoadAlgor != Algor)
	{
		for(int j=0;j<GetPareNum(AlgorType, Algor);j++)
		{
			HardwareParamter.PresetPara.AlgorPresetPara[AlgorType][j] = \
				GetParaDefaultValue(AlgorType, Algor, j);
		}
	}

	HardwareParamter.PresetPara.LoadAlgorNum[AlgorType] = Algor;
	HardwareParamter.PresetPara.AlgorOFFON[AlgorType] = OFFON;
	if(OFFON == 1)
	{
		if((AlgorType == IR_CAB_ALGOR_NUM) )
		{
			SetIRWavNum(Algor,OFFON);
		}
	}
	if(((AlgorType == FX1_ALGOR_NUM) || ((AlgorType == FX2_DRV_ALGOR_NUM)) || (AlgorType == AMP_ALGOR_NUM)) )
	{
		if(Algor >= (AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
		{
			SetCloneNamNum(AlgorType,Algor,OFFON);
		}
	}

	uint16_t AlgorPresetPara_Temp[ALGOR_PARA_NUM];
	for(int i=0;i<(GetPareNum(AlgorType, Algor));i++)
	{
		AlgorPresetPara_Temp[i] = \
			MCUParaValToADSPParaVal(AlgorType, Algor,  i, \
				HardwareParamter.PresetPara.AlgorPresetPara[AlgorType][i]);
	}

	if(ADSP_SetAlgorParam(AlgorType, Algor, OFFON, AlgorPresetPara_Temp)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetAlgorParam(AlgorType, Algor, OFFON, AlgorPresetPara_Temp)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
	SetWarningFlag();

	if(!GetSendToPC())
	{
		 ReturnAlgorOFFON( AlgorType,  Algor,  OFFON);
	}
}

void GetAlgorOFFON(uint16_t *ModelOFFON)
{
	for(int i=FX1_ALGOR_NUM;i <= (REVB_ALGOR_NUM);i++)
	{
		ModelOFFON[i] = HardwareParamter.PresetPara.AlgorOFFON[i];
	}
}

void SetPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t para)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)Paratype;(void)Effect;(void)ParaNum;(void)para;
    return;
#endif
	uint16_t SyncFlag[6];
#line 2266
	_assert_(Paratype < MAX_ALGOR_NUM);
	_assert_(Effect < AudioAlgorCun[Paratype]);
	_assert_(ParaNum <= GetPareNum(Paratype, Effect));
#line 1585

#line 2270
	_assert_(para <= GetParaMaxVal(Paratype, Effect, ParaNum));
#line 1589

	if(HardwareParamter.PresetPara.LoadAlgorNum[Paratype] == Effect)
	{
		do {
			uint16_t para_pre;
			GetPara(Paratype, Effect, ParaNum, &para_pre);
			if (para_pre == para)
			{
				break;
			}

			if (!GetSendToPC())
			{
				ReturnPara(Paratype, Effect, ParaNum, para);
			}

			HardwareParamter.PresetPara.AlgorPresetPara[Paratype][ParaNum] = para;

			para = MCUParaValToADSPParaVal(Paratype, Effect, ParaNum, para);

			if (ADSP_SetPara(Paratype, Effect, ParaNum, para) == 0)
			{
				int i;
				for (i = 0; i < 5; i++)
				{
					H_Delay(5);
					if (ADSP_SetPara(Paratype, Effect, ParaNum, para) == 1)
						break;
				}
				if (i >= 5)
					Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
			}

			uint8_t ReturnVal = JudgeSyncProc(Paratype, Effect, SyncFlag);
			for (int i = 0; i < ReturnVal; i++)
			{
				if (ParaNum == SyncFlag[i * 3 + 0])
				{
					if (para == 0)
					{
						HardwareParamter.PresetPara.AlgorPresetPara[Paratype][SyncFlag[i * 3 + 1]] =
							GetParaDefaultValue(Paratype, Effect, SyncFlag[i * 3 + 1]);
					}
					else if (para == 1)
					{
						HardwareParamter.PresetPara.AlgorPresetPara[Paratype][SyncFlag[i * 3 + 1]] = 4;
					}

					if (!GetSendToPC())
					{
						ReturnPara(Paratype, Effect, SyncFlag[i * 3 + 1],
								   HardwareParamter.PresetPara.AlgorPresetPara[Paratype][SyncFlag[i * 3 + 1]]);
					}
				}
			}
			SetWarningFlag();

			uint16_t TepTempoTime;
			GetTapTemmpoVal(&TepTempoTime);
			SetTapTemmpoVal(TepTempoTime);
		} while (0);
	}
	else
	{
		__NOP();
	}	
}

void FillPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t para, uint16_t *ADSPSharePara)
{
	ADSPSharePara_t *ADSPPara = (ADSPSharePara_t *)ADSPSharePara;
#line 2357
	_assert_(Paratype < MAX_ALGOR_NUM);
	_assert_(Effect < AudioAlgorCun[Paratype]);
	_assert_(ParaNum <= GetPareNum(Paratype, Effect));
	_assert_(para <= GetParaMaxVal(Paratype, Effect, ParaNum));
#line 1666

	if(HardwareParamter.PresetPara.LoadAlgorNum[Paratype] == Effect)
	{
		if(!GetSendToPC())
		{
			 ReturnPara( Paratype,  Effect,  ParaNum,  para);
		}

		HardwareParamter.PresetPara.AlgorPresetPara[Paratype][ParaNum] = para;

		para = MCUParaValToADSPParaVal(Paratype, Effect, ParaNum, para);

		ADSPPara->AlgorPara[Paratype][ParaNum] = para;
	}
}

void GetPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t *para)
{
#ifdef AMPERO_FLEX_CHAIN
	if (FlexPresetQueryValue(Paratype, Effect, ParaNum, para)) return;
#endif
#line 2391
	_assert_(Paratype < MAX_ALGOR_NUM);
	_assert_(Effect < AudioAlgorCun[Paratype]);
	_assert_(ParaNum <= GetPareNum(Paratype, Effect));
#line 1689

	if(HardwareParamter.PresetPara.LoadAlgorNum[Paratype] == Effect)
	{
		*para = HardwareParamter.PresetPara.AlgorPresetPara[Paratype][ParaNum];
	}
	else
	{
		*para = 0;
	}
}

void GetPalVol(uint16_t *Vol)
{
	*Vol = HardwareParamter.PalVol;
}

void SetPalVol(uint16_t Vol)
{
	if (Vol > 255)
		Vol = 255;

	HardwareParamter.PalVol = Vol;

	if(ADSP_SetPalVol(Vol)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetPalVol(Vol)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetPatchVol(uint16_t *Vol)
{
	*Vol = HardwareParamter.PresetPara.PatchVol;
}

void SetPatchVol(uint16_t Vol)
{
#line 2487
	_assert_(Vol <= 255);
#line 1736

	HardwareParamter.PresetPara.PatchVol = Vol;

	GlobalSave();

	if(ADSP_SetPatchVol(Vol)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetPatchVol(Vol)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnPatchVol( Vol);
	}
}

void GetVolEXPPositon(uint16_t *palPosition)
{
	*palPosition = HardwareParamter.PresetPara.volPosition;
}

void SetVolEXPPositon(uint16_t palPosition)
{
	HardwareParamter.PresetPara.volPosition = palPosition;
	GlobalSave();

	if(ADSP_SetPalPosition(palPosition) == 0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetPalPosition(palPosition)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnVolEXPPositon(palPosition);
	}
}

void GetGlobalVol(uint16_t *Vol)
{
	*Vol = HardwareParamter.GlobalVol;
}

void SetGlobalVol(uint16_t Vol)
{
#line 2617
	_assert_(Vol <= 255);
#line 1799

	HardwareParamter.GlobalVol = Vol;

	if(ADSP_SetGlobalVol(Vol)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetGlobalVol(Vol)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetKnobControl(uint8_t Knob, 
					uint16_t *Paratype, 
					uint16_t *Effect, 
					uint16_t *ParaNum)
{
#line 2665
	_assert_(Knob <= 2);
#line 1824

	*Paratype = HardwareParamter.PresetPara.QuickAccessKnobTargetMode[Knob];
	*Effect = HardwareParamter.PresetPara.QuickAccessKnobTargetEffect[Knob];
	*ParaNum = HardwareParamter.PresetPara.QuickAccessKnobTargetAlgorParaNum[Knob];
}
void SetKnobControl(uint8_t Knob, 
					uint8_t Paratype, 
					uint16_t Effect, 
					uint16_t ParaNum)
{
#line 2696
	_assert_(Knob <= 2);
#line 1837
	if((Paratype>=0) && (Paratype <= 11))
	{
#line 2700
		_assert_(Effect < AudioAlgorCun[Paratype]);
		_assert_(ParaNum <= GetPareNum(Paratype, Effect));
#line 1843
	}
	else
	{
#line 2705
		_assert_(((Paratype == 12) || 
				  (Paratype == 13) || 
				  (Paratype == 0x00FF)));
#line 1851
	}

	HardwareParamter.PresetPara.QuickAccessKnobTargetMode[Knob] = Paratype;
	HardwareParamter.PresetPara.QuickAccessKnobTargetEffect[Knob] = Effect;
	HardwareParamter.PresetPara.QuickAccessKnobTargetAlgorParaNum[Knob] = ParaNum;

	if(!GetSendToPC())
	{
		ReturnKnobControl( Knob, 
							 Paratype, 
							 Effect, 
							 ParaNum);
	}
}

uint32_t GetBankNum(void)
{
	return HardwareParamter.GlobalPara.BankNum;
}

static void SetBankNum(uint32_t BankNum)
{
#line 2748
	_assert_(BankNum < TOTAL_BANK_NUM);
#line 1876

	HardwareParamter.GlobalPara.BankNum = BankNum;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnBankNum(BankNum);
	}
}

PresetPara_t PresetParaTemp;

uint8_t *GetBankName(uint32_t bankNum)
{
#line 2776
	_assert_(bankNum < TOTAL_BANK_NUM);
#line 1894

	if(bankNum == GetBankNum())
	{
		return (uint8_t *)&HardwareParamter.PresetPara.PresetName[0];
	}
	else
	{
		if(ReadFlashBankData(bankNum, &PresetParaTemp) == 1)
		{
			if(ReadFlashBankData(bankNum + SYS_BANK_NUM_MIN, &PresetParaTemp) == 1)
			{
				StrCopy((uint8_t *)PresetParaTemp.PresetName, 
					(uint8_t *)"DefaultPresetPara");
			}
		}

		return (uint8_t *)&PresetParaTemp.PresetName[0];
	}
}

void SetBankName(uint8_t *Name)
{
	uint32_t i = 0;

	while(Name[i])
	{
		HardwareParamter.PresetPara.PresetName[i] = Name[i];
		i++;
		if(i>=(NAME_SIZE-1))
			break;
	}
	HardwareParamter.PresetPara.PresetName[i] = Name[i];

	if(!GetSendToPC())
	{
		ReturnBankName(Name);
	}
}

ADSPSharePara_t ADSPSharePara;

uint8_t PresetParaChange(PresetPara_t *PresetData)
{
	uint16_t ParaNum;
	uint16_t algor;
	uint16_t para;
	uint16_t ModuleOffon;
	uint16_t ModuleAlgor;

	ADSPSharePara.ALgorVol = HardwareParamter.PresetPara.PatchVol;
	for(uint16_t j=0;j<(ALGOR_TYPE_NUM);j++)
	{
		ADSPSharePara.AlgorProcessSequence[j] = PresetData->AlgorProcessSequence[j];

		ADSPSharePara.AlgorFunction[j] = PresetData->LoadAlgorNum[j];
		ADSPSharePara.AlgorOFFON[j] = PresetData->AlgorOFFON[j];

		algor = PresetData->LoadAlgorNum[j];
		ParaNum = GetPareNum(j, algor);
		for(uint16_t i=0;i<(ParaNum);i++)
		{
			para = PresetData->AlgorPresetPara[j][i];
			para = MCUParaValToADSPParaVal(j, algor, i, para);
			ADSPSharePara.AlgorPara[j][i] = para;
		}
	}

	if (PresetData->FileNum != PresetData->LoadAlgorNum[IR_CAB_ALGOR_NUM])
	{
		PresetData->FileNum = PresetData->LoadAlgorNum[IR_CAB_ALGOR_NUM];
	}
	GetAlgor(IR_CAB_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
	SetIRWavNum(PresetData->FileNum,ModuleOffon);
	if(PresetData->LoadAlgorNum[FX1_ALGOR_NUM]>=(FX1_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
	{
		if (PresetData->FileNum != PresetData->LoadAlgorNum[FX1_ALGOR_NUM])
		{
			PresetData->FileNum = (PresetData->LoadAlgorNum[FX1_ALGOR_NUM]);
		}
		GetAlgor(FX1_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
		SetCloneNamNum(FX1_ALGOR_NUM,PresetData->FileNum,ModuleOffon);
	}
	if(PresetData->LoadAlgorNum[FX2_DRV_ALGOR_NUM]>=(FX2_DRV_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
	{
		if (PresetData->FileNum != PresetData->LoadAlgorNum[FX2_DRV_ALGOR_NUM])
		{
			PresetData->FileNum = PresetData->LoadAlgorNum[FX2_DRV_ALGOR_NUM];
		}
		GetAlgor(FX2_DRV_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
		SetCloneNamNum(FX2_DRV_ALGOR_NUM,PresetData->FileNum,ModuleOffon);
	}
	if(PresetData->LoadAlgorNum[AMP_ALGOR_NUM]>=(AMP_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN))
	{
		if (PresetData->FileNum != PresetData->LoadAlgorNum[AMP_ALGOR_NUM])
		{
			PresetData->FileNum = PresetData->LoadAlgorNum[AMP_ALGOR_NUM];
		}
		GetAlgor(AMP_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
		SetCloneNamNum(AMP_ALGOR_NUM,PresetData->FileNum,ModuleOffon);
	}

	if(ADSP_SetPresetPara(ADSPSharePara)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetPresetPara(ADSPSharePara)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnPresetParaChange(PresetData);
	}

	return 0;
}

uint8_t ReadParaSet(uint8_t PresetNum, 
					uint8_t flag, 
					PresetPara_t *PresetPara)
{
#line 3008
	_assert_(PresetNum < TOTAL_BANK_NUM);
	_assert_(flag <= 1);
#line 2024
	uint16_t algorNum;

	if(ReadFlashBankData(PresetNum, &PresetParaTemp) == 1)
	{
		if(PresetNum>=USER_BANK_NUM_MIN && PresetNum<=USER_BANK_NUM_MAX)
		{
			if(ReadFlashBankData(PresetNum + SYS_BANK_NUM_MIN, &PresetParaTemp) == 1)
			{
				DefaultPresetPara(&PresetParaTemp);
			}
		}
		else
		{
			DefaultPresetPara(&PresetParaTemp);
		}
	}

	for(int i=0;i<(MAX_ALGOR_NUM-3);i++)
	{
		while(AlgorEncodeToNumber(i, &algorNum, PresetParaTemp.LoadAlgorNum[i]) == 1)
		{
			PresetParaTemp.LoadAlgorNum[i]--;
		}
		PresetParaTemp.LoadAlgorNum[i] = algorNum;
	}
	PresetParaCheck(&PresetParaTemp);

	if(flag == 1)
	{
		if(PresetPara == (&HardwareParamter.PresetPara))
		{
#ifdef AMPERO_FLEX_PRIMARY
            FlexWireChain chain;
            uint16_t omissions=0;
            unsigned stored=FlexPrimaryRead(PresetNum,&chain);
            if(stored==FLEX_PRIMARY_STORAGE_ERROR) return primary_recall_failure();
            if(stored==FLEX_PRIMARY_ABSENT &&
               FlexPresetImportLegacy(&PresetParaTemp,&chain,&omissions)!=FLEX_WIRE_OK) return primary_recall_failure();
            uint8_t rc=FlexPresetApply(&chain);
            if(stored==FLEX_PRIMARY_ABSENT && rc==FLEX_WIRE_UNSUPPORTED) {
                /* A missing user IR must not prevent recall of the rest. */
                for(unsigned i=0;i<FLEX_WIRE_SLOTS;i++) {
                    FlexWireSlot *slot=&chain.slots[i];
                    if(slot->category==IR_CAB_ALGOR_NUM && slot->on &&
                       slot->model>=USER_IR_NUM_MIN) {
                        slot->on=0;
                        omissions|=1u<<IR_CAB_ALGOR_NUM;
                    }
                }
                if(omissions&(1u<<IR_CAB_ALGOR_NUM)) rc=FlexPresetApply(&chain);
            }
            if(rc!=FLEX_WIRE_OK) return primary_recall_failure();
            primary_recall_failed=0;
            primary_omitted=omissions;
#elif defined(AMPERO_FLEX_CHAIN)
            if (FlexPresetExit() != FLEX_WIRE_OK) return 1;
#endif
			for(int i=0;i<(sizeof(PresetPara_t));i++)
				((uint8_t *)(&HardwareParamter.PresetPara))[i] = ((uint8_t *)(&PresetParaTemp))[i];

			SetTapTemmpoVal(HardwareParamter.PresetPara.TepTempoTime);

			SetVolEXPPositon(HardwareParamter.PresetPara.volPosition);

#ifdef AMPERO_FLEX_PRIMARY
            SetPatchVol(PresetPara->PatchVol);
#else
            PresetParaChange(PresetPara);
#endif

			pedal_volume_init();

			SetWarningFlag();

			SetBankNum(PresetNum);
			SetPreBankVal(PresetNum);
			return 0;
		}
		else
			return 1;
	}
	else
	{
		for(int i=0;i<(sizeof(PresetPara_t));i++)
			((uint8_t *)(PresetPara))[i] = ((uint8_t *)(&PresetParaTemp))[i];
		return 0;
	}
}

uint8_t SavePara(uint8_t PresetNum)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)PresetNum;
    return 1;
#endif
#line 3103
	_assert_((PresetNum <= USER_BANK_NUM_MAX));
#line 2088

	HardwareParamter.PresetPara.FileNum = HardwareParamter.GlobalPara.IRWavNum;

	int ParaNum;
	for(int i=0;i<(MAX_ALGOR_NUM-3);i++)
	{
		ParaNum = GetPareNum(i, HardwareParamter.PresetPara.LoadAlgorNum[i]);
		for(uint16_t j=0;j<(ParaNum);j++)
		{
			if(HardwareParamter.PresetPara.AlgorPresetPara[i][j] > 
				GetParaMaxVal(i, HardwareParamter.PresetPara.LoadAlgorNum[i], j))
			{
				HardwareParamter.PresetPara.AlgorPresetPara[i][j] = \
				GetParaMaxVal(i, HardwareParamter.PresetPara.LoadAlgorNum[i], j);
			}
		}
	}

	for(int i=0;i<(sizeof(PresetPara_t));i++)
		((uint8_t *)(&PresetParaTemp))[i] = ((uint8_t *)(&HardwareParamter.PresetPara))[i];

	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		/* Pass an aligned output to the encoder; the preset is packed on disk. */
		uint16_t algorEncode = PresetParaTemp.LoadAlgorNum[i];
		AlgorNumberToEncode(i, algorEncode, &algorEncode);
		PresetParaTemp.LoadAlgorNum[i] = algorEncode;
	}

	if(!GetSendToPC())
	{
		ReturnSetSavePara(PresetNum);
	}

	WriteUserBankData(PresetNum, (PresetPara_t *)(&PresetParaTemp));

	ReadParaSet(PresetNum, 1, (PresetPara_t *)(&HardwareParamter.PresetPara));

	return 0;
}

void SetAlgorProcessSequence(uint8_t *Sequence)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)Sequence;
    return;
#endif
#line 3175
	_assert_(Sequence);
#line 2131
	uint8_t Flag;

	for(int i=0;i<(DRUM_ALGOR_NUM);i++)
	{
		Flag=0;
		for(int j=0;j<(DRUM_ALGOR_NUM);j++)
		{
			if(((uint16_t *)Sequence)[j] == i)
			{
				Flag++;
			}
		}
		if(Flag != 1)
#line 3191
			_assert_(NULL);
#line 2147
	}

	for(int i=0;i<(DRUM_ALGOR_NUM);i++)
	{
		HardwareParamter.PresetPara.AlgorProcessSequence[i] = ((uint16_t *)Sequence)[i];
	}

	if(ADSP_SetAlgorProcessSequence(((uint16_t *)Sequence))==0)
	{
		int i;
		for(i=0;i<10;i++)
		{
			H_Delay(5);
			if(ADSP_SetAlgorProcessSequence(((uint16_t *)Sequence))==1)
				break;
		}
		if(i>=10)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnAlgorProcessSequence((uint16_t *)Sequence);
	}
}

void GetAlgorProcessSequence(uint8_t *Sequence)
{
#line 3232
	_assert_(Sequence);
#line 2178

	for(int i=0;i<(DRUM_ALGOR_NUM);i++)
	{
		((uint16_t *)Sequence)[i] = HardwareParamter.PresetPara.AlgorProcessSequence[i];
	}
}

void SetNoCAB_Isolate(uint16_t NoCAB_Isolate)
{
#line 3256
	_assert_((NoCAB_Isolate&0x00ff)<=1);
	_assert_(((NoCAB_Isolate>>8)&0x00ff)<=1);
#line 2191

	HardwareParamter.GlobalPara.NoCAB_Isolate = NoCAB_Isolate;

	GlobalSave();

	if(ADSP_SetCABIsolate(NoCAB_Isolate)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetCABIsolate(NoCAB_Isolate)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnCABIsolate(HardwareParamter.GlobalPara.NoCAB_Isolate);
	}
}

void GetNoCAB_Isolate(uint16_t *NoCAB_Isolate)
{
	*NoCAB_Isolate = HardwareParamter.GlobalPara.NoCAB_Isolate;
}

void SetBankPreSeleFlag(uint16_t BankPreSeleFlag)
{
#line 3312
	_assert_(BankPreSeleFlag<=1);
#line 2225

	HardwareParamter.GlobalPara.BankPreSeleFlag = BankPreSeleFlag;	

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnBankPreSeleFlag(HardwareParamter.GlobalPara.BankPreSeleFlag);
	}
}

void GetBankPreSeleFlag(uint16_t *BankPreSeleFlag)
{
	*BankPreSeleFlag = HardwareParamter.GlobalPara.BankPreSeleFlag;
}

void SetPreBankVal(uint16_t PreBankVal)
{
#line 3353
	_assert_(PreBankVal<TOTAL_BANK_NUM);
#line 2246

	HardwareParamter.PreBankVal = PreBankVal;	
}

void GetPreBankVal(uint16_t *PreBankVal)
{
	*PreBankVal = HardwareParamter.PreBankVal;
}

void SetEXP2ConnectType(uint16_t EXP2ConnectType)
{
#line 3386
	_assert_(EXP2ConnectType<=2);
#line 2260

	HardwareParamter.GlobalPara.EXP2ConnectType = EXP2ConnectType;
#ifdef AMPERO_FLEX_PRIMARY
    if(EXP2ConnectType!=0) {
        uint16_t v;
        FlexPrimaryExpressionReset();
        GetPalVol(&v);
        if(v!=255) SetPalVol(255);
    } else EXPProcess(GetADVal(EXPADC2_4),1);
#endif

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnEXP2ConnectType(HardwareParamter.GlobalPara.EXP2ConnectType);
	}
}

void GetEXP2ConnectType(uint16_t *EXP2ConnectType)
{
	*EXP2ConnectType = HardwareParamter.GlobalPara.EXP2ConnectType;
}

void SetUSB_INGain(uint16_t USB_IN_Gain)
{
#line 3423
	_assert_(USB_IN_Gain<=40);
#line 2281

	HardwareParamter.GlobalPara.USB_IN_Gain = USB_IN_Gain;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnSetUSB_INGain(USB_IN_Gain);
	}
}

void GetUSB_INGain(uint16_t *USB_IN_Gain)
{
	*USB_IN_Gain = HardwareParamter.GlobalPara.USB_IN_Gain;
}

void DeleteUserPatch(uint8_t PresetNum)
{
#line 3465
	_assert_((PresetNum >= USER_BANK_NUM_MIN) && (PresetNum <= USER_BANK_NUM_MAX));
#line 2302

	DeleUserBankData(PresetNum);
}

PresetPara_t Data;

uint16_t CheckUserPatch(uint8_t PresetNum)
{
#line 3490
	_assert_((PresetNum >= USER_BANK_NUM_MIN) && (PresetNum <= USER_BANK_NUM_MAX));
#line 2313

	if(ReadFlashBankData(PresetNum, &Data) == 1)
	{
		return 1;
	}

	return 0;
}

void DeleteUserIRWav(uint8_t IRNum)
{
#line 3515
	_assert_((IRNum >= USER_IR_NUM_MIN) && (IRNum <= USER_IR_NUM_MAX));
#line 2327

	DeleUserFlashIRData(IRNum);
}

uint16_t CheckUserIRWav(uint8_t IRNum)
{
#line 3539
	_assert_((IRNum >= USER_IR_NUM_MIN) && (IRNum <= USER_IR_NUM_MAX));
#line 2336

	uint32_t IRName[IR_NAME_MAX_NUM>>2];

	ReadIRName(IRNum, IRName);

	for(int i=0;i<sizeof(IRName);i++)
	{
		if(*(((uint8_t *)IRName)+i) == 0xff)
			return 1;
	}

	return 0;
}

uint16_t CheckUserCloneNam(uint32_t CloneNum)
{
#line 3570
	_assert_((CloneNum >= FX_CLONE_NUM_MIN) && (CloneNum <= AMP_CLONE_NUM_MAX));
#line 2355

	uint32_t CloneName[CLONE_NAME_MAX_NUM>>2];

	ReadCloneName(CloneNum, CloneName);

	for(int i=0;i<sizeof(CloneName) /2;i++)
	{
		if(*(((uint8_t *)CloneName)+i) == 0xff)
		{
			return 1;
		}
	}
	return 0;
}

void DeleteUserCloneNam(uint8_t CloneNum)
{
#line 3601
	_assert_((CloneNum >= FX_CLONE_NUM_MIN) && (CloneNum <= AMP_CLONE_NUM_MAX));
#line 2375

	DeleUserFlashCloneData(CloneNum);
}

void GetCTRLMode(uint16_t *CTRLMode)
{	
	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		CTRLMode[i] = HardwareParamter.PresetPara.CTRLFunModel[i];
	}
}

void SetCTRLMode(uint16_t *CTRLMode)
{
	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		HardwareParamter.PresetPara.CTRLFunModel[i] = CTRLMode[i];
	}

	if(!GetSendToPC())
	{
		ReturnSetCTRLMode(CTRLMode);
	}
}

void GetCTRLModeBit(uint8_t CTRMModeNum, uint16_t *CTRLMode)
{
#line 3659
	_assert_(CTRLMode);
	_assert_(CTRMModeNum<=6);
#line 2406

	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		CTRLMode[i] = (uint16_t)((HardwareParamter.PresetPara.CTRLFunModel[i]>>CTRMModeNum)&0x01);
	}
}

void SetCTRLModeBit(uint8_t CTRMModeNum, uint16_t *CTRLMode)
{
#line 3679
	_assert_(CTRLMode);
	_assert_(CTRMModeNum<=6);
#line 2419

	uint16_t CTRLMode_midi_buf[MAX_ALGOR_NUM] = {0};

	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		if(((CTRLMode[i])&0x01) == 1)
			HardwareParamter.PresetPara.CTRLFunModel[i] |= 
				((uint16_t)0x0001)<<CTRMModeNum;
		else if(((CTRLMode[i])&0x01) == 0)
			HardwareParamter.PresetPara.CTRLFunModel[i] &= 
				(~(((uint16_t)0x01)<<CTRMModeNum));

		CTRLMode_midi_buf[i] = HardwareParamter.PresetPara.CTRLFunModel[i];
	}

	if(!GetSendToPC())
	{
		ReturnSetCTRLMode(CTRLMode_midi_buf);
	}
}

void GetCTRL_Fun(uint16_t *CTRL_Fun)
{
	*CTRL_Fun = HardwareParamter.PresetPara.CTRL_Fun;

	if(*CTRL_Fun > 1)
		*CTRL_Fun = 0;
}

void SetCTRL_Fun(uint16_t CTRL_Fun)
{
	if(CTRL_Fun > 1)
		CTRL_Fun = 0;

	HardwareParamter.PresetPara.CTRL_Fun = CTRL_Fun;

	if(!GetSendToPC())
	{
		ReturnSetCTRL_Fun(CTRL_Fun);
	}
}

void GetCTRL_ModeLED(uint16_t *CTRL_ModeLED)
{
	*CTRL_ModeLED = HardwareParamter.PresetPara.CTRL_LED;
}

void SetCTRL_ModeLED(uint16_t CTRL_ModeLED)
{
#line 3767
	_assert_(CTRL_ModeLED<=1);
#line 2471

	HardwareParamter.PresetPara.CTRL_LED = CTRL_ModeLED;

	if(!GetSendToPC())
	{
		ReturnSetCTRL_ModeLED(CTRL_ModeLED);
	}
}

void GetCTRL2_FS(uint16_t *CTRL2_FS)
{
	*CTRL2_FS = HardwareParamter.GlobalPara.Reserve[GLOBAL_CTRL2_FS];
}

void SetCTRL2_FS(uint16_t CTRL2_FS)
{
#line 3785
	_assert_(CTRL2_FS <= 1);
#line 2490

	HardwareParamter.GlobalPara.Reserve[GLOBAL_CTRL2_FS] = CTRL2_FS;

	if(!GetSendToPC())
	{
		ReturnSetCTRL_ModeLED(CTRL2_FS);
	}
}

void GetCTRL3_FS(uint16_t *CTRL3_FS)
{
	*CTRL3_FS = HardwareParamter.GlobalPara.Reserve[GLOBAL_CTRL3_FS];
}

void SetCTRL3_FS(uint16_t CTRL3_FS)
{
#line 3803
	_assert_(CTRL3_FS <= 1);
#line 2509

	HardwareParamter.GlobalPara.Reserve[GLOBAL_CTRL3_FS] = CTRL3_FS;

	if(!GetSendToPC())
	{
		ReturnSetCTRL_ModeLED(CTRL3_FS);
	}
}

uint32_t ClearUserParaInit(void)
{
	if(!GetSendToPC())
	{
		FactoryState = 1;
		ReturnClearUserPara(0);
	}

	return ClearUserDataInit();
}

uint32_t ClearUserPara(void)
{
	return ClearAllUserData();
}

void ClearComplete(HardwareParamter_t *HardwareParamter)
{
	{
		DefaultGlobalPara(&HardwareParamter->GlobalPara);
	}

	GlobalParaCheck(&HardwareParamter->GlobalPara);

	SetUnbalOutputGain(HardwareParamter->GlobalPara.UnbalOutputGain);
	SetBalOutputGain(HardwareParamter->GlobalPara.BalOutputGain);

	DrumONOFF(HardwareParamter->DrumState);
	SetDrumType(HardwareParamter->GlobalPara.DrumStyle);
	if(HardwareParamter->GlobalPara.DrumBpm>250)
		HardwareParamter->GlobalPara.DrumBpm=250;
	SetDrumBpmVal(HardwareParamter->GlobalPara.DrumBpm);
	SetDrumVol(HardwareParamter->GlobalPara.DrumVol);

	SetUSBAudioRecSelect(0, (HardwareParamter->GlobalPara.USBAudioRec&0x00ff));
	SetUSBAudioRecSelect(1, ((HardwareParamter->GlobalPara.USBAudioRec>>8)&0x00ff));

	SetUnbalOutputCABState(HardwareParamter->GlobalPara.UnbalOutputCABState);

	SetInputGain(HardwareParamter->GlobalPara.InputGain);

	SetLoopPlayVol(HardwareParamter->GlobalPara.LoopLevel);
	SetLoopRecVol(HardwareParamter->GlobalPara.LoopRecLevel);
	SetLoopPRE_POST(HardwareParamter->GlobalPara.LoopPRE_POST);
	SetLoopPlaySpeed(HardwareParamter->GlobalPara.LoopSpeed);
	SetLoopPlayOrder(HardwareParamter->GlobalPara.LoopRev);

	SetGlobalVol(GetADVal(ADC0_3));

	ReadParaSet(HardwareParamter->GlobalPara.BankNum, 1, &HardwareParamter->PresetPara);

	SetPatchVol(HardwareParamter->PresetPara.PatchVol);

	SetTapTemmpoVal(HardwareParamter->PresetPara.TepTempoTime);
	SetVolEXPPositon(HardwareParamter->PresetPara.volPosition);

	SetSleepTime(HardwareParamter->GlobalPara.Reserve[DISPLAY_SLEEP_TIME]);
	HardwareParamter->sleep_time_cnt = 0;

	SetGlobalEQPara(0,HardwareParamter->GlobalPara.Reserve[EQ_PARA]);

	SetNoCAB_Isolate(HardwareParamter->GlobalPara.NoCAB_Isolate);

	if(!GetSendToPC())
	{
		FactoryState = 0;
		ReturnClearUserPara(100);
	}
}

void GetTunerONOFF(uint8_t *TunerONOFF)
{
	*TunerONOFF = HardwareParamter.TunerState;
}

void TunerONOFF(uint8_t TunerONOFF)
{
#line 3962
	_assert_(TunerONOFF <= 1);
#line 2598

	HardwareParamter.TunerState = TunerONOFF;
}

void GetTunerRefFre(uint16_t *Freq)
{
	*Freq = HardwareParamter.GlobalPara.TunerPitchVal;
}

void SetTunerRefFre(uint16_t Freq)
{
#line 3993
	_assert_((Freq>=432) && (Freq<=447));
#line 2612

	HardwareParamter.GlobalPara.TunerPitchVal = Freq;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnTunerRefFre(Freq);
	}
}

void GetTunerMode(uint16_t *TunerMode)
{
	*TunerMode = HardwareParamter.GlobalPara.TunerMode;

	if(*TunerMode>2)
		*TunerMode = 0;
}

void SetTunerMode(uint16_t TunerMode)
{
#line 4034
	_assert_(TunerMode<=2);
#line 2636

	HardwareParamter.GlobalPara.TunerMode = TunerMode;

	GlobalSave();
}

void GetTunerNote(uint16_t *Note)
{
	*Note = HardwareParamter.Tuner.PitchName;
}

void GetTunerSharp(uint16_t *Sharp)
{
	*Sharp = HardwareParamter.Tuner.Sharp;
}

void GetTunerNoteOffset(float *NoteOffset)
{
	*NoteOffset = HardwareParamter.Tuner.OffsetTarget;
}

void GetDrumONOFF(uint8_t *DrumONOFF)
{
	*DrumONOFF = HardwareParamter.DrumState;
}

void DrumONOFF(uint8_t DrumONOFF)
{
#line 4113
	_assert_(DrumONOFF <= 1);
#line 2667

	HardwareParamter.DrumState = DrumONOFF;
	if((DrumONOFF == 0)&&(HardwareParamter.GlobalPara.DreamLoopSync ==1))
	{
		SetDreamLoopSync(0);
	}

	if(!GetSendToPC())
	{
		ReturnDrumONOFF(HardwareParamter.DrumState);
	}
}

void DrumPause(uint8_t DrumPause)
{
#line 4139
	_assert_(DrumPause <= 1);
#line 2685

	HardwareParamter.DrumState = DrumPause;
}

void GetDrumType(uint16_t *DrumType)
{
	*DrumType = HardwareParamter.GlobalPara.DrumStyle;
}

void SetDrumType(uint16_t DrumType)
{
#line 4169
	_assert_(DrumType < 100);
#line 2699

	HardwareParamter.GlobalPara.DrumStyle = DrumType;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnDrumType(DrumType);
	}
}

void GetDrumBpmVal(uint16_t *BpmVal)
{
	*BpmVal = HardwareParamter.GlobalPara.DrumBpm;
}

void SetDrumBpmVal(uint16_t BpmVal)
{
#line 4205
	_assert_((BpmVal <= 250) && (BpmVal >= 40));
#line 2720

	HardwareParamter.GlobalPara.DrumBpm = BpmVal;

	GlobalSave();

    ADSP_SetDrumBPM(BpmVal);

	if(!GetSendToPC())
	{
		ReturnDrumBpmVal(BpmVal);
	}
}

void GetTapTemmpoVal(uint16_t *TepTempoTime)
{
	*TepTempoTime = HardwareParamter.PresetPara.TepTempoTime;
}

void SetTapTemmpoVal(uint16_t TepTempoTime)
{
	uint16_t BpmVal;
#line 4244
	_assert_(TepTempoTime<=(60000/40) && TepTempoTime>=(60000/250));
#line 2744

	HardwareParamter.PresetPara.TepTempoTime = TepTempoTime;

	if(ADSP_SetTapTempo(HardwareParamter.PresetPara.TepTempoTime)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetTapTempo(HardwareParamter.PresetPara.TepTempoTime)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnSetTapTemmpoVal(TepTempoTime);
	}
	if((HardwareParamter.GlobalPara.Reserve[GLOBAL_BPM_SYNC] == 1))
	{
		BpmVal = (uint16_t)((float)(60000.f/HardwareParamter.PresetPara.TepTempoTime)+0.5f);
		if(BpmVal>250)
		{
			BpmVal = 250;
		}
		else if(BpmVal<40)
		{
			BpmVal = 40;
		}
		SetDrumBpmVal(BpmVal);
	}
}

void GetDrumVol(uint16_t *DrumVol)
{
	*DrumVol = HardwareParamter.GlobalPara.DrumVol;
}

void SetDrumVol(uint16_t DrumVol)
{
#line 4309
	_assert_(DrumVol <= 255);
#line 2789

	HardwareParamter.GlobalPara.DrumVol = DrumVol;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnDrumVol(DrumVol);
	}
}

void GetDrumPlayProgress(uint16_t *Progress)
{
}

void GetLoopPlayVol(uint16_t *LoopVol)
{
	*LoopVol = HardwareParamter.GlobalPara.LoopLevel;
}

void SetLoopPlayVol(uint16_t LoopVol)
{
#line 4371
	_assert_(LoopVol <= 255);
#line 2814

	HardwareParamter.GlobalPara.LoopLevel = LoopVol;

	GlobalSave();

	if(ADSP_SetLoopPlayVol(LoopVol)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopPlayVol(LoopVol)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetLoopRecVol(uint16_t *LoopRecVol)
{
	*LoopRecVol = HardwareParamter.GlobalPara.LoopRecLevel;
}

void SetLoopRecVol(uint16_t LoopRecVol)
{
#line 4418
	_assert_(LoopRecVol <= 255);
#line 2843

	HardwareParamter.GlobalPara.LoopRecLevel = LoopRecVol;

	GlobalSave();

	if(ADSP_SetLoopRecVol(LoopRecVol)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopRecVol(LoopRecVol)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void UndoRedo(int flag)
{
	if(flag>0)
	{
	}
	else if(flag<0)
	{
	}
}

void GetLoopPRE_POST(uint16_t *PRE_POST)
{
	*PRE_POST = HardwareParamter.GlobalPara.LoopPRE_POST;
}

void SetLoopPRE_POST(uint16_t PRE_POST)
{
#line 4543
	_assert_(PRE_POST <= 1);
#line 2882

	if(ADSP_SetLoopPRE_POST(PRE_POST)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopPRE_POST(PRE_POST)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	HardwareParamter.GlobalPara.LoopPRE_POST = PRE_POST;

	GlobalSave();
}

void GetLoopState(uint16_t *State, uint8_t is_from_dsp)
{
	if (is_from_dsp)
	{
		if (ADSP_GetLoopState(State) == 0)
		{
			int i;
			for (i = 0; i < 5; i++)
			{
				H_Delay(5);
				if (ADSP_GetLoopState(State) == 1)
					break;
			}
			if (i >= 5)
				Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
		}

		HardwareParamter.LoopState= *State;	
	}
	else
	{
		*State = HardwareParamter.LoopState;
	}
}

void SetLoopState(uint16_t State)
{
#line 4614
	_assert_(State <= 5);
#line 2931

	HardwareParamter.LoopState = State;

	if(ADSP_SetLoopState(State)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopState(State)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetLoopPlaySpeed(uint16_t *Speed)
{
	*Speed = HardwareParamter.GlobalPara.LoopSpeed;
}

void SetLoopPlaySpeed(uint16_t Speed)
{
#line 4676
	_assert_(Speed <= 1);
#line 2958

	if(ADSP_SetLoopPlaySpeed(Speed)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopPlaySpeed(Speed)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	HardwareParamter.GlobalPara.LoopSpeed = Speed;

	GlobalSave();
}

void GetLoopPlayOrder(uint16_t *Order)
{
	*Order = HardwareParamter.GlobalPara.LoopRev;
}

void SetLoopPlayOrder(uint16_t Order)
{
#line 4741
	_assert_(Order <= 1);
#line 2987

	if(ADSP_SetLoopPlayOrder(Order)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopPlayOrder(Order)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	HardwareParamter.GlobalPara.LoopRev = Order;

	GlobalSave();
}

void GetLoopRecTime(uint16_t *Time)
{
	if(ADSP_GetLoopRecTime(Time)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_GetLoopRecTime(Time)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

uint16_t Dsp_LoopPlayProgress;

void GetLoopPlayProgress(uint16_t *Progress, uint8_t is_from_dsp)
{
	if (is_from_dsp)
	{
		if (ADSP_GetLoopPlayProgress(Progress) == 0)
		{
			int i;
			for (i = 0; i < 5; i++)
			{
				H_Delay(5);
				if (ADSP_GetLoopPlayProgress(Progress) == 1)
					break;
			}
			if (i >= 5)
				Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
		}
		Dsp_LoopPlayProgress = *Progress;
	}
	else
	{
		*Progress = Dsp_LoopPlayProgress;
	}
}

void ClearLoopData(void)
{
	if(ADSP_SetLoopState(5)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetLoopState(5)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetCTRL_TAP_Fun(uint16_t *CTRL_TAP_Fun)
{
	*CTRL_TAP_Fun = HardwareParamter.PresetPara.CTRL_TAP_Flag;
}

void SetCTRL_TAP_Fun(uint16_t CTRL_TAP_Fun)
{
#line 4886
	_assert_(CTRL_TAP_Fun <= 1);
#line 3074

	HardwareParamter.PresetPara.CTRL_TAP_Flag = CTRL_TAP_Fun;

	if(HardwareParamter.PresetPara.CTRL_TAP_Flag == 0)
	{
	}

	if(!GetSendToPC())
	{
		ReturnCTRL_TAP_Fun(CTRL_TAP_Fun);
	}
}

void GetEXPAlgorMode(uint16_t EXP_Num, uint16_t ModeNum, uint16_t *EXPTargetAlgorMode)
{
#line 4915
	_assert_(EXP_Num < EXP_NUM);
#line 3092
	*EXPTargetAlgorMode = HardwareParamter.PresetPara.EXPTargetAlgorMode[EXP_Num][ModeNum];
}

void GetEXPControlTarget(uint16_t EXP_Num, uint16_t *EXPTarget)
{
#line 4931
	_assert_(EXP_Num < EXP_NUM);
#line 3100
	*EXPTarget = HardwareParamter.PresetPara.EXPTarget[EXP_Num];
}

void SetEXPControlTarget(uint16_t EXP_Num, uint16_t EXPTarget)
{
#line 4946
	_assert_(EXP_Num < EXP_NUM);
	_assert_(EXPTarget<=1);
#line 3109

	HardwareParamter.PresetPara.EXPTarget[EXP_Num] = EXPTarget;
	ReturnEXPControlTarget(EXP_Num,EXPTarget);

	pedal_volume_init();
}

void GetEXPControlAlgorTarget(uint16_t EXP_Num, 
							uint16_t *Paratype, 
							uint16_t *Effect, 
							uint16_t *ParaNum)
{
#line 4974
	_assert_(EXP_Num < EXP_NUM);
#line 3124

	for(uint32_t i = 0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		Paratype[i] = HardwareParamter.PresetPara.EXPTargetAlgorMode[EXP_Num][i];
		Effect[i] = HardwareParamter.PresetPara.EXPTargetAlgorEffect[EXP_Num][i];
		ParaNum[i] = HardwareParamter.PresetPara.EXPTargetAlgorEffectParaNum[EXP_Num][i];
	}
}

void SetEXPControlAlgorTarget(uint16_t EXP_Num, 
							uint16_t *Paratype, 
							uint16_t *Effect, 
							uint16_t *ParaNum)
{
#line 5004
	_assert_(EXP_Num < EXP_NUM);
#line 3141

	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		if(Paratype[i] == 0xFF)
		{
			__NOP();
		}
		else
		{
#line 5014
			_assert_(Paratype[i] < MAX_ALGOR_NUM);
			_assert_(Effect[i] < AudioAlgorCun[Paratype[i]]);
			_assert_(ParaNum[i] <= GetPareNum(Paratype[i], Effect[i]));
#line 3155
		}
	}

	for(uint32_t i = 0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
		HardwareParamter.PresetPara.EXPTargetAlgorMode[EXP_Num][i] = Paratype[i];
		HardwareParamter.PresetPara.EXPTargetAlgorEffect[EXP_Num][i] = Effect[i];
		HardwareParamter.PresetPara.EXPTargetAlgorEffectParaNum[EXP_Num][i] = ParaNum[i];
	}

	if(!GetSendToPC())
	{
		ReturnEXPControlAlgorTarget(EXP_Num,Paratype,Effect,ParaNum);
	}
}

void set_pedal_algo_target(uint16_t which_pedal,
						   uint8_t target_index,
						   uint16_t algo_type_index,
						   uint16_t algo_index,
						   uint16_t para_index)
{
#line 5039
	_assert_(which_pedal < EXP_NUM);
#line 3180

	if(algo_type_index != 0xFF)
	{
#line 5043
		_assert_(algo_type_index < MAX_ALGOR_NUM);
		_assert_(algo_index < AudioAlgorCun[algo_type_index]);
		_assert_(para_index <= GetPareNum(algo_type_index, algo_index));
#line 3188
	}

	HardwareParamter.PresetPara.EXPTargetAlgorMode[which_pedal][target_index] = algo_type_index;
	HardwareParamter.PresetPara.EXPTargetAlgorEffect[which_pedal][target_index] = algo_index;
	HardwareParamter.PresetPara.EXPTargetAlgorEffectParaNum[which_pedal][target_index] = para_index;

	if(!GetSendToPC())
	{
		send_pedal_algo_target_to_pc(which_pedal, target_index, algo_type_index, algo_index, para_index);
	}
}

void GetEXPAlgorControlPara(uint16_t EXP_Num, 
							uint16_t EXPControlType,
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Curve)
{
#line 5076
	_assert_(EXP_Num < EXP_NUM);
	_assert_(EXPControlType <= EXP_CONTROL_TYPE_ALGOR_PARA);
#line 3210

	if(EXPControlType == EXP_CONTROL_TYPE_VOL)
	{
		Min[0] = HardwareParamter.PresetPara.EXPTargetVolMin[EXP_Num];
		Max[0] = HardwareParamter.PresetPara.EXPTargetVolMax[EXP_Num];
		Curve[0] = HardwareParamter.PresetPara.EXPTargetVolCurve[EXP_Num];
	}
	else if(EXPControlType == EXP_CONTROL_TYPE_ALGOR_PARA)
	{
		for(uint32_t i = 0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
		{
			Min[i] = HardwareParamter.PresetPara.EXPTargetAlgorMin[EXP_Num][i];
			Max[i] = HardwareParamter.PresetPara.EXPTargetAlgorMax[EXP_Num][i];
			Curve[i] = HardwareParamter.PresetPara.EXPTargetAlgorCurve[EXP_Num][i];
		}
	}
}

void SetEXPAlgorControlPara(uint16_t EXP_Num, 
							uint16_t EXPControlType, 
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Curve)
{
#line 5116
	_assert_(EXP_Num < EXP_NUM);
	_assert_(EXPControlType <= EXP_CONTROL_TYPE_ALGOR_PARA);
#line 3238

	for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
	{
#line 5124
		_assert_(Min[i] <= 100);
		_assert_(Max[i] <= 100);
		_assert_(Curve[i] <= EXP_CURVE_LOG);
#line 3246
	}

	if(EXPControlType == EXP_CONTROL_TYPE_VOL)
	{
		HardwareParamter.PresetPara.EXPTargetVolMin[EXP_Num] = Min[0];
		HardwareParamter.PresetPara.EXPTargetVolMax[EXP_Num] = Max[0];
		HardwareParamter.PresetPara.EXPTargetVolCurve[EXP_Num] = Curve[0];
	}
	else if(EXPControlType == EXP_CONTROL_TYPE_ALGOR_PARA)
	{
		for(uint32_t i = 0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
		{
			HardwareParamter.PresetPara.EXPTargetAlgorMin[EXP_Num][i] = Min[i];
			HardwareParamter.PresetPara.EXPTargetAlgorMax[EXP_Num][i] = Max[i];
			HardwareParamter.PresetPara.EXPTargetAlgorCurve[EXP_Num][i] = Curve[i];
		}
	}

	if(!GetSendToPC())
	{
		ReturnEXPAlgorControlPara(EXP_Num,EXPControlType,Min,Max,Curve);
	}
}

void GetEXPCalibrationMinMax(uint16_t EXP_Num, 
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Trigger)
{
#line 5168
	_assert_(EXP_Num < EXP_NUM);
#line 3278

	Min[0] = HardwareParamter.EXPCalibration.EXPCalibrationMin[EXP_Num];
	Max[0] = HardwareParamter.EXPCalibration.EXPCalibrationMax[EXP_Num];
	Trigger[0] = HardwareParamter.EXPCalibration.EXPTrigger[EXP_Num];
}

void SetEXPCalibrationMinMax(uint16_t EXP_Num, 
							uint16_t Min, 
							uint16_t Max, 
							uint16_t Trigger)
{
	HardwareParamter.EXPCalibration.EXPCalibrationMin[EXP_Num] = Min + 3;
	HardwareParamter.EXPCalibration.EXPCalibrationMax[EXP_Num] = Max;
	HardwareParamter.EXPCalibration.EXPTrigger[EXP_Num] = Trigger;
}

void SaveEXPCalibrationData(void)
{
	WriteEXPCalibrationData(&HardwareParamter.EXPCalibration);
}

void GetInputGain(uint16_t *Gain)
{
	*Gain = HardwareParamter.GlobalPara.InputGain;
}

void SetInputGain(uint16_t Gain)
{
#line 5239
	_assert_(Gain <= 40);
#line 3309

	HardwareParamter.GlobalPara.InputGain = Gain;

	if(ADSP_SetInputGain(Gain)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetInputGain(Gain)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnInputGain(HardwareParamter.GlobalPara.InputGain);
	}

	GlobalSave();
}

void GetUnbalOutputGain(uint16_t *Gain)
{
	*Gain = HardwareParamter.GlobalPara.UnbalOutputGain;
}

void SetUnbalOutputGain(uint16_t Gain)
{
#line 5290
	_assert_(Gain <= 1);
#line 3343

	HardwareParamter.GlobalPara.UnbalOutputGain = Gain;

	GlobalSave();
}

void GetBalOutputGain(uint16_t *Gain)
{
	*Gain = HardwareParamter.GlobalPara.BalOutputGain;
}

void SetBalOutputGain(uint16_t Gain)
{
#line 5323
	_assert_(Gain <= 1);
#line 3359

	HardwareParamter.GlobalPara.BalOutputGain = Gain;

	GlobalSave();
}

void GetUnbalOutputCABState(uint16_t *CABState)
{
	*CABState = HardwareParamter.GlobalPara.UnbalOutputCABState;
}

void SetUnbalOutputCABState(uint16_t CABState)
{
#line 5359
	_assert_(CABState <= 1);
#line 3375

	HardwareParamter.GlobalPara.UnbalOutputCABState = CABState;

	GlobalSave();

	ADSP_SetUnbalOutputCABState(CABState);
}

void GetFS_Fun(uint16_t FS_Num, uint16_t *FS_Fun)
{
#line 5396
	_assert_(FS_Num <= 15);
#line 3388
	switch(FS_Num)
	{
		case 0:
			*FS_Fun = HardwareParamter.GlobalPara.FS_Click[0];break;
		case 1:
			*FS_Fun = HardwareParamter.GlobalPara.FS_Hold[0];break;
		case 2:
			*FS_Fun = HardwareParamter.GlobalPara.FS_Click[1];break;
		case 3:
			*FS_Fun = HardwareParamter.GlobalPara.FS_Hold[1];break;
		case 4:
			*FS_Fun = 0; break;
		case 5:
			*FS_Fun = 0; break;
		case 6:
			*FS_Fun = 0; break;
		case 7:
			*FS_Fun = 0; break;
		case 8:
			*FS_Fun = HardwareParamter.GlobalPara.FS1AndFS2_Click;break;
		case 9:
			*FS_Fun = 0; break;
		case 10:
			*FS_Fun = 0; break;
		case 11:
			*FS_Fun = HardwareParamter.GlobalPara.ExternalFS_L_Click;break;
		case 12:
			*FS_Fun = 0; break;
		case 13:
			*FS_Fun = HardwareParamter.GlobalPara.ExternalFS_R_Click;break;
		case 14:
			*FS_Fun = 0; break;
		case 15:
			*FS_Fun = 0; break;
		default:
			break;
	}
}

void SetFS_Fun(uint16_t FS_Num, uint16_t FS_Fun)
{
#line 5465
	_assert_(FS_Num <= 15);
	_assert_(FS_Fun < FS_MAX_FUN);
#line 3433

	switch(FS_Num)
	{
		case 0:
			HardwareParamter.GlobalPara.FS_Click[0] = FS_Fun;break;
		case 1:
			HardwareParamter.GlobalPara.FS_Hold[0] = FS_Fun;break;
		case 2:
			HardwareParamter.GlobalPara.FS_Click[1] = FS_Fun;break;
		case 3:
			HardwareParamter.GlobalPara.FS_Hold[1] = FS_Fun;break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			break;
		case 7:
			break;
		case 8:
			HardwareParamter.GlobalPara.FS1AndFS2_Click = FS_Fun;break;
		case 9:
			break;
		case 10:
			break;
		case 11:
			HardwareParamter.GlobalPara.ExternalFS_L_Click = FS_Fun;break;
		case 12:
			break;
		case 13:
			HardwareParamter.GlobalPara.ExternalFS_R_Click = FS_Fun;break;
		case 14:
			break;
		case 15:
			break;
		default:
			break;
	}
	if(FS_Num>=0 && FS_Num<=15)
		GlobalSave();

	if(!GetSendToPC())
	{
		ReturnFS_Fun(FS_Num,FS_Fun);
	}
}

void GetLooperFS_Fun(uint16_t FS_Num, uint16_t *FS_Fun)
{
#line 5517
	_assert_(FS_Num < 4);	
#line 3485
	*FS_Fun = HardwareParamter.GlobalPara.Reserve[GLOBAL_LOOPERFS1_FUNC+FS_Num];
}

void SetLooperFS_Fun(uint16_t FS_Num, uint16_t FS_Fun)
{
#line 5523
	_assert_(FS_Num < 4);
#line 3493

	HardwareParamter.GlobalPara.Reserve[GLOBAL_LOOPERFS1_FUNC+FS_Num] = FS_Fun;
	if(FS_Num>=0 && FS_Num<=3)
		GlobalSave();
}

void GetLCDBacklight(uint16_t *Backlight)
{
#line 5544
	_assert_(Backlight);
#line 3504

	*Backlight = HardwareParamter.LCD_Backlight;
}

void SetLCDBacklight(uint16_t Backlight)
{
#line 5559
	_assert_(Backlight <= 1);
#line 3513

	HardwareParamter.LCD_Backlight = Backlight;

	if(Backlight == 0)
	{
		LCD_Backlight_OFF();
	}
	else
	{
		 LCD_Backlight_ON();
	}
}

void GetLCDContrast(uint16_t *Contrast)
{
	*Contrast = HardwareParamter.GlobalPara.LCDContrast;
}

void SetLCDContrast(uint16_t Contrast)
{
#line 5599
	_assert_(Contrast <= 100);
#line 3536

	HardwareParamter.GlobalPara.LCDContrast = Contrast;

	GlobalSave();
}

void SetTouchLock(void)
{
	HardwareParamter.TouchLock = 1;
}

void SetTouchUnLock(void)
{
	HardwareParamter.TouchLock = 0;
}

uint32_t GetTouchLockState(void)
{
	return HardwareParamter.TouchLock;
}

void GetUSBMIDI_CH(uint16_t *CH)
{
	*CH = HardwareParamter.GlobalPara.USBMIDI_CH;
}

void SetUSBMIDI_CH(uint16_t CH)
{
#line 5669
	_assert_(CH <= 16);
#line 3567

	HardwareParamter.GlobalPara.USBMIDI_CH = CH;

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnUSBMIDI_CH(HardwareParamter.GlobalPara.USBMIDI_CH);
	}
}

void GetUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t *RecSelect)
{
	if(USBAudioCh==0)
	{
		*RecSelect = (HardwareParamter.GlobalPara.USBAudioRec & 0x00ff);
	}
	else if(USBAudioCh==1)
	{
		*RecSelect = ((HardwareParamter.GlobalPara.USBAudioRec >> 8)&0x00ff);
	}
}

void SetUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t RecSelect)
{
#line 5724
	_assert_(USBAudioCh <= 1);
	_assert_(RecSelect <= 1);
#line 3596

	uint16_t ADSP_RecSelect[2];

	if(USBAudioCh==0)
	{
		HardwareParamter.GlobalPara.USBAudioRec = ((HardwareParamter.GlobalPara.USBAudioRec & 0xff00) | RecSelect);
	}
	else if(USBAudioCh==1)
	{
		HardwareParamter.GlobalPara.USBAudioRec = (HardwareParamter.GlobalPara.USBAudioRec & 0x00ff) | (RecSelect<<8);
	}

	ADSP_RecSelect[1] = (HardwareParamter.GlobalPara.USBAudioRec>>0)&0x00ff;
	ADSP_RecSelect[0] = (HardwareParamter.GlobalPara.USBAudioRec>>8)&0x00ff;
	if(ADSP_SetUSBAudioRecSelect(ADSP_RecSelect)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetUSBAudioRecSelect(ADSP_RecSelect)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnUSBAudioRecSelect( USBAudioCh,  RecSelect);
	}
}

void GetCAB_OFF(uint16_t *CAB_OFF)
{
	*CAB_OFF = 0;
}

void SetCAB_OFF(uint16_t CAB_OFF)
{
}

void SetUSBOut_Gain(uint16_t USB_OutGain)
{
#line 5815
	_assert_(USB_OutGain <= 26);
#line 3645

	HardwareParamter.GlobalPara.USB_OUT_Gain = USB_OutGain;

	if(!GetSendToPC())
	{
		ReturnSetUSB_Gain( USB_OutGain);
	}
}

void GetUSBOut_Gain(uint16_t *USB_OutGain)
{
	*USB_OutGain = HardwareParamter.GlobalPara.USB_OUT_Gain;
}

void SetNameNumSel(uint16_t NameNumSel)
{
#line 5847
	_assert_(NameNumSel <= 1);
#line 3664

	HardwareParamter.GlobalPara.NameNumSel = NameNumSel;

	if(!GetSendToPC())
	{
		ReturnSetNameNumSel( NameNumSel);
	}
}

void GetNameNumSel(uint16_t *NameNumSel)
{
	*NameNumSel = HardwareParamter.GlobalPara.NameNumSel;
}

void SetDreamLoopSync(uint16_t DreamLoopSync)
{
#line 5880
	_assert_(DreamLoopSync <= 1);
#line 3683

	HardwareParamter.GlobalPara.DreamLoopSync = DreamLoopSync;

	if(!GetSendToPC())
	{
		ReturnSetDreamLoopSync( DreamLoopSync);
	}

	if(ADSP_SetDrumLoopSync(DreamLoopSync)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetDrumLoopSync(DreamLoopSync)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}
}

void GetDreamLoopSync(uint16_t *DreamLoopSync)
{
	*DreamLoopSync = HardwareParamter.GlobalPara.DreamLoopSync;
}

static dsp_monitor_t dsp_monitor;

void GetAudioProcessTime(uint32_t *ProcessTime)
{
	ADSP_GetAudioProcessTime(&dsp_monitor);
    *ProcessTime = dsp_monitor.process_time;
}

void GetGainDetector(uint8_t *gain)
{
    gain[0] = dsp_monitor.gain[0];
    gain[1] = dsp_monitor.gain[1];
    gain[2] = dsp_monitor.gain[2];
}

uint8_t * GetVersions(void)
{
	return (uint8_t *)VERSIONS;
}

uint8_t * GetVersions1(void)
{
	return (uint8_t *)DISPLAY_VERSIONS;
}

void SetSendToPC(void)
{
	StructAudio.SendToPC_Flag = 1;
}

void ClearSendToPC(void)
{
	StructAudio.SendToPC_Flag = 0;
}

uint32_t GetSendToPC(void)
{
	return StructAudio.SendToPC_Flag;
}

void  Setlanguagetype(uint16_t languagetype)
{
	HardwareParamter.GlobalPara.Reserve[GLOBAL_LANGUAGETYPE] = languagetype;
	GlobalSave();
}

void Getlanguagetype(uint16_t *languagetype)
{
	*languagetype = HardwareParamter.GlobalPara.Reserve[GLOBAL_LANGUAGETYPE];
}

void  SetSkin(uint16_t Skintype)
{
	uint16_t valid = Skintype < SKINCOLOR_NUM ? Skintype : 0;
    if (HardwareParamter.GlobalPara.Reserve[GLOBAL_SKINTYPE] == valid)
        return;
    HardwareParamter.GlobalPara.Reserve[GLOBAL_SKINTYPE] = valid;
    GlobalSave();
}

void GetSkin(uint16_t *Skintype)
{
	uint16_t stored = HardwareParamter.GlobalPara.Reserve[GLOBAL_SKINTYPE];
    *Skintype = stored < SKINCOLOR_NUM ? stored : 0;
}

void  SetSleepTime(uint16_t SleepTime)
{
	uint8_t time[9] = {0,1,5,10,20,30,40,50,60};
	HardwareParamter.GlobalPara.Reserve[DISPLAY_SLEEP_TIME] = SleepTime;
	HardwareParamter.SleepTime = time[SleepTime]*60*1000;
	GlobalSave();
}

uint16_t GetSleepTime(void)
{
	return HardwareParamter.GlobalPara.Reserve[DISPLAY_SLEEP_TIME];
}

void SetBpmSync(uint16_t BpmSync)
{
	uint16_t BpmVal;
	HardwareParamter.GlobalPara.Reserve[GLOBAL_BPM_SYNC] = BpmSync;
	if(HardwareParamter.GlobalPara.Reserve[GLOBAL_BPM_SYNC]== 1)
	{
		BpmVal = (uint16_t)((float)(60000.f/HardwareParamter.PresetPara.TepTempoTime)+0.5f);
		if(BpmVal>250)
		{
			BpmVal = 250;
		}
		else if(BpmVal<40)
		{
			BpmVal = 40;
		}
		SetDrumBpmVal(BpmVal);
	}
	GlobalSave();

	if(!GetSendToPC())
	{
		ReturnSetBpmSync( BpmSync);
	}
}

void GetBpmSync(uint16_t *BpmSync)
{
	*BpmSync = HardwareParamter.GlobalPara.Reserve[GLOBAL_BPM_SYNC];
}

PresetPara_t PresetParaTemp_FSrestore;

uint8_t PresetParaBK(void)
{
	for(int i=0;i<(sizeof(PresetPara_t));i++)
			((uint8_t *)(&PresetParaTemp_FSrestore))[i] = ((uint8_t *)(&HardwareParamter.PresetPara))[i];
	return GetBankNum();
}

void PresetParaReStore(uint8_t PresetNum)
{
#ifdef AMPERO_FLEX_PRIMARY
    (void)ReadParaSet(PresetNum,1,(PresetPara_t *)&HardwareParamter.PresetPara);
    return;
#endif
	for(int i=0;i<(sizeof(PresetPara_t));i++)
			((uint8_t *)(&HardwareParamter.PresetPara))[i] = ((uint8_t *)(&PresetParaTemp_FSrestore))[i];

			PresetParaChange(&HardwareParamter.PresetPara);

			SetPatchVol(HardwareParamter.PresetPara.PatchVol);

			SetTapTemmpoVal(HardwareParamter.PresetPara.TepTempoTime);

			SetVolEXPPositon(HardwareParamter.PresetPara.volPosition);

			SetWarningFlag();

			SetBankNum(PresetNum);
			SetPreBankVal(PresetNum);
}

uint16_t EQ_Para_Cache[ALGOR_PARA_NUM];

static void GlobalEQ_MCU_DSP(uint16_t para,uint16_t *val)
{
  *val = *val - 100;
	uint16_t eq_val;
	switch(para)
	{
		case 0:
		case 2:
		case 5:
			eq_val = val[0];
			if(eq_val > 1000)
			{
				eq_val = 1000+(eq_val-1000)*100;
				val[0] = eq_val;
			}
			break;
		case 3:
			val[0] = val[0] + 1;
			break;
		default:;break;
	}
}

uint16_t GetGlobalEQPara(uint16_t ParaNum)
{
	return HardwareParamter.GlobalPara.Reserve[EQ_PARA+ParaNum];
}

void SetGlobalEQPara(uint16_t ParaNum,uint16_t val)
{
	HardwareParamter.GlobalPara.Reserve[EQ_PARA+ParaNum] = val;
	GlobalSave();

	for(uint8_t i=0;i<EQ_PARA_SIZE;i++)
	{
		EQ_Para_Cache[i] = HardwareParamter.GlobalPara.Reserve[EQ_PARA+i];
		GlobalEQ_MCU_DSP(i,&EQ_Para_Cache[i]);
	}

	if(ADSP_SetGlobalEQ(HardwareParamter.GlobalPara.Reserve[EQ_ONOFF],EQ_Para_Cache)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetGlobalEQ(HardwareParamter.GlobalPara.Reserve[EQ_ONOFF],EQ_Para_Cache)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnSetGlobalEQPara( ParaNum,val);
	}
}

uint16_t GetEQOnOff(void)
{
	return HardwareParamter.GlobalPara.Reserve[EQ_ONOFF];
}

void SetEQOnOff(uint16_t EQOnOff)
{
#line 6218
	_assert_(EQOnOff<=1);
#line 3913
	HardwareParamter.GlobalPara.Reserve[EQ_ONOFF] = EQOnOff;	

	for(uint8_t i=0;i<EQ_PARA_SIZE;i++)
	{
		EQ_Para_Cache[i] = HardwareParamter.GlobalPara.Reserve[EQ_PARA+i];
		GlobalEQ_MCU_DSP(i,&EQ_Para_Cache[i]);
	}

	if(ADSP_SetGlobalEQ(HardwareParamter.GlobalPara.Reserve[EQ_ONOFF],EQ_Para_Cache)==0)
	{
		int i;
		for(i=0;i<5;i++)
		{
			H_Delay(5);
			if(ADSP_SetGlobalEQ(HardwareParamter.GlobalPara.Reserve[EQ_ONOFF],EQ_Para_Cache)==1)
				break;
		}
		if(i>=5)
			Reset_ADSP((HardwareParamter_t *)&HardwareParamter, NOP);
	}

	if(!GetSendToPC())
	{
		ReturnSetEQOnOff( EQOnOff);
	}

	GlobalSave();
}

uint16_t GetGlobalEQ(uint16_t *OFFON, uint16_t *Param)
{
	ADSP_GetGlobalEQ(OFFON, Param);

	*OFFON = GetEQOnOff();
	for(uint16_t i=0;i<EQ_PARA_SIZE;i++)
	{
		Param[i] = GetGlobalEQPara(i);
	}

	return 0;
}

uint16_t SetGlobalEQ(uint16_t OFFON, uint16_t *Param)
{
	SetEQOnOff(OFFON);
	for(uint16_t i=0;i<EQ_PARA_SIZE;i++)
	{
		SetGlobalEQPara(i,Param[i]);
	}

	GlobalSave();
	return 0;
}

uint16_t GetImportIR(uint16_t *flag)
{
	*flag = HardwareParamter.ImportIR;
	return 0;
}

uint16_t SetImportIR(uint16_t flag)
{
	HardwareParamter.ImportIR = flag;
	return 0;
}

uint16_t GetImportToneClone(uint16_t *flag)
{
	*flag = HardwareParamter.ImportToneClone;
	return 0;
}

uint16_t SetImportToneClone(uint16_t flag)
{
	HardwareParamter.ImportToneClone = flag;
	return 0;
}

void pedal_volume_init(void)
{
#ifdef AMPERO_FLEX_PRIMARY
    FlexWireChain d;
    uint16_t connection,volume;
    GetEXP2ConnectType(&connection);
    if(connection==0 && FlexPrimaryGetDraft(&d)==FLEX_WIRE_OK &&
       (d.assign.exp_target&15u)==FLEX_EXP_VOLUME) {
        EXPProcess(GetADVal(EXPADC2_4),1);
    } else {
        GetPalVol(&volume);
        if(volume!=255) SetPalVol(255);
    }
    return;
#endif
	uint16_t EXPTarget;

	GetEXPControlTarget(1, &EXPTarget);

	if (EXPTarget == EXP_CONTROL_TYPE_VOL)
		EXPProcess(GetADVal(EXPADC2), 1);
	else
		SetPalVol(0xff);
}
