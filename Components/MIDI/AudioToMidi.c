/*
 * 将设备的音色、演奏控制和系统设置变化编码为发往编辑器的 MIDI 通知。
 * Encodes changes to presets, performance controls and system settings as MIDI notifications for the editor.
 */

#include "AudioToMidi.h"

void ReturnAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON)
{
	uint16_t algorEncode[1];
	AlgorNumberToEncode(AlgorType, Algor, algorEncode);

	SendDataBuff[0] =  (algorEncode[0]>>8)&0xff;
	SendDataBuff[1] =  algorEncode[0]&0xff;

	SysExRequestSend(UFX1_TYPE+(0x10000*AlgorType),SendDataBuff,2);	

	ReturnAlgorOFFON( AlgorType,  Algor,  OFFON);
}

void ReturnIRWavNum(uint16_t IRWavNum)
{
}

void ReturnIR_FileChang(uint32_t FileNum, uint16_t OFFON)
{
}

void ReturnAlgorOFFON(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON)
{
	SendDataBuff[0] = OFFON*127;

	SysExRequestSend(UFX1_MODULE_ONOFF+(0x10000*AlgorType),SendDataBuff,1);	
}

void ReturnPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t para)
{
	uint16_t algorEncode[1];
	uint16_t SyncFlag[6]={0},ReturnVal,flag = 0;
	uint16_t Vaule,maxVaule,syncpara[1];

	AlgorNumberToEncode(Paratype, Effect, algorEncode);

	ReturnVal = JudgeSyncProc(Paratype, Effect, SyncFlag);

	if(ReturnVal!=0)
	{
		if(ParaNum == SyncFlag[1])
		{
			GetPara(Paratype, Effect, SyncFlag[0], syncpara);
			if(syncpara[0])
			{
				maxVaule = SyncFlag[2];
				Vaule = para;
				Vaule = Vaule*maxVaule/10;

				SendDataBuff[0] = (algorEncode[0] >> 8)&0xff;
				SendDataBuff[1] = algorEncode[0]&0xff;
				SendDataBuff[2] = ParaNum;
				SendDataBuff[3] = Vaule / 128;
				SendDataBuff[4] = Vaule % 128;

				flag = 1;
			}
		}
		else if(ParaNum == SyncFlag[4] && ReturnVal == 2)
		{
			GetPara(Paratype, Effect, SyncFlag[3], syncpara);
			if(syncpara[0])
			{
				maxVaule = SyncFlag[5];
				Vaule = para;
				Vaule = Vaule*maxVaule/10;

				SendDataBuff[0] = (algorEncode[0] >> 8)&0xff;
				SendDataBuff[1] = algorEncode[0]&0xff;
				SendDataBuff[2] = ParaNum;
				SendDataBuff[3] = Vaule / 128;
				SendDataBuff[4] = Vaule % 128;

				flag = 1;
			}
		}
	}

	if(!flag)
	{	
		SendDataBuff[0] = (algorEncode[0] >> 8)&0xff;
		SendDataBuff[1] = algorEncode[0]&0xff;
		SendDataBuff[2] = ParaNum;
		SendDataBuff[3] = para / 128;
		SendDataBuff[4] = para % 128;
	}

	SysExRequestSend(UFX1_PARAMETERS+(0x10000*Paratype),SendDataBuff,5);	
}

void ReturnSetPalVol(uint16_t Vol)
{
	CCRequestSend(PATCH_VOLUME,Vol);	
}

void ReturnPatchVol(uint16_t Vol)
{
	SendDataBuff[0] = (uint16_t)((float)Vol*99/255+0.5f);

	SysExRequestSend(PRESENT_VOLUME,SendDataBuff,1);
}

void ReturnVolEXPPositon(uint16_t palPosition)
{
	CCRequestSend(VOLUME_EXP_POSITION, (uint8_t)palPosition);
}

void ReturnGlobalVol(uint16_t Vol)
{
}

void ReturnKnobControl(uint8_t Knob, 
					uint8_t Paratype, 
					uint16_t Effect, 
					uint16_t ParaNum)
{
	uint32_t KnobControlAddr;
	uint16_t algorEncode[1];

	KnobControlAddr = Knob*0x100 + GLOBAL_KNOB1_TARGET;

	for(uint8_t i=0;i<12;i++)
	{
		if(Paratype == KNOB_FUNC_PC_MCU[i])
		{
			if(i>=3)
			{
				AlgorNumberToEncode(Paratype, Effect, algorEncode);
			}
			else
			{
				algorEncode[0] = 0x0000;
			}
			Paratype = i;
			i=11;
		}
	}

	SendDataBuff[0] =  Paratype;
	SendDataBuff[1] =  (algorEncode[0]>>8)&0xff;
	SendDataBuff[2] =  algorEncode[0]&0xff;
	SendDataBuff[3] =  ParaNum;

	SysExRequestSend(KnobControlAddr,SendDataBuff,4);
}

void ReturnBankNum(uint32_t BankNum)
{
	SendDataBuff[0] =  !(BankNum/99);
	SendDataBuff[1] =  BankNum%99+1;

	SysExRequestSend(GLOBAL_PATCH,SendDataBuff,2);
}

void ReturnBankName(uint8_t *Name)
{
	uint8_t i,patchNum;

	patchNum = GetBankNum();
  BankNameStr = BankNameStr_t;
	BankNameStr = GetBankName(patchNum);

	SendDataBuff[0] =  1;
	SendDataBuff[1] =  patchNum%99;

	for(i = 0;i < NAME_SIZE;i++)
	{
		SendDataBuff[2 + i] = BankNameStr[i];
		if(BankNameStr[i] == '\0')
		{
			for(;i < NAME_SIZE;i++)
			{
				SendDataBuff[2 + i] = 0x00;
			}
		}
	}
	SysExRequestSend(UPATCH_NAME_1,SendDataBuff,i);	
}

uint8_t ReturnPresetParaChange(PresetPara_t *PresetData)
{
	return 0;
}

void ReturnSetCTRLMode(uint16_t *CTRLMode)
{
	for(int i=0;i<(MAX_ALGOR_NUM);i++)
	{
		SendDataBuff[0] = CTRLMode[i];

		SysExRequestSend(CTRL_FX1 + i,SendDataBuff,1);
	}	
}

void ReturnTunerONOFF(uint8_t TunerONOFF)
{
	CCRequestSend(TUNER_ONOFF,TunerONOFF);	
}

void ReturnTunerRefFre(uint16_t Freq)
{
	SendDataBuff[0] = Freq - 435;

	SysExRequestSend( MIDI_TUNER_REF_PITCH,SendDataBuff,1);
}

void ReturnDrumONOFF(uint8_t DrumONOFF)
{
	SendDataBuff[0] = (DrumONOFF)*127;

	SysExRequestSend(SYS_DRUM_PLAY_STOP,SendDataBuff,1);
}

void ReturnDrumPause(uint8_t DrumPause)
{
  CCRequestSend(DRUM_PLAY_STOP,DrumPause);	
}

void ReturnDrumType(uint16_t DrumType)
{
	SendDataBuff[0] = DrumType;

	SysExRequestSend(SYS_DRUM_STYLE,SendDataBuff,1);
}

void ReturnDrumBpmVal(uint16_t BpmVal)
{
	SendDataBuff[0] = BpmVal/128;
	SendDataBuff[1] = BpmVal%128;
	SysExRequestSend(GLOBAL_TEMPO,SendDataBuff,2);
}

void ReturnSetTapTemmpoVal(uint16_t TepTempoTime)
{
	uint16_t BpmVal;
	BpmVal = (uint16_t)((float)(60000.f/TepTempoTime)+0.5f);

	if(BpmVal > 250) BpmVal = 250;
	if(BpmVal < 40) BpmVal = 40;

	SendDataBuff[0] = 0;
	SendDataBuff[1] = 0;
	SendDataBuff[2] = BpmVal/128;
	SendDataBuff[3] = BpmVal%128;

	SysExRequestSend(PRESENT_TEMPO_TIME,SendDataBuff,4);
}

void ReturnDrumVol(uint16_t DrumVol)
{
	SendDataBuff[0] = DrumVol*99/255;

	SysExRequestSend(SYS_DRUM_VOLUME,SendDataBuff,1);
}

void ReturnLoopPlayVol(uint16_t LoopVol)
{
	CCRequestSend(LOOPER_LOOP_LEVEL,LoopVol);	
}

void ReturnLoopRecVol(uint16_t LoopRecVol)
{
	CCRequestSend(LOOPER_REC_LEVEL,LoopRecVol);	
}

void ReturnLoopPRE_POST(uint16_t PRE_POST)
{
	CCRequestSend(LOOPER_PRE_POST,PRE_POST);	
}

void ReturnLoopState(uint16_t State)
{
}

void ReturnLoopPlaySpeed(uint16_t Speed)
{
	CCRequestSend(LOOPER_SPEED,Speed);
}

void ReturnCTRL_TAP_Fun(uint16_t CTRL_TAP_Fun)
{
	SendDataBuff[0] = CTRL_TAP_Fun;

	SysExRequestSend(SYS_CTRL_TAP_FLAG,SendDataBuff,1);
}

void ReturnEXPControlTarget(uint16_t EXP_Num, uint16_t EXPTarget)
{
	SendDataBuff[0] = EXP_Num;
	SendDataBuff[1] = EXPTarget;

	SysExRequestSend(PRESENT_EXP_TARGET,SendDataBuff,2);
}

void ReturnEXPControlAlgorTarget( uint16_t EXP_Num, 
								uint16_t *Paratype, 
								uint16_t *Effect, 
								uint16_t *ParaNum)
{
	uint8_t temp;
	uint16_t algorEncode = 0;

	for (temp = 0; temp < EXP_CONTROL_ALGOR_PARA_NUM; temp++)
	{
		if (Paratype[temp] == 0xff)
		{
			for (int i = 0; i < 4; i++)
			{
				SendDataBuff[i] = 0;
			}
		}
		else
		{
			SendDataBuff[0] = Paratype[temp] + 1;
			AlgorNumberToEncode(Paratype[temp], Effect[temp], &algorEncode);
			SendDataBuff[1] = (algorEncode >> 8) & 0xff;
			SendDataBuff[2] = algorEncode & 0xff;
			SendDataBuff[3] = ParaNum[temp];
		}
		SysExRequestSend(EXP1_TARGET1 + (temp * 3) + (EXP_Num * 0x200), SendDataBuff, 4);
	}
}

void send_pedal_algo_target_to_pc(uint16_t which_pedal, uint8_t target_index, uint16_t algo_type_index, uint16_t algo_index, uint16_t para_index)
{
	uint16_t algorEncode = 0;

	if (algo_type_index == 0xff)
	{
		for (int i = 0; i < 4; i++)
		{
			SendDataBuff[i] = 0;
		}
	}
	else
	{
		SendDataBuff[0] = algo_type_index + 1;
		AlgorNumberToEncode(algo_type_index, algo_index, &algorEncode);
		SendDataBuff[1] = (algorEncode >> 8) & 0xff;
		SendDataBuff[2] = algorEncode & 0xff;
		SendDataBuff[3] = para_index;
	}
	SysExRequestSend(EXP1_TARGET1 + (target_index * 3) + (which_pedal * 0x200), SendDataBuff, 4);
}

void ReturnEXPAlgorControlPara( uint16_t EXP_Num, 
																uint16_t EXPControlType,
																uint16_t *Min, 
																uint16_t *Max, 
																uint16_t *Curve)
{
	uint8_t temp;

	if(EXPControlType == EXP_CONTROL_TYPE_VOL)
	{
		SendDataBuff[0] = Min[0];		
		SysExRequestSend(EXP1_VOLUME_MIN,SendDataBuff,1);
		SendDataBuff[0] = Max[0];		
		SysExRequestSend(EXP1_VOLUME_MAX,SendDataBuff,1);
		SendDataBuff[0] = Curve[0];		
		SysExRequestSend(EXP1_VOLUME_CURVE,SendDataBuff,1);
	}
	else if(EXPControlType == EXP_CONTROL_TYPE_ALGOR_PARA)
	{
		for(temp = 0;temp < EXP_CONTROL_ALGOR_PARA_NUM;temp++)
		{
			SendDataBuff[0] = Min[temp];		
			SysExRequestSend(EXP1_EXPRESSION_MIN_1+(temp*3) + (EXP_Num*0x200),SendDataBuff,1);
			SendDataBuff[0] = Max[temp];		
			SysExRequestSend(EXP1_EXPRESSION_MAX_1+(temp*3) + (EXP_Num*0x200),SendDataBuff,1);
			SendDataBuff[0] = Curve[temp];		
			SysExRequestSend(EXP1_EXPRESSION_CURVE_1+(temp*3) + (EXP_Num*0x200),SendDataBuff,1);
		}
	}
}

void ReturnEXPCalibrationMinMax(uint16_t EXP_Num, uint16_t Min, uint16_t Max)
{
	SendDataBuff[0] = Min;
	SendDataBuff[1] = Max;

	SysExRequestSend(EXP2_EXPRESSION_MIN_1 + (EXP_Num * 3),SendDataBuff,2);
}

void ReturnInputGain(uint16_t Gain)
{
	SendDataBuff[0] = Gain;

	SysExRequestSend(GLOBAL_INPUT,SendDataBuff,1);
}

void ReturnUnbalOutputGain(uint16_t Gain)
{
		SendDataBuff[0] = Gain;

		SysExRequestSend(GLOBAL_OUTPUT_UNBAL,SendDataBuff,1);
}

void ReturnBalOutputGain(uint16_t Gain)
{
	SendDataBuff[0] = Gain;

	SysExRequestSend(GLOBAL_OUTPUT_BAL,SendDataBuff,1);
}

void ReturnUnbalOutputCABState(uint16_t CABState)
{
	SendDataBuff[0] = CABState;

	SysExRequestSend(GLOBAL_OUTPUT_MODE,SendDataBuff,1);
}

void ReturnFS_Fun(uint16_t FS_Num, uint16_t FS_Fun)
{
	uint8_t temp;

	if(FS_Num < 11)
	{
		for(temp = 0;temp < FS_MAX_FUN;temp ++)
		{
			if(FS_FUNC_PC_MCU[temp] ==  FS_Fun)
			{
				SendDataBuff[0] =  temp;
				SysExRequestSend(FS_Num + GLOBAL_FS1_TAP,SendDataBuff,1);	
				temp = FS_MAX_FUN;
			}
		}
	}
	else
	{
		SendDataBuff[0] =  FS_Fun;
		SysExRequestSend(FS_Num + GLOBAL_FS1_TAP,SendDataBuff,1);	
		temp = FS_MAX_FUN;
	}
}

void ReturnLCDBacklight(uint16_t Backlight)
{
	SendDataBuff[0] =  Backlight;

	SysExRequestSend(GLOBAL_BRIGHTNESS,SendDataBuff,1);	
}

void ReturnLCDContrast(uint16_t Contrast)
{
	SendDataBuff[0] =  Contrast;

	SysExRequestSend(GLOBAL_CONTRAST,SendDataBuff,1);	
}

void ReturnTouchUnLock(uint32_t lockstate)
{
	CCRequestSend(SCREEN_LOCK_UNLOCK,lockstate);	
}

void ReturnUSBMIDI_CH(uint16_t CH)
{
	SendDataBuff[0] =  CH;
	SysExRequestSend(GLOBAL_MIDI_CHANNEL,SendDataBuff,1);	
}

void ReturnSetCTRL_Fun(uint16_t CTRL_Fun)
{
	SendDataBuff[0] =  (CTRL_Fun >> 0) & 0x0f;
	SendDataBuff[1] =  (CTRL_Fun >> 4) & 0x0f;
	SysExRequestSend(PRESENT_CTRL_FUN,SendDataBuff,2);	
} 

void ReturnSetSavePara(uint8_t PresetNum)
{
	SendDataBuff[0] =  1;
	SendDataBuff[1] =  PresetNum%99+1;
	SysExRequestSend(SAVE_CTRL,SendDataBuff,2);	
}

void ReturnUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t RecSelect)
{
	SendDataBuff[0] =  RecSelect;
	if(!USBAudioCh)
	{
		SysExRequestSend(GLOBAL_USB_AUDIO_L,SendDataBuff,1);	
	}
	else
	{
		SysExRequestSend(GLOBAL_USB_AUDIO_R,SendDataBuff,1);	
	}
}

void ReturnClearUserPara(uint16_t Progress)
{
	SendDataBuff[0] =  Progress;
	SysExRequestSend(SYS_FACTORY,SendDataBuff,1);
}

void ReturnSetCAB_OFF(uint16_t CAB_OFF)
{
}

void ReturnAlgorProcessSequence(uint16_t *Sequence)
{
	for(uint8_t i=0;i<9;i++)
	{
		SendDataBuff[i] = Sequence[i];
	}
	SysExRequestSend(PRESENT_ALGOR_SEQUENCE,SendDataBuff,9);
}

void ReturnCABIsolate(uint16_t Isolate)
{
	SendDataBuff[0] =  (Isolate>>8)&0xff;
	SendDataBuff[1] =  Isolate&0xff;
	SysExRequestSend(GLOBAL_CAB_ISOLATE,SendDataBuff,2);
}

void ReturnBankPreSeleFlag(uint16_t BankPreSeleFlag)
{
	SendDataBuff[0] =  BankPreSeleFlag;
	SysExRequestSend(GLOBAL_BANK_PRESELE_FLAG,SendDataBuff,1);
}

void ReturnEXP2ConnectType(uint16_t EXP2ConnectType)
{
	SendDataBuff[0] =  EXP2ConnectType;
	SysExRequestSend(GLOBAL_EXP2_CONNECT_TYPE,SendDataBuff,1);
}

void ReturnSetUSB_INGain(uint16_t USB_IN_Gain)
{
	SendDataBuff[0] =  USB_IN_Gain;
	SysExRequestSend(USB_INPUT_GAIN,SendDataBuff,1);
}

void ReturnSetCTRL_ModeLED(uint16_t CTRL_ModeLED)
{
	SendDataBuff[0] =  CTRL_ModeLED;
	SysExRequestSend(PRESENT_CTRL_LED,SendDataBuff,1);
}

void ReturnSetUSB_Gain(uint16_t USB_OutGain)
{
	SendDataBuff[0] =  USB_OutGain;
	SysExRequestSend(GLOBAL_USB_OUT_GAIN,SendDataBuff,1);
}

void ReturnSetNameNumSel(uint16_t NameNumSel)
{
	SendDataBuff[0] =  NameNumSel;
	SysExRequestSend(GLOBAL_NAME_NUM_SEL,SendDataBuff,1);
}

void ReturnSetDreamLoopSync(uint16_t DreamLoopSync)
{
	SendDataBuff[0] =  DreamLoopSync;
	SysExRequestSend(GLOBAL_DREAM_LOOPER_SYNC,SendDataBuff,1);
}

void ReturnSetBpmSync(uint16_t BpmSync)
{
	SendDataBuff[0] =  BpmSync;
	SysExRequestSend(GLOBAL_MIDI_BPM_SYNC,SendDataBuff,1);
}

void ReturnSetEQOnOff(uint16_t EQOnOff)
{
	SendDataBuff[0] =  EQOnOff;
	SysExRequestSend(GLOBAL_EQ_ONOFF,SendDataBuff,1);
}

void ReturnSetGlobalEQPara(uint16_t ParaNum,uint16_t val)
{
	SendDataBuff[0] =  ParaNum;
	SendDataBuff[1] =  val/128;
	SendDataBuff[2] =  val%128;
	SysExRequestSend(GLOBAL_EQ_PARA,SendDataBuff,3);
}
