/*
 * 处理 MIDI 控制与 SysEx 请求，读写设备参数、预设和音色数据。
 * Handles MIDI controls and SysEx requests to read and write device settings, presets and tone data.
 */

#include "MidiDeal.h"
#include "algorithmParaNameConstData.h"
#include "FlashDataProcess.h"
#include "fsl_src.h"
#include "config.h"
PresetPara_t SysexPresetPara;

uint8_t *BankNameStr = 0;
uint8_t BankNameStr_t[NAME_SIZE];
static uint16_t Paratype[EXP_CONTROL_ALGOR_PARA_NUM] = {0,0,0,0}; 
static uint16_t Effect[EXP_CONTROL_ALGOR_PARA_NUM]	 = {0,0,0,0};
static uint16_t ParaNum[EXP_CONTROL_ALGOR_PARA_NUM]	 = {0,0,0,0};

static uint16_t AlgorType;
static uint16_t Algor[1];
static uint16_t AlgorEncode[1];
static uint16_t Parameters[1];
static uint16_t Offon[1];

uint16_t ExpParatype[EXP_CONTROL_ALGOR_PARA_NUM] = {0};
uint16_t ExpEffect[EXP_CONTROL_ALGOR_PARA_NUM]	 = {0};
uint16_t ExpParaNum[EXP_CONTROL_ALGOR_PARA_NUM]	 = {0};
uint16_t ExpMin[EXP_CONTROL_ALGOR_PARA_NUM]		 = {0};
uint16_t ExpMax[EXP_CONTROL_ALGOR_PARA_NUM]		 = {0};
uint16_t ExpCurve[EXP_CONTROL_ALGOR_PARA_NUM]	 = {0};

static uint8_t  DealVaule8[16];
static uint16_t DealVaule16[16];

uint16_t ModuleOffon;
uint16_t ModuleAlgor;
uint8_t MidiTunerState;

#define IR_DATA_SIZE 14
#define IR_PACK_SIZE (((float)((8+1024)*4/IR_DATA_SIZE*IR_DATA_SIZE) > (float)((8+1024)*4))?\
					 (uint32_t)((8+1024)*4/IR_DATA_SIZE)+1:\
					 (uint32_t)((8+1024)*4/IR_DATA_SIZE))
#define IR_FILENUM_ADDR 0
#define IR_PACK_ADDR    1
#define IR_DATA_ADDR    3
#define IR_CRC_ADDR     (3 + (IR_DATA_SIZE * 2))

#define CLONE_DATA_SIZE 14
#define CLONE_PACK_SIZE (((float)((8+2048)*4/CLONE_DATA_SIZE*CLONE_DATA_SIZE) > (float)((8+2048)*4))?\
					 											(uint32_t)((8+2048)*4/CLONE_DATA_SIZE)+1:\
                                                                (uint32_t)((8+2048)*4/CLONE_DATA_SIZE))
#define CLONE_FILENUM_ADDR 0
#define CLONE_PACK_ADDR    1
#define CLONE_DATA_ADDR    3
#define CLONE_CRC_ADDR     (3 + (CLONE_DATA_SIZE * 2))

uint16_t PresentDataSize=0,PresentPackNum = 0,PresentCurentNum = 0,TransSize = 0;

uint8_t FS_FUNC_PC_MCU[FS_MAX_FUN] =
{
	FS_None		,
	FS_PATCH1	,
	FS_PATCH2	,
	FS_PATCH3	,
	FS_PATCH_DEC,
	FS_PATCH_INC,
	FS_BANK_DEC	,
	FS_BANK_INC	,
	FS_Tuner_OFFON,
	FS_LOOP_OFFON	,
	FS_DRUM_OFFON	,

	FS_FX1_ONOFF,
	FS_FX2_ONOFF,
	FS_AMP_ONOFF,
	FS_NR_ONOFF,
	FS_CAB_ONOFF,
	FS_EQ_ONOFF,
	FS_FX3_ONOFF,
	FS_DLY_ONOFF,
	FS_RVB_ONOFF,
	FS_CTRL_TAP,
};

uint8_t KNOB_FUNC_PC_MCU[12] =
{
	0xFF,
	13	,
	12	,
	FX1_ALGOR_NUM		,
	FX2_DRV_ALGOR_NUM	,
	AMP_ALGOR_NUM		,
	NR_ALGOR_NUM		,
	IR_CAB_ALGOR_NUM	,
	EQ_ALGOR_NUM		,
	FX3_MOD_ALGOR_NUM	,
	DLY_ALGOR_NUM		,
	REVB_ALGOR_NUM,
};

uint8_t EXP_TARGET_PC_MCU[10] =
{
	0xFF,
	FX1_ALGOR_NUM		,
	FX2_DRV_ALGOR_NUM	,
	AMP_ALGOR_NUM		,
	NR_ALGOR_NUM		,
	IR_CAB_ALGOR_NUM	,
	EQ_ALGOR_NUM		,
	FX3_MOD_ALGOR_NUM	,
	DLY_ALGOR_NUM		,
	REVB_ALGOR_NUM		,
};

#define LARGEBUFFLEN (17*1024)
#define BOOTDATALEN  (4*1024)

uint8_t SendDataBuff[CACHE_SIZE];

uint32_t MidiIRDataBuff_t[LARGEBUFFLEN>>2];
#define MidiIRPatchDataBuff ((uint8_t *)MidiIRDataBuff_t)
uint32_t MidiCmdDataBuff[128];
#define MidiDataBuff ((uint8_t *)MidiCmdDataBuff)

MidiCmd_t  MidiCmdRequest;
uint8_t MidiSync = 0;
Password_t Password;

void MidiGetEXP(uint8_t exp,uint8_t addr)
{
	uint8_t type,num,data;
	type = addr%3;
	num = addr/3;

	GetEXPAlgorControlPara ( exp, 
							 EXP_CONTROL_TYPE_ALGOR_PARA,
							 ExpMin, 
							 ExpMax, 
							 ExpCurve);

	if(type == 0)
	{
		data = ExpMin[num];
	}
	else if(type == 1)
	{
		data = ExpMax[num];
	}
	else if(type == 2)
	{
		data = ExpCurve[num];
	}

	SendDataBuff[0] = data;
	SysExRequestSend(addr,SendDataBuff,1);
}

void DecodeToSysEx(uint8_t *inData, uint32_t length)
{
    for(uint32_t i = 0; i < length; i+=2)
    {
      inData[i/2] = (inData[i]) << 4 | inData[i+1];
    }
}

void ArrayPack8(uint8_t *buff,uint8_t data)
{
	buff[0] = (data>>4)&0x0f;
	buff[1] = data&0x0f;
}

uint8_t ArrayMerge8(uint8_t *buff,uint16_t addr)
{
	uint8_t data;
	data = ((buff[addr]<<4)&0xf0)|buff[addr+1];

	return data;
}

void ArrayPack16(uint8_t *buff,uint16_t data)
{
	buff[0] = (data>>12)&0x0f;
	buff[1] = (data>>8) &0x0f;
	buff[2] = (data>>4) &0x0f;
	buff[3] = data&0x0f;
}

uint16_t ArrayMerge16(uint8_t *buff,uint16_t addr)
{
	uint16_t data;
	data =  ((buff[addr]<<12) &0xf000)	|
			((buff[addr+1]<<8)&0x0f00)	|
			((buff[addr+2]<<4)&0x00f0)	|
			((buff[addr+3]<<0)&0xf00f);

	return data;
}

void ArrayPack32(uint8_t *buff,uint16_t data)
{
	buff[0] = (data>>28)&0x0f;
	buff[1] = (data>>24)&0x0f;
	buff[2] = (data>>20)&0x0f;
	buff[3] = (data>>16)&0x0f;
	buff[4] = (data>>12)&0x0f;
	buff[5] = (data>>8) &0x0f;
	buff[6] = (data>>4) &0x0f;
	buff[7] = (data>>0) &0x0f;
}

uint32_t ArrayMerge32(uint8_t *buff,uint16_t addr)
{
	uint32_t data;
	data =  ((buff[addr]<<28)  &0xf0000000)	|
			((buff[addr+1]<<24)&0x0f000000)	|
			((buff[addr+2]<<20)&0x00f00000)	|
			((buff[addr+3]<<16)&0x000f0000)	|
			((buff[addr+4]<<12)&0x0000f000)	|
			((buff[addr+5]<<8) &0x00000f00)	|
			((buff[addr+6]<<4) &0x000000f0)	|
			((buff[addr+7]<<0) &0x0000f00f);

	return data;
}

void ArrayPack128(uint8_t *buff,uint16_t data)
{
	buff[0] = ((data/128)>>4)&0x0f;
	buff[1] = (data/128)&0x0f;
	buff[2] = ((data%128)>>4)&0x0f;
	buff[3] = (data)&0x0f;
}

uint16_t ArrayMerge128(uint8_t *buff,uint16_t addr)
{
	uint16_t data1,data2,data;

	data1 = (buff[addr]<<4) | buff[addr+1];
	data2 = (buff[addr+2]<<4) | buff[addr+3];
	data  = data1*128 + data2;

	return data;
}

#define CHECK_DATA 0
#if CHECK_DATA
uint16_t junCount=0,junAddr = 0;
#endif
void MidiSavePresent(uint8_t patch)
{
#if CHECK_DATA
	ReadParaSet(patch,
				0, 
				&SysexPresetPara);

	for(uint8_t i=0;i<NAME_SIZE;i++)
	{
		if(SysexPresetPara.PresetName[i] != HardwareParamter.PresetPara.PresetName[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	if(SysexPresetPara.PatchVol != HardwareParamter.PresetPara.PatchVol)
	{
		junCount++;
	}

	for(uint8_t i=0;i<ALGOR_TYPE_NUM;i++)
	{
		if(SysexPresetPara.AlgorProcessSequence[i] != HardwareParamter.PresetPara.AlgorProcessSequence[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<ALGOR_TYPE_NUM;i++)
	{
		if(SysexPresetPara.LoadAlgorNum[i] != HardwareParamter.PresetPara.LoadAlgorNum[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<ALGOR_TYPE_NUM;i++)
	{
		for(uint8_t j=0;j<ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.AlgorPresetPara[i][j] != HardwareParamter.PresetPara.AlgorPresetPara[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<ALGOR_TYPE_NUM;i++)
	{
		if(SysexPresetPara.AlgorOFFON[i] != HardwareParamter.PresetPara.AlgorOFFON[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		if(SysexPresetPara.EXPTarget[i] != HardwareParamter.PresetPara.EXPTarget[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorMode[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorMode[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorEffect[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorEffect[i][j])
			{
				junAddr = i;
				junAddr = j;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorEffectParaNum[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorEffectParaNum[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		if(SysexPresetPara.EXPTargetVolMin[i] != HardwareParamter.PresetPara.EXPTargetVolMin[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		if(SysexPresetPara.EXPTargetVolMax[i] != HardwareParamter.PresetPara.EXPTargetVolMax[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		if(SysexPresetPara.EXPTargetVolCurve[i] != HardwareParamter.PresetPara.EXPTargetVolCurve[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorMin[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorMin[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorMax[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorMax[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		for(uint8_t j=0;j<EXP_CONTROL_ALGOR_PARA_NUM;j++)
		{
			if(SysexPresetPara.EXPTargetAlgorCurve[i][j] != HardwareParamter.PresetPara.EXPTargetAlgorCurve[i][j])
			{
				junAddr = i;
				junCount++;
			}
		}
	}

	if(SysexPresetPara.CTRL_TAP_Flag != HardwareParamter.PresetPara.CTRL_TAP_Flag)
	{
		junCount++;
	}

	if(SysexPresetPara.CTRL_Fun != HardwareParamter.PresetPara.CTRL_Fun)
	{
		junCount++;
	}

	if(SysexPresetPara.CTRL_LED != HardwareParamter.PresetPara.CTRL_LED)
	{
		junCount++;
	}

	for(uint8_t i=0;i<ALGOR_TYPE_NUM;i++)
	{
		if(SysexPresetPara.CTRLFunModel[i] != HardwareParamter.PresetPara.CTRLFunModel[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	if(SysexPresetPara.TepTempoTime != HardwareParamter.PresetPara.TepTempoTime)
	{
		junCount++;
	}

	for(uint8_t i=0;i<QAKnob_NUM;i++)
	{
		if(SysexPresetPara.QuickAccessKnobTargetMode[i] != HardwareParamter.PresetPara.QuickAccessKnobTargetMode[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<QAKnob_NUM;i++)
	{
		if(SysexPresetPara.QuickAccessKnobTargetEffect[i] != HardwareParamter.PresetPara.QuickAccessKnobTargetEffect[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	for(uint8_t i=0;i<QAKnob_NUM;i++)
	{
		if(SysexPresetPara.QuickAccessKnobTargetAlgorParaNum[i] != HardwareParamter.PresetPara.QuickAccessKnobTargetAlgorParaNum[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	if(SysexPresetPara.FileNum != HardwareParamter.PresetPara.FileNum)
	{
		junCount++;
	}

	if(SysexPresetPara.CTRL_LED != HardwareParamter.PresetPara.CTRL_LED)
	{
		junCount++;
	}

	for(uint8_t i=0;i<EXP_NUM;i++)
	{
		if(SysexPresetPara.EXPTarget[i] != HardwareParamter.PresetPara.EXPTarget[i])
		{
			junAddr = i;
			junCount++;
		}
	}

	if(SysexPresetPara.crc != HardwareParamter.PresetPara.crc)
	{
		junCount++;
	}
#else
	SavePara(patch);
#endif
}

void MIDICtrlOnoff(uint16_t onoff)
{
	GetCTRLMode(DealVaule16);
	for(int i=0;i<MAX_ALGOR_NUM;i++)
	{
		if(i>=FX1_ALGOR_NUM && i<=REVB_ALGOR_NUM)
		{
			GetAlgor(i, Algor, Offon);
			if(DealVaule16[i] == 1)
				AlgorOFFON(i,  Algor[0],  onoff);
		}
	}
	SetCTRL_ModeLED(onoff);
}

void MidiCTRLTarget(uint8_t moudle,uint8_t onoff)
{
	GetCTRLMode(DealVaule16);
	DealVaule16[moudle] = onoff;
	SetCTRLMode(DealVaule16);
}

void MidiSetTempo(uint8_t bpm)
{
	if(bpm > 250)	bpm = 250;
	if(bpm < 40)	bpm = 40;
	DealVaule16[0] = (uint16_t)((float)(60000.f/bpm)+0.5f);
	SetTapTemmpoVal(DealVaule16[0]);
}

void MidiSetCtrlFunc(uint8_t func)
{
	SetCTRL_Fun(func);
}

void MidiSetKnob(uint8_t knob,uint8_t moudule,uint16_t effect,uint8_t para)
{
	if(moudule >= 3)
	{
		AlgorEncodeToNumber(KNOB_FUNC_PC_MCU[moudule], Algor, effect);

		GetAlgor(KNOB_FUNC_PC_MCU[moudule], Algor, Offon);

		if(Algor[0] != Algor[0])
			return;
	}
	SetKnobControl(  knob, 
					 KNOB_FUNC_PC_MCU[moudule], 
					 Algor[0], 
					 para);
}

void MidiExpOnOff(uint8_t onoff)
{
	if(onoff > 1) onoff = 1;
	SetEXPControlTarget(0, onoff);
}

void MidiSetEXPTarget(uint8_t exp,uint8_t addr,uint8_t moudule,uint16_t effect,uint8_t para)
{
	GetEXPControlAlgorTarget(	exp, 
								Paratype, 
								Effect, 
								ParaNum);

	DealVaule16[0] = addr/3;

	Paratype[DealVaule16[0]] = EXP_TARGET_PC_MCU[moudule];
	if(Paratype[DealVaule16[0]] != 0xff)
	{
		Effect[DealVaule16[0]] = effect;
		AlgorEncodeToNumber(Paratype[DealVaule16[0]], Algor, Effect[DealVaule16[0]]);
		Effect[DealVaule16[0]] = Algor[0];
		ParaNum[DealVaule16[0]] = para;
	}

	SetEXPControlAlgorTarget( 	exp, 
								Paratype, 
								Effect, 
								ParaNum);
}

void MidiSetEXPVolume(uint8_t addr,uint8_t vol)
{
	GetEXPAlgorControlPara ( 0, 
							 EXP_CONTROL_TYPE_VOL,
							 ExpMin, 
							 ExpMax, 
							 ExpCurve);

	if(addr == 0)
	{
		ExpMin[0] = vol;
	}
	else if(addr == 1)
	{
		ExpMax[0] = vol;
	}
	else if(addr == 2)
	{
		ExpCurve[0] = vol;
	}

	SetEXPAlgorControlPara(	0, 
							EXP_CONTROL_TYPE_VOL, 
							ExpMin, 
							ExpMax, 
							ExpCurve);
}

void MidiSetEXPPara(uint8_t exp,uint8_t addr,uint8_t data)
{
	uint8_t type,num;
	type = addr%3;
	num = addr/3;

	GetEXPAlgorControlPara (exp, 
							EXP_CONTROL_TYPE_ALGOR_PARA,
							ExpMin, 
							ExpMax, 
							ExpCurve);

	if(type == 0)
	{
		ExpMin[num] = data;
	}
	else if(type == 1)
	{
		ExpMax[num] = data;
	}
	else if(type == 2)
	{
		ExpCurve[num] = data;
	}

	SetEXPAlgorControlPara(	exp, 
							EXP_CONTROL_TYPE_ALGOR_PARA, 
							ExpMin, 
							ExpMax, 
							ExpCurve);
}

void MidiSetAlgorPara(uint8_t moudule,uint16_t effect,uint8_t parameters ,uint16_t data)
{
	uint16_t syncFlag[6]={0},returnVal;
	uint16_t vaule,maxVaule;
	uint8_t flag = 0;

	AlgorType = moudule;
	AlgorEncode[0] = effect;

	AlgorEncodeToNumber(AlgorType,Algor,AlgorEncode[0]);

	returnVal = JudgeSyncProc(AlgorType, Algor[0], syncFlag);

	if(returnVal!=0)
	{
		if(parameters == syncFlag[1])
		{
			GetPara(AlgorType, Algor[0], syncFlag[0], Parameters);
			if(Parameters[0])
			{
				maxVaule = syncFlag[2];
				vaule = data;
				vaule = vaule*10/maxVaule;
				SetPara(AlgorType,
						Algor[0], 
						parameters, 
						vaule);

				flag = 1;
			}
		}
		else if(parameters == syncFlag[4] && returnVal == 2)
		{
			GetPara(AlgorType, Algor[0], syncFlag[3], Parameters);
			if(Parameters[0])
			{
				maxVaule = syncFlag[5];
				vaule = data;
				vaule = vaule*10/maxVaule;
				SetPara(AlgorType,
						Algor[0], 
						parameters, 
						vaule);

				flag = 1;
			}
		}
	}

	if(!flag)
	{
		SetPara(AlgorType,
				Algor[0], 
				parameters, 
				data);
	}
}

void MidiSetAlgoreType(uint8_t moudule,uint16_t effect)
{
	uint16_t oldAlgor[1];
	AlgorType = moudule;
	AlgorEncode[0] = effect;

	AlgorEncodeToNumber(AlgorType,Algor,AlgorEncode[0]);

	GetAlgor(AlgorType, oldAlgor, Offon);
	SetAlgor(AlgorType, Algor[0], Offon[0]);
}

void MidiSetVolume(uint8_t vol)
{
	if(vol >=99) vol = 99;
	SetPatchVol(vol*255/99);
}

void MidiSetModuleONOFF(uint8_t moudule,uint16_t onoff)
{
	AlgorType = moudule&0x0f;
	GetAlgor(AlgorType, Algor, Offon);
	AlgorOFFON(AlgorType, Algor[0], onoff);
}

void MidiTempo(void)
{
	uint16_t ctrlFun[1];
	uint32_t tick;
	uint16_t tempoTime;
	uint16_t bpmVal;
	static uint32_t temiTickCun=0, temiTick=0;

	GetCTRL_Fun(ctrlFun);
	if(ctrlFun[0] != 1)
	{
		SetCTRL_TAP_Fun(1);
	}

	tick = GetSysTime();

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
			tempoTime = 1500;
		else if((tick - temiTick)<240)
			tempoTime = 240;
		else
			tempoTime = (tick - temiTick);

		SetTapTemmpoVal(tempoTime);

		bpmVal = (uint16_t)((float)(60000.f/tempoTime)+0.5f);
		if(bpmVal>250)
			bpmVal = 250;
		if(bpmVal<40)
			bpmVal = 40;

		SetDrumBpmVal(bpmVal);

		temiTick = tick;
	}
}

void PatchChange(uint8_t mode,uint8_t direction)
{
	uint8_t step = 0,patch;

	patch = GetBankNum();
	step = 1 + ((mode/2)*2);

	if(direction == UPWARD)
	{
		patch = ((patch + step) > SYS_BANK_NUM_MAX)?
				0:
				patch + step;
	}
	else if(direction == DOWNWARD)
	{
		patch = (patch < step)?
				SYS_BANK_NUM_MAX:
				(patch - step);
	}

	ReadParaSet(patch, 
				1, 
				(PresetPara_t*)&HardwareParamter.PresetPara);
}

void BankPreChange(uint8_t direction)
{
	uint16_t bankPreSele[1];
	uint16_t preBankVal[1];
	uint8_t step = 0,patch;

	if(GetState() == NORMAL_WORKING_STATE)
	{
		GetPreBankVal(preBankVal);
		patch = preBankVal[0];
		step = 3;

		if(direction == UPWARD)
		{
			patch = ((patch + step) > SYS_BANK_NUM_MAX)?
					0:
					patch + step;
		}
		else if(direction == DOWNWARD)
		{
			patch = (patch < step)?
					SYS_BANK_NUM_MAX:
					(patch - step);
		}

		GetBankPreSeleFlag(bankPreSele);
		if(bankPreSele[0] == 0)
		{
			SetBankPreSeleFlag(1);
		}

		SetPreBankVal(patch);
	}
}

void CCRequestSend(uint8_t type,uint8_t data)
{
	if(MidiSync)
	{
		MidiCmdRequest.MidiCmdLen = 3;
		GetUSBMIDI_CH(DealVaule16);

		MidiDataBuff[0] = 0xb0 | (DealVaule16[0]);
		MidiDataBuff[1] = type;
		MidiDataBuff[2] = data;

		MidiCmdRequest.MidiCmdData_p = (uint8_t *)MidiDataBuff;
		MIDI_DrivesToHost(MidiCmdRequest);
	}
}

void MidiHeartbeat(void)
{
	MidiCmdRequest.MidiCmdLen = 4;

	MidiDataBuff[0] = 0xf0;
	MidiDataBuff[1] = 0x0f;
	MidiDataBuff[2] = 0x0e;
	MidiDataBuff[3] = 0xf7;

	MidiCmdRequest.MidiCmdData_p = (uint8_t *)MidiDataBuff;
	MIDI_DrivesToHost(MidiCmdRequest);
}

void SysExRequestSend(uint32_t addr,uint8_t *data,uint16_t len)
{
	MidiCmdRequest.MidiCmdLen	= 14 + len;

	MidiDataBuff[INFO_STATE]	= 0xf0;
	MidiDataBuff[SYSEX_ID]		= 0x21;
	MidiDataBuff[SYSEX_ID+1]	= 0x25;
	MidiDataBuff[DEVID]			= 0x7f;
	MidiDataBuff[PRODUCT_ID]	= 0x4d;
	MidiDataBuff[PRODUCT_ID+1]	= 0x50;
	MidiDataBuff[PRODUCT_ID+2]	= 0x2d;
	#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
	MidiDataBuff[PRODUCT_ID+3] = 0x32;
	#endif
	MidiDataBuff[COMMAND_ID]	= 0x12;

	MidiDataBuff[ADDR_MSB]		= addr>>24&0xff;
	MidiDataBuff[ADDR_MSB+1]	= addr>>16&0xff;
	MidiDataBuff[ADDR_MSB+2]	= addr>>8&0xff;
	MidiDataBuff[ADDR_MSB+3]	= addr&0xff;

	if(MidiCmdRequest.MidiCmdLen < sizeof(SendDataBuff))
	{
		uint16_t i;
		for(i = 0;i< len;i++)
		{
			MidiDataBuff[DATA_MSB+i] = data[i];
		}
	}

	MidiDataBuff[MidiCmdRequest.MidiCmdLen-1] = 0xf7;
	MidiCmdRequest.MidiCmdData_p = (uint8_t *)MidiDataBuff;
	MIDI_DrivesToHost(MidiCmdRequest);
}

unsigned char VersionVal[2];

void VersionsToVal(void)	
{
	uint8_t *versions;

	versions = GetVersions();

	int value = 0,j;
	for(uint8_t i=0;i<2;i++)
	{
		versions++;
		value = 0;
		j=3;
		while ((*versions != '.')&&j)
		{
			j--;
			if ((*versions >= '0') && (*versions <= '9'))
			{
				value = value * 10 + *versions - '0';
			}
			versions++;
		}
		VersionVal[i] = value;
	}
}

void UploadGlobalData(uint8_t buff[])
{
	uint8_t temp;
	uint16_t dataLen;
	uint8_t crc;

	GetTunerRefFre(DealVaule16);
	DealVaule16[0] = DealVaule16[0] - 435;
	ArrayPack8(&buff[GlobalAddrTunerRefPitch*2],DealVaule16[0]);

	GetTunerONOFF(DealVaule8);
	ArrayPack8(&buff[GlobalAddrTunerTurnModel*2],DealVaule8[0]);

	GetDrumONOFF(DealVaule8);
	ArrayPack8(&buff[GlobalAddrDrumPlayState*2],DealVaule8[0]);

	GetDrumType(DealVaule16);
	ArrayPack8(&buff[GlobalAddrDrumStyle*2],DealVaule16[0]);

	GetDrumVol(DealVaule16);
	DealVaule16[0] = DealVaule16[0]*99/255;
	ArrayPack8(&buff[GlobalAddrDrumVol*2],DealVaule16[0]);

	VersionsToVal();

	ArrayPack8(&buff[GlobalAddrFirmwareVersion*2+0],0);
	ArrayPack8(&buff[GlobalAddrFirmwareVersion*2+2],VersionVal[0]);
	ArrayPack8(&buff[GlobalAddrFirmwareVersion*2+4],VersionVal[1]);
	ArrayPack8(&buff[GlobalAddrFirmwareVersion*2+6],0);

	GetInputGain(DealVaule16);
	ArrayPack8(&buff[GlobalAddrInput*2],DealVaule16[0]);

	GetUnbalOutputGain(DealVaule16);
	ArrayPack8(&buff[GlobalAddrUnbalOutPut*2],DealVaule16[0]);

	GetBalOutputGain(DealVaule16);
	ArrayPack8(&buff[GlobalAddrBalOutPut*2],DealVaule16[0]);

	GetUnbalOutputCABState(DealVaule16);
	ArrayPack8(&buff[GlobalAddrUnbalOutModel*2],DealVaule16[0]);

	GetDrumBpmVal(DealVaule16);
	ArrayPack16(&buff[GlobalAddrDrumTempo*2],DealVaule16[0]);

	for(uint8_t i=0;i<11;i++)
	{
		GetFS_Fun(i, DealVaule16);
		DealVaule16[1] = FS_FUNC_PC_MCU[DealVaule16[0]];

		for(temp = 0;temp < FS_MAX_FUN;temp++)
		{
			if(FS_FUNC_PC_MCU[temp] == DealVaule16[0])
			{
				DealVaule16[1] = temp;
				temp = FS_MAX_FUN; 
			}
		}
		ArrayPack8(&buff[(GlobalAddrFS1Tap + i)*2],DealVaule16[1]);		
	}

	ArrayPack8(&buff[GlobalAddrBufferSize*2],0);	

	GetLCDBacklight(DealVaule16);
	ArrayPack8(&buff[GlobalAddrBrightness*2],DealVaule16[0]);		

	GetLCDContrast(DealVaule16);
	ArrayPack8(&buff[GlobalAddrContrast*2],DealVaule16[0]);	

	GetUSBMIDI_CH(DealVaule16);
	ArrayPack8(&buff[GlobalAddrMidiChannel*2],DealVaule16[0]);	

	ArrayPack8(&buff[GlobalAddrCabState*2],0);	

	GetUSBAudioRecSelect(0, DealVaule16);
	ArrayPack8(&buff[GlobalAddrUSBAudioL*2],DealVaule16[0]);

	GetUSBAudioRecSelect(1, DealVaule16);
	ArrayPack8(&buff[GlobalAddrUSBAudioR*2],DealVaule16[0]);

	ArrayPack8(&buff[GlobalAddrNocab*2],0);

	GetNoCAB_Isolate(DealVaule16);
	ArrayPack16(&buff[GlobalAddrCABIsolate*2],DealVaule16[0]);

	GetBankPreSeleFlag(DealVaule16);
	ArrayPack8(&buff[GlobalAddrBankPreSeleFlag*2],DealVaule16[0]);

	GetEXP2ConnectType(DealVaule16);
	ArrayPack8(&buff[GlobalAddrEXP2ConnectType*2],DealVaule16[0]);

	for(uint8_t i=0;i<5;i++)
	{
		GetFS_Fun(11+i, DealVaule16);
		ArrayPack8(&buff[(GlobalAddrExternalFSLClick + i)*2],DealVaule16[0]);		
	}

	GetUSB_INGain(DealVaule16);
	ArrayPack8(&buff[GlobalAddrUSBInputGain*2],DealVaule16[0]);

	GetDreamLoopSync(DealVaule16);
	ArrayPack8(&buff[GlobalAddrDreamLoopSync*2],DealVaule16[0]);

	GetNameNumSel(DealVaule16);
	ArrayPack8(&buff[GlobalAddrNameNumSel*2],DealVaule16[0]);

	GetUSBOut_Gain(DealVaule16);
	ArrayPack8(&buff[GlobalAddrUSB_OUT_Gain*2],DealVaule16[0]);

	GetSkin(DealVaule16);
	ArrayPack8(&buff[GlobalSkinType*2],DealVaule16[0]);

	Getlanguagetype(DealVaule16);
	ArrayPack8(&buff[GlobalLanguageType*2],DealVaule16[0]);

	for(uint8_t i=0;i<4;i++)
	{
		GetLooperFS_Fun(i, DealVaule16);
		ArrayPack8(&buff[(GlobalLooperFS1+i)*2],DealVaule16[0]);
	}

	GetBpmSync(DealVaule16);
	ArrayPack8(&buff[GlobalBpmSync*2],DealVaule16[0]);

	DealVaule16[0] = GetEQOnOff();
	ArrayPack8(&buff[GlobalEqOnoff*2],DealVaule16[0]);

	DealVaule16[0] = GetGlobalEQPara(0);
	ArrayPack16(&buff[GlobalEqPara1*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(1);
	ArrayPack16(&buff[GlobalEqPara2*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(2);
	ArrayPack16(&buff[GlobalEqPara3*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(3);
	ArrayPack16(&buff[GlobalEqPara4*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(4);
	ArrayPack16(&buff[GlobalEqPara5*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(5);
	ArrayPack16(&buff[GlobalEqPara6*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(6);
	ArrayPack16(&buff[GlobalEqPara7*2],DealVaule16[0]);
	DealVaule16[0] = GetGlobalEQPara(7);
	ArrayPack16(&buff[GlobalEqPara8*2],DealVaule16[0]);

	for(uint8_t i=0;i<(GlobalAddrSize - GlobalAddrReserveData);i++)
	{
		ArrayPack8(&buff[((GlobalAddrReserveData*2)+(i*2))],0);
	}

	dataLen = GlobalAddrSize*2;
	crc = 0;

	for(uint16_t i=0;i < dataLen;i++)
	{
		crc += buff[i];
	}
	buff[dataLen] = (crc>>4)&0x0f;
	buff[dataLen+1] = (crc&0x0f);
}

uint32_t Upload_Preset_Data(uint8_t bank,uint8_t patch,uint8_t *buff,PresetPara_t *presetPara)
{
	uint16_t dataLen;
	uint8_t crc;
	uint16_t i,j;

	ArrayPack8(&buff[PresentAddrBank*2],bank);

	ArrayPack8(&buff[PresentAddrPatch*2],patch);

	DealVaule8[0] = CheckUserPatch(patch);
	ArrayPack8(&buff[PresentAddrDeleteState*2],DealVaule8[0]);

	DealVaule16[0] = (uint16_t)((float)presetPara->PatchVol*99/255+0.5f);
	ArrayPack8(&buff[PresentAddrVolume*2],DealVaule16[0]);

	DealVaule16[0] = (uint16_t)(presetPara->volPosition);
	ArrayPack8(&buff[PresetVolPalPosition*2],DealVaule16[0]);

	for(i = 0;i < NAME_SIZE;i++)
	{
		ArrayPack8(&buff[PresentAddrPresetName*2 + i*2],presetPara->PresetName[i]);
		if(presetPara->PresetName[i] == '\0')
		{
			for(;i < NAME_SIZE;i++)
			{
				ArrayPack8(&buff[PresentAddrPresetName*2 + i*2],0x00);
			}
		}
	}

	ArrayPack8(&buff[PresentAddrCtrlState*2],0);

	ArrayPack8(&buff[PresentAddrExp1State*2],0x00);

	for(i = 0;i< 9;i++)
	{
		ArrayPack8(&buff[(PresentAddrCtrlFX1+i)*2],presetPara->CTRLFunModel[i]);
	}

	if(presetPara->CTRL_Fun > 2)
		presetPara->CTRL_Fun = 0;
	ArrayPack8(&buff[PresentAddrCtrlFun*2],presetPara->CTRL_Fun);

	ArrayPack8(&buff[PresentAddrExp1VolumnMin*2],presetPara->EXPTargetVolMin[0]);

	ArrayPack8(&buff[PresentAddrExp1VolumnMax*2],presetPara->EXPTargetVolMax[0]);

	ArrayPack8(&buff[PresentAddrExp1VolumnCurve*2],presetPara->EXPTargetVolCurve[0]);

	for(j=0;j<2;j++)
	{
		for(i = 0;i< 4;i++)
		{
			if(	presetPara->EXPTargetAlgorEffect       	[j][i] >=255)
				presetPara->EXPTargetAlgorEffect     	[j][i] = 0;
			if(	presetPara->EXPTargetAlgorEffectParaNum	[j][i] >=255)
				presetPara->EXPTargetAlgorEffectParaNum	[j][i] = 0;
			if(	presetPara->EXPTargetAlgorMin          	[j][i] >=255)
				presetPara->EXPTargetAlgorMin          	[j][i] = 0;
			if(	presetPara->EXPTargetAlgorMax          	[j][i] >=255)
				presetPara->EXPTargetAlgorMax          	[j][i] = 0;
			if(	presetPara->EXPTargetAlgorCurve        	[j][i] >=255)
				presetPara->EXPTargetAlgorCurve        	[j][i] = 0;

			if(presetPara->EXPTargetAlgorMode         	[j][i] >=255)
			{                                            
				 presetPara->EXPTargetAlgorMode         [j][i] = 0;
			}
			else
			{
				AlgorNumberToEncode(presetPara->EXPTargetAlgorMode[j][i], presetPara->EXPTargetAlgorEffect[j][i], AlgorEncode);
				presetPara->EXPTargetAlgorMode         [j][i] += 1;
			}	

			ArrayPack8 (&buff[(PresentAddr1ExpModule+((i+(j*4))*7))*2]	,presetPara->EXPTargetAlgorMode[j][i]);
			ArrayPack16(&buff[(PresentAddr1ExpEffect+((i+(j*4))*7))*2]	,AlgorEncode[0]);
			ArrayPack8 (&buff[(PresentAddr1ExpParam+((i+(j*4))*7))*2]	,presetPara->EXPTargetAlgorEffectParaNum[j][i]);
			ArrayPack8 (&buff[(PresentAddr1ExpMin+((i+(j*4))*7))*2]		,presetPara->EXPTargetAlgorMin[j][i]);
			ArrayPack8 (&buff[(PresentAddr1ExpMax+((i+(j*4))*7))*2]		,presetPara->EXPTargetAlgorMax[j][i]);
			ArrayPack8 (&buff[(PresentAddr1ExpCurve+((i+(j*4))*7))*2]	,presetPara->EXPTargetAlgorCurve[j][i]);
		}
	}

	for(j=0;j<9;j++)
	{
		uint32_t paraNum;
		uint16_t syncFlag[6]={0},returnVal,flag;
		uint16_t vaule,maxVaule;

		ArrayPack8(&buff[PresentAddr1ModuleState*2 + (66*j)],presetPara->AlgorOFFON[j]);
		AlgorNumberToEncode(j, presetPara->LoadAlgorNum[j], AlgorEncode);
		ArrayPack16(&buff[PresentAddr1Effect*2 + (66*j)],AlgorEncode[0]);

		for(i=0;i<ALGOR_PARA_NUM;i++)
		{
			ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4],0);
		}

		paraNum = GetPareNum(j, presetPara->LoadAlgorNum[j]);
		for(i=0;i<paraNum;i++)
		{
			flag = 0;
			returnVal = JudgeSyncProc(j, presetPara->LoadAlgorNum[j], syncFlag);

			if(returnVal!=0)
			{
				if(i == syncFlag[1])
				{
					if(presetPara->AlgorPresetPara[j][syncFlag[0]])
					{
						maxVaule = syncFlag[2];
						vaule = presetPara->AlgorPresetPara[j][i];
						vaule = vaule*maxVaule/10;

						ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4 + 0],vaule);

						flag = 1;
					}
				}
				else if(i == syncFlag[4] && returnVal == 2)
				{
					if(presetPara->AlgorPresetPara[j][syncFlag[3]])
					{
						maxVaule = syncFlag[5];
						vaule = presetPara->AlgorPresetPara[j][i];
						vaule = vaule*maxVaule/10;

						ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4 + 0],vaule);

						flag = 1;
					}
				}
			}

			if(!flag)
			{	
				vaule = presetPara->AlgorPresetPara[j][i];
				ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4 + 0],vaule);
			}
		}
	}

	uint32_t bpmVal;
	bpmVal =(uint16_t)((float)(60000.f/presetPara->TepTempoTime)+0.5f);
	if(bpmVal > 250)	bpmVal = 250;
	if(bpmVal < 40)		bpmVal = 40;
	ArrayPack32(&buff[(PresentAddrTempoTime*2)+0],bpmVal);

	for(i=0;i<3;i++)
	{
		DealVaule16[0] = presetPara->QuickAccessKnobTargetMode[i];
		DealVaule16[1] = presetPara->QuickAccessKnobTargetEffect[i];
		DealVaule16[2] = presetPara->QuickAccessKnobTargetAlgorParaNum[i];

		if(DealVaule16[1] == 0xff)	DealVaule16[1] = 0;
		if(DealVaule16[2] == 0xff)  DealVaule16[2] = 0;
		AlgorEncode[0] = 0;

		for(j=0;j<12;j++)
		{
			if(DealVaule16[0] == KNOB_FUNC_PC_MCU[j])
			{
				if(KNOB_FUNC_PC_MCU[j] < 9)
					AlgorNumberToEncode(DealVaule16[0], DealVaule16[1], AlgorEncode);
				DealVaule16[0] = j;
				j=12;
			}
		}

		ArrayPack8	(&buff[(PresentAddrModuleID1 + (i*4))*2],DealVaule16[0]);
		ArrayPack16	(&buff[(PresentAddrEffectID1 + (i*4))*2],AlgorEncode[0]);
		ArrayPack8	(&buff[(PresentAddrParamID1  + (i*4))*2],DealVaule16[2]);
	}

	ArrayPack8(&buff[(PresetAddCtrlTapFlag*2)],presetPara->CTRL_TAP_Flag);

	for(i=0;i<9;i++)
	{
		ArrayPack16(&buff[((PresetAddAlgorSequence+(i*2))*2)],presetPara->AlgorProcessSequence[i]);
	}

	ArrayPack8(&buff[(PresetAddCtrlLED*2)],presetPara->CTRL_LED);

	ArrayPack8(&buff[PresetAddEXP0Target*2],presetPara->EXPTarget[0]);
	ArrayPack8(&buff[PresetAddEXP1Target*2],presetPara->EXPTarget[1]);

	for(i=0;i<29;i++)
	{
		ArrayPack8(&buff[((PresetAddReserveData*2)+(i*2))],0);
	}

	dataLen = PresetAddSize*2;
	crc = 0;

	for(i=0;i < dataLen;i++)
	{
		crc += buff[i];
	}

	buff[dataLen] = (crc>>4)&0x0f;
	buff[dataLen+1] = (crc&0x0f);

	PresentDataSize=dataLen+2;

	return (PresentDataSize);
}

uint32_t UploadUseData(uint8_t bank,uint8_t patch,uint8_t *buff)
{
	uint16_t dataLen;
	uint8_t crc;
	uint16_t i,j;

	ArrayPack8(&buff[(PresentAddrBank*2)],bank);

	ArrayPack8(&buff[(PresentAddrPatch*2)],patch);

	DealVaule8[0] = CheckUserPatch(patch);
	ArrayPack8(&buff[(PresentAddrDeleteState*2)],DealVaule8[0]);

	GetPatchVol(DealVaule16);
	DealVaule16[0] = (uint16_t)((float)DealVaule16[0]*99/255+0.5f);
	ArrayPack8(&buff[(PresentAddrVolume*2)],DealVaule16[0]);

	GetVolEXPPositon(DealVaule16);
	ArrayPack8(&buff[PresetVolPalPosition*2],DealVaule16[0]);

	BankNameStr = BankNameStr_t;
	BankNameStr = GetBankName((!bank*99)+patch);
	for(i = 0;i < NAME_SIZE;i++)
	{
		ArrayPack8(&buff[PresentAddrPresetName*2 + i*2],BankNameStr[i]);
		if(BankNameStr[i] == '\0')
		{
			for(;i < NAME_SIZE;i++)
			{
				ArrayPack8(&buff[PresentAddrPresetName*2 + i*2],0x00);
			}
		}
	}

	ArrayPack8(&buff[PresentAddrCtrlState*2],0);

	ArrayPack8(&buff[PresentAddrExp1State*2],0x00);

	GetCTRLMode(DealVaule16);
	for(i = 0;i< 9;i++)
	{
		ArrayPack8(&buff[(PresentAddrCtrlFX1+i)*2],DealVaule16[i]);
	}

	GetCTRL_Fun(DealVaule16);
	if(DealVaule16[0] > 2)
		DealVaule16[0] = 0;
	ArrayPack8(&buff[PresentAddrCtrlFun*2],DealVaule16[0]);

	GetEXPAlgorControlPara(	0, 
							EXP_CONTROL_TYPE_VOL,
							ExpMin, 
							ExpMax, 
							ExpCurve);
	ArrayPack8(&buff[PresentAddrExp1VolumnMin*2]	,ExpMin[0]);
	ArrayPack8(&buff[PresentAddrExp1VolumnMax*2]	,ExpMax[0]);
	ArrayPack8(&buff[PresentAddrExp1VolumnCurve*2]	,ExpCurve[0]);

	for(j=0;j<2;j++)
	{
		GetEXPControlAlgorTarget(j, 
							 ExpParatype, 
							 ExpEffect, 
							 ExpParaNum);

		GetEXPAlgorControlPara( j, 
								EXP_CONTROL_TYPE_ALGOR_PARA,
								ExpMin, 
								ExpMax, 
								ExpCurve);

		for(i = 0;i< 4;i++)
		{
			if(ExpEffect[i]	>=255)	ExpEffect[i] = 0;
			if(ExpParaNum[i]>=255)	ExpParaNum[i]= 0;
			if(ExpMin[i]	>=255)	ExpMin[i]	 = 0;
			if(ExpMax[i]	>=255)	ExpMax[i] 	 = 0;
			if(ExpCurve[i]	>=255)	ExpCurve[i]	 = 0;
			if(ExpParatype[i]>=255) 
			{
				ExpParatype[i] = 0;
			}
			else
			{
				AlgorNumberToEncode(ExpParatype[i], ExpEffect[i], AlgorEncode);
				ExpParatype[i] = ExpParatype[i] + 1;
			}

			ArrayPack8	(&buff[(PresentAddr1ExpModule+((i+(j*4))*7))*2]	,ExpParatype[i]);
			ArrayPack16	(&buff[(PresentAddr1ExpEffect+((i+(j*4))*7))*2]	,AlgorEncode[0]);
			ArrayPack8	(&buff[(PresentAddr1ExpParam+((i+(j*4))*7))*2]	,ExpParaNum[i]);
			ArrayPack8	(&buff[(PresentAddr1ExpMin+((i+(j*4))*7))*2]	,ExpMin[i]);
			ArrayPack8	(&buff[(PresentAddr1ExpMax+((i+(j*4))*7))*2]	,ExpMax[i]);
			ArrayPack8	(&buff[(PresentAddr1ExpCurve+((i+(j*4))*7))*2]	,ExpCurve[i]);
		}
	}

	for(j=0;j<DRUM_ALGOR_NUM;j++)
	{
		uint32_t paraNum;
		uint16_t syncFlag[6]={0},returnVal,flag;
		uint16_t vaule,maxVaule,syncPara[1];

		GetAlgor(j, Algor, Offon);

		ArrayPack8(&buff[PresentAddr1ModuleState*2 + (66*j)],Offon[0]);
		AlgorNumberToEncode(j, Algor[0], AlgorEncode);
		ArrayPack16(&buff[PresentAddr1Effect*2 + (66*j)],AlgorEncode[0]);

		for(i=0;i<ALGOR_PARA_NUM;i++)
		{
			ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4],0);
		}

		paraNum = GetPareNum(j, Algor[0]);
		for(i=0;i<paraNum;i++)
		{
			flag = 0;
			GetPara(j, Algor[0], i, Parameters);

			returnVal = JudgeSyncProc(j, Algor[0], syncFlag);

			if(returnVal!=0)
			{
				if(i == syncFlag[1])
				{
					GetPara(j, Algor[0], syncFlag[0], syncPara);
					if(syncPara[0])
					{
						maxVaule = syncFlag[2];
						vaule = Parameters[0];
						vaule = vaule*maxVaule/10;
						ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4],vaule);

						flag = 1;
					}
				}
				else if(i == syncFlag[4] && returnVal == 2)
				{
					GetPara(j, Algor[0], syncFlag[3], syncPara);
					if(syncPara[0])
					{
						maxVaule = syncFlag[5];
						vaule = Parameters[0];
						vaule = vaule*maxVaule/10;
						ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4],vaule);

						flag = 1;
					}
				}
			}

			if(!flag)
			{	
				vaule = Parameters[0];
				ArrayPack128(&buff[PresentAddr1Param*2 + (66*j) + i*4],vaule);
			}
		}
	}

	uint32_t bpmVal;
	GetTapTemmpoVal(DealVaule16);
	bpmVal = (uint16_t)((float)(60000.f/DealVaule16[0])+0.5f);
	if(bpmVal > 250) 	bpmVal = 250;
	if(bpmVal < 40) 	bpmVal = 40;
	ArrayPack32(&buff[(PresentAddrTempoTime*2)+0],bpmVal);

	for(i=0;i<3;i++)
	{
		GetKnobControl(	i, 
						Paratype, 
						Effect, 
						ParaNum);

		if(Effect[0] == 0xff)   Effect[0] = 0;
		if(ParaNum[0] == 0xff)  ParaNum[0] = 0;
		AlgorEncode[0] = 0;

		for(j=0;j<12;j++)
		{
			if(Paratype[0] == KNOB_FUNC_PC_MCU[j])
			{
				if(KNOB_FUNC_PC_MCU[j] < 9)
					AlgorNumberToEncode(Paratype[0], Effect[0], AlgorEncode);
				Paratype[0] = j;
				j=12;
			}
		}

		ArrayPack8	(&buff[(PresentAddrModuleID1 + (i*4))*2],Paratype[0]);
		ArrayPack16	(&buff[(PresentAddrEffectID1 + (i*4))*2],AlgorEncode[0]);
		ArrayPack8	(&buff[(PresentAddrParamID1 + (i*4))*2]	,ParaNum[0]);
	}

	GetCTRL_TAP_Fun(DealVaule16);
	ArrayPack8(&buff[(PresetAddCtrlTapFlag*2)],DealVaule16[0]);

	ADSP_GetAlgorProcessSequence(DealVaule16);
	for(i=0;i<DRUM_ALGOR_NUM;i++)
	{
		ArrayPack16(&buff[((PresetAddAlgorSequence+(i*2))*2)],DealVaule16[i]);
	}

	GetCTRL_ModeLED(DealVaule16);
	ArrayPack8(&buff[(PresetAddCtrlLED*2)],DealVaule16[0]);

	GetEXPControlTarget(0,DealVaule16);
	ArrayPack8(&buff[PresetAddEXP0Target*2],DealVaule16[0]);
	GetEXPControlTarget(1,DealVaule16);
	ArrayPack8(&buff[PresetAddEXP1Target*2],DealVaule16[0]);

	for(i=0;i<29;i++)
	{
		ArrayPack8(&buff[((PresetAddReserveData*2)+(i*2))],0);
	}

	dataLen = PresetAddSize*2;
	crc = 0;

	for(i=0;i < dataLen;i++)
	{
		crc += buff[i];
	}

	buff[dataLen] = (crc>>4)&0x0f;
	buff[dataLen+1] = (crc&0x0f);

	PresentDataSize=dataLen+2;

	return (PresentDataSize);
}

UploadPreset_t UploadPreset;

void PresetEffective(uint8_t *buff)
{
	uint16_t i,j;

	UploadPreset.Bank = ArrayMerge8(buff,PresentAddrBank*2);
	UploadPreset.Patch = ArrayMerge8(buff,PresentAddrPatch*2);

	ReadParaSet((!UploadPreset.Bank) + UploadPreset.Patch, 
				1, 
				(PresetPara_t *)&HardwareParamter.PresetPara);

	for(i = 0;i < NAME_SIZE;i++)
	{
		UploadPreset.PresetName[i] = ArrayMerge8(buff,(PresentAddrPresetName*2) + (i*2));
	}
	UploadPreset.DeleteState = ArrayMerge8(buff,PresentAddrDeleteState*2);

	UploadPreset.Volume = ArrayMerge8(buff,PresentAddrVolume*2);

	UploadPreset.ReserveData[0] = ArrayMerge8(buff,PresetVolPalPosition*2);

	UploadPreset.CtrlState = ArrayMerge8(buff,PresentAddrCtrlState*2);

	UploadPreset.Exp1State = ArrayMerge8(buff,PresentAddrExp1State*2);

	UploadPreset.CtrlFX1 = ArrayMerge8(buff,PresentAddrCtrlFX1*2);
	UploadPreset.CtrlFX2 = ArrayMerge8(buff,PresentAddrCtrlFX2*2);
	UploadPreset.CtrlAMP = ArrayMerge8(buff,PresentAddrCtrlAMP*2);
	UploadPreset.CtrlNR  = ArrayMerge8(buff,PresentAddrCtrlNR*2);
	UploadPreset.CtrlCAB = ArrayMerge8(buff,PresentAddrCtrlCAB*2);
	UploadPreset.CtrlEQ  = ArrayMerge8(buff,PresentAddrCtrlEQ*2);
	UploadPreset.CtrlFX3 = ArrayMerge8(buff,PresentAddrCtrlFX3*2);
	UploadPreset.CtrlDLY = ArrayMerge8(buff,PresentAddrCtrlDLY*2);
	UploadPreset.CtrlRVB = ArrayMerge8(buff,PresentAddrCtrlRVB*2);

	for(j=0;j<DRUM_ALGOR_NUM;j++)
	{
		UploadPreset.Modules[j].ModuleState = ArrayMerge8 (buff,PresentAddr1ModuleState*2 + (66*j));
		UploadPreset.Modules[j].Effect      = ArrayMerge16 (buff,PresentAddr1Effect*2 + (66*j));

		i = 0;
		for(i=0;i<ALGOR_PARA_NUM;i++)
		{
			UploadPreset.Modules[j].Param[i] = ArrayMerge128(buff,PresentAddr1Param*2 + (66*j) + i*4);
		}
	}

	UploadPreset.CTRL_Fun = ArrayMerge8(buff,PresentAddrCtrlFun*2);

	UploadPreset.Exp1VolumnMin		= ArrayMerge8(buff,PresentAddrExp1VolumnMin*2);
	UploadPreset.Exp1VolumnMax		= ArrayMerge8(buff,PresentAddrExp1VolumnMax*2);
	UploadPreset.Exp1VolumnCurve	= ArrayMerge8(buff,PresentAddrExp1VolumnCurve*2);
	for(i = 0;i< 8;i++)
	{
		UploadPreset.Exps[i].ExpModule = ArrayMerge8 (buff,(PresentAddr1ExpModule+(i*7))*2);
		UploadPreset.Exps[i].ExpEffect = ArrayMerge16(buff,(PresentAddr1ExpEffect+(i*7))*2);
		UploadPreset.Exps[i].ExpParam  = ArrayMerge8 (buff,(PresentAddr1ExpParam+(i*7))*2);
		UploadPreset.Exps[i].ExpMin    = ArrayMerge8 (buff,(PresentAddr1ExpMin+(i*7))*2);
		UploadPreset.Exps[i].ExpMax    = ArrayMerge8 (buff,(PresentAddr1ExpMax+(i*7))*2);
		UploadPreset.Exps[i].ExpCurve  = ArrayMerge8 (buff,(PresentAddr1ExpCurve+(i*7))*2);
	}

	UploadPreset.TempoTime = ArrayMerge32(buff,PresentAddrTempoTime*2);

	for(i=0;i<DRUM_ALGOR_NUM;i++)
	{
		UploadPreset.AlgorSequence[i]  = ArrayMerge16 (buff,(PresetAddAlgorSequence+(i*2))*2);
	}

	UploadPreset.TempoTime = ArrayMerge32(buff,PresentAddrTempoTime*2);

	UploadPreset.CtrlLED = ArrayMerge8(buff,PresetAddCtrlLED*2);

	UploadPreset.EXPTarget[0] = ArrayMerge8(buff,PresetAddEXP0Target*2);
	UploadPreset.EXPTarget[1] = ArrayMerge8(buff,PresetAddEXP1Target*2);

	ReadParaSet((!UploadPreset.Bank) + UploadPreset.Patch, 
				1, 
				(PresetPara_t *)&HardwareParamter.PresetPara);
	SetBankName(UploadPreset.PresetName);
	SavePara(UploadPreset.Patch);

	MidiSetVolume(UploadPreset.Volume);
	SetVolEXPPositon(UploadPreset.ReserveData[0]);

	uint8_t paraNum;
	for(j=0;j<DRUM_ALGOR_NUM;j++)
	{
		MidiSetModuleONOFF(	j,	UploadPreset.Modules[j].ModuleState);
		MidiSetAlgoreType(	j,	UploadPreset.Modules[j].Effect);
		AlgorEncodeToNumber(AlgorType,Algor,UploadPreset.Modules[j].Effect);
		paraNum = GetPareNum(j, Algor[0]);
		for(int8_t m=(paraNum - 1);m>=0;m--)
		{
			MidiSetAlgorPara(j,
			                 UploadPreset.Modules[j].Effect,
			                 m,
			                 UploadPreset.Modules[j].Param[m]);
		}
	}

	MidiSetTempo(UploadPreset.TempoTime);

	for(i=0;i<3;i++)
	{
		UploadPreset.Knob[i].ModuleID = ArrayMerge8 (buff,(PresentAddrModuleID1 + (i*4))*2);
		UploadPreset.Knob[i].EffectID = ArrayMerge16(buff,(PresentAddrEffectID1 + (i*4))*2);
		UploadPreset.Knob[i].ParamID  = ArrayMerge8 (buff,(PresentAddrParamID1 + (i*4))*2);
	}
	UploadPreset.CtrlTapFlag  = ArrayMerge8 (buff,PresetAddCtrlTapFlag*2);

	MidiCTRLTarget(FX1_ALGOR_NUM	,UploadPreset.CtrlFX1);
	MidiCTRLTarget(FX2_DRV_ALGOR_NUM,UploadPreset.CtrlFX2);
	MidiCTRLTarget(AMP_ALGOR_NUM	,UploadPreset.CtrlAMP);
	MidiCTRLTarget(NR_ALGOR_NUM		,UploadPreset.CtrlNR);
	MidiCTRLTarget(IR_CAB_ALGOR_NUM	,UploadPreset.CtrlCAB);
	MidiCTRLTarget(EQ_ALGOR_NUM		,UploadPreset.CtrlEQ);
	MidiCTRLTarget(FX3_MOD_ALGOR_NUM,UploadPreset.CtrlFX3);
	MidiCTRLTarget(DLY_ALGOR_NUM	,UploadPreset.CtrlDLY);
	MidiCTRLTarget(REVB_ALGOR_NUM	,UploadPreset.CtrlRVB);

	SetCTRL_TAP_Fun(UploadPreset.CtrlTapFlag);

	MidiExpOnOff(UploadPreset.Exp1State);

	MidiSetEXPVolume(0,UploadPreset.Exp1VolumnMin);
	MidiSetEXPVolume(1,UploadPreset.Exp1VolumnMax);
	MidiSetEXPVolume(2,UploadPreset.Exp1VolumnCurve);
	for(j=0;j<2;j++)
	{
		for(i = 0;i< 4;i++)
		{
			MidiSetEXPTarget(j,i*3,		UploadPreset.Exps[i+(4*j)].ExpModule,
										UploadPreset.Exps[i+(4*j)].ExpEffect,
										UploadPreset.Exps[i+(4*j)].ExpParam);
			MidiSetEXPPara(j,0 + (3*i),	UploadPreset.Exps[i+(4*j)].ExpMin);
			MidiSetEXPPara(j,1 + (3*i),	UploadPreset.Exps[i+(4*j)].ExpMax);
			MidiSetEXPPara(j,2 + (3*i),	UploadPreset.Exps[i+(4*j)].ExpCurve);
		}
	}

	for(i=0;i<3;i++)
	{
		MidiSetKnob(i,
					UploadPreset.Knob[i].ModuleID,
					UploadPreset.Knob[i].EffectID,
					UploadPreset.Knob[i].ParamID);
	}

	SetAlgorProcessSequence((uint8_t *)UploadPreset.AlgorSequence);

	MidiSetCtrlFunc(UploadPreset.CTRL_Fun);

	SetEXPControlTarget(0, UploadPreset.EXPTarget[0]);
	SetEXPControlTarget(1, UploadPreset.EXPTarget[1]);

	SetCTRL_ModeLED(UploadPreset.CtrlLED);
	MidiSavePresent(UploadPreset.Patch);
}

uint16_t UploadIRData(uint8_t *buff,uint8_t fileNum)
{
	uint32_t buffAddr;
	uint32_t i;
	uint16_t dataLen;
	uint8_t crc,checksum;
	uint8_t startAddr = 0;

	buffAddr = startAddr;
	buff[buffAddr] = fileNum;
	buffAddr++;

	for(i=0;i<IR_NAME_MAX_NUM;i++)
	{
		buff[buffAddr++] = (((uint8_t *)IRWav.IRName)[i]>>4)&0x0f;
		buff[buffAddr++] = ((uint8_t *)IRWav.IRName)[i]&0x0f;
	}

	checksum = 0;
	for(i=0;i<4096;i++)
	{
		checksum += (((uint8_t *)IRWav.IR_WavData)[i]>>4)&0x0f;
		checksum += ((uint8_t *)IRWav.IR_WavData)[i]&0x0f;	
	}

	buff[buffAddr++] = (checksum>>4)&0x0f;
	buff[buffAddr++] = (checksum&0x0f);

	dataLen = (IR_NAME_MAX_NUM*2) + 3;
	crc = 0;
	for(i=startAddr;i < (dataLen);i++)
	{
		crc += buff[i];
	}
	buff[dataLen] = (crc>>4)&0x0f;
	buff[dataLen+1] = (crc&0x0f);

	return (dataLen+2);
}

uint16_t UploadCloneData(uint8_t *buff,uint8_t fileNum)
{
	uint32_t buffAddr;
	uint32_t i;
	uint16_t dataLen;
	uint8_t crc,checksum;
	uint8_t startAddr = 0;

	buffAddr = startAddr;
	buff[buffAddr] = fileNum;
	buffAddr++;

	for(i=0;i<CLONE_NAME_MAX_NUM;i++)
	{
		buff[buffAddr++] = (((uint8_t *)CloneNam.CloneName)[i]>>4)&0x0f;
		buff[buffAddr++] = ((uint8_t *)CloneNam.CloneName)[i]&0x0f;
	}

	checksum = 0;
	for(i=0;i<8192;i++)
	{
		checksum += (((uint8_t *)CloneNam.Clone_NamData)[i]>>4)&0x0f;
		checksum += ((uint8_t *)CloneNam.Clone_NamData)[i]&0x0f;	
	}

	buff[buffAddr++] = (checksum>>4)&0x0f;
	buff[buffAddr++] = (checksum&0x0f);

	dataLen = (CLONE_NAME_MAX_NUM*2) + 3;
	crc = 0;
	for(i=startAddr;i < (dataLen);i++)
	{
		crc += buff[i];
	}
	buff[dataLen] = (crc>>4)&0x0f;
	buff[dataLen+1] = (crc&0x0f);

	return (dataLen+2);
}

void CCKnobDeal(uint8_t addr,uint8_t vaule)
{
	uint16_t maxval,minval;
	GetKnobControl(((addr - KNOB_1_MSB)/2), 
									Paratype, 
									Effect, 
									ParaNum);

	if(Paratype[0] == 0xff) Paratype[0] = 0;
	if(Effect[0] == 0xff)   Effect[0] = 0;
	if(ParaNum[0] == 0xff)  ParaNum[0] = 0;

	if(Paratype[0] < MAX_ALGOR_NUM){
		GetPara(Paratype[0],Effect[0],ParaNum[0], Parameters);

		Parameters[0] = ((addr - KNOB_1_MSB)%2)?
						(vaule+((Parameters[0]/128)*128)):
						((vaule*128)+(Parameters[0]%128));

		maxval = GetParaMaxVal(Paratype[0],Effect[0],ParaNum[0]);
		minval = GetParaMainVal(Paratype[0],Effect[0],ParaNum[0]);

		if(Parameters[0] > maxval) Parameters[0] = maxval;
		if(Parameters[0] < minval) Parameters[0] = minval;

		SetPara(Paratype[0],Effect[0],ParaNum[0],Parameters[0]);
	}
	else if(Paratype[0] == 12){
		vaule = ((addr - KNOB_1_MSB)%2)?
						(vaule):
						(99);

		MidiSetVolume(vaule);
	}
	else if(Paratype[0] == 13){
		uint16_t BpmVal[1];
		GetTapTemmpoVal(DealVaule16);

		BpmVal[0] = (uint16_t)((float)(60000.f/DealVaule16[0])+0.5f);

		if(((addr - KNOB_1_MSB)%2) == 0)
		{
			BpmVal[0] = BpmVal[0]%128;
			BpmVal[0] = vaule*128 + BpmVal[0];
		}
		else
		{
			BpmVal[0] = BpmVal[0]/128;
			BpmVal[0] = BpmVal[0]*128 + vaule;
		}

		MidiSetTempo(BpmVal[0]);
	}
}

uint8_t CurveExp1[256];
uint8_t CurveLog1[256];
static uint16_t Curve_MIDI_Process(uint16_t controlmidiValue,
									uint16_t Min,
									uint16_t Max,
									uint16_t Curve)
{
	uint16_t ParaVol;

	if(Curve == EXP_CURVE_LINE)
	{
		ParaVol = (((Max-Min)*controlmidiValue)/255) + Min;
	}
	else if(Curve == EXP_CURVE_EXP)
	{
		ParaVol = (((Max-Min)*CurveExp1[controlmidiValue])/255) + Min;
	}
	else if(Curve == EXP_CURVE_LOG)
	{
		ParaVol = (((Max-Min)*CurveLog1[controlmidiValue])/255) + Min;
	}
	else
	{
		ParaVol = (((Max-Min)*controlmidiValue)/255) + Min;
	}

	return ParaVol;
}
uint16_t ParaVol1;

void EXP_MIDI_Process(uint16_t controlmidiValue, uint16_t EXP_Num)
{
	uint16_t CalibrationMin;
	CalibrationMin = 0;
	uint16_t CalibrationMax;
	CalibrationMax = 127;
	uint16_t EXPTarget;

	uint16_t Paratype[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Effect[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t ParaNum[EXP_CONTROL_ALGOR_PARA_NUM];

	uint16_t Min[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Max[EXP_CONTROL_ALGOR_PARA_NUM];
	uint16_t Curve[EXP_CONTROL_ALGOR_PARA_NUM];

	uint16_t algor;
	uint16_t OFFON;

	int32_t paraMax, paraMin,ValMax;

	if(controlmidiValue<CalibrationMin)
		controlmidiValue = CalibrationMin;

	if(controlmidiValue>CalibrationMax)
		controlmidiValue = CalibrationMax;

	if(EXP_Num == 0)
	{
		controlmidiValue = ((255 * controlmidiValue)/(CalibrationMax - CalibrationMin)) - \
		(CalibrationMin*255)/(CalibrationMax - CalibrationMin);
	}
	GetEXPControlTarget(EXP_Num, &EXPTarget);
	GetEXPAlgorControlPara(EXP_Num, EXPTarget, Min, Max, Curve);

	if(EXPTarget == EXP_CONTROL_TYPE_VOL)
	{
		int16_t MinVol,MaxVol;
		ParaVol1 = Curve_MIDI_Process(controlmidiValue, 0, 255, Curve[0]);

		MinVol = ((Min[0]*255)/100);
		MaxVol = ((Max[0]*255)/100);

		ParaVol1 = ((MaxVol-MinVol)*ParaVol1)/(255-0)+MinVol-((MaxVol-MinVol)/(255-0))*0;

		if(ParaVol1 > 255)
			ParaVol1 = 255;

		SetPalVol(ParaVol1);
	}
	else if(EXPTarget == EXP_CONTROL_TYPE_ALGOR_PARA)
	{
		GetEXPControlAlgorTarget(EXP_Num, Paratype, Effect, ParaNum);
		for(int i=0;i<EXP_CONTROL_ALGOR_PARA_NUM;i++)
		{
			if(Paratype[i] <= REVB_ALGOR_NUM)
			{
				GetAlgor(Paratype[i], &algor, &OFFON);
				if(algor == Effect[i])
				{
					ParaVol1 = Curve_MIDI_Process(controlmidiValue, 0, 255, Curve[i]);

					paraMin = GetParaMainVal(Paratype[i], Effect[i], ParaNum[i]);
					ValMax = paraMax = GetParaMaxVal(Paratype[i], Effect[i], ParaNum[i]);

					paraMin = ((Min[i]*paraMax)/100);
					paraMax = ((Max[i]*paraMax)/100);

					ParaVol1 = ((paraMax-paraMin)*ParaVol1)/(255-0)+paraMin-((paraMax-paraMin)/(255-0))*0;
					if(ParaVol1 > ValMax)
						ParaVol1 = ValMax;

					SetPara(Paratype[i], Effect[i], ParaNum[i], ParaVol1);
				}
			}
		}
	}
}

uint16_t controlValue;

void CCControlDeal(MidiCmd_t *midiCmd)
{
	uint8_t controllerNumber = midiCmd->MidiCmdData_p[1];
	controlValue = midiCmd->MidiCmdData_p[2];
	switch(controllerNumber)
	{
		case PATCH_VOLUME:
			MidiSetVolume(controlValue);
			break;
		case VOLUME_EXP_POSITION:
			SetVolEXPPositon(controlValue);
			break;
		case EXP_1:
			EXP_MIDI_Process(controlValue,0);
			break;
		case EXP_1_ONOFF:
			{
				MidiExpOnOff(controlValue/64);
			}
			break;

		case KNOB_1_MSB:
		case KNOB_2_MSB:
		case KNOB_3_MSB:
		case KNOB_1_LSB:
		case KNOB_2_LSB:
		case KNOB_3_LSB:
			{
				CCKnobDeal(controllerNumber,controlValue);
			}
			break;

		case BANK_DEL:
			PatchChange(DELBANK,DOWNWARD);
			break;

		case BANK_ADD:
			PatchChange(ADDBANK,UPWARD);
			break;

		case PATCH_DEL:
		  PatchChange(DELPATCH,DOWNWARD);
			break;

		case PATCH_ADD:
			PatchChange(ADDPATCH,UPWARD);
			break;

		case BANK_PRE_DEL:
			BankPreChange(DOWNWARD);
			break;

		case BANK_PRE_ADD:
			BankPreChange(UPWARD);
			break;

		case FX1_MODULE_ONOFF	:
		case FX2_MODULE_ONOFF	:
		case AMP_MODULE_ONOFF	:
		case NR_MODULE_ONOFF	:
		case CAB_MODULE_ONOFF	:
		case EQ_MODULE_ONOFF	:
		case FX3_MODULE_ONOFF	:
		case DLY_MODULE_ONOFF	:
		case RVB_MODULE_ONOFF	:
			{
				MidiSetModuleONOFF(controllerNumber,controlValue/64);
			}
			break;

		case  TUNER_ONOFF:
			if(controlValue/64)
			{
				StateSele(TUNER_WORK_STATE);
			}
			else
			{
				StateSele(NORMAL_WORKING_STATE);
			}
			break;

		case DRUM_SCREEN_ONOFF:
			if(controlValue/64)
			{
				StateSele(DRUM_WORK_STATE);
			}
			else
			{
				StateSele(NORMAL_WORKING_STATE);
			}
			break;

		case DRUM_PLAY_STOP:
			DrumONOFF(controlValue/64);
			break;

		case DRUM_STYLE:
			if(controlValue > 99) controlValue = 99;
			SetDrumType(controlValue);
			break;

		case DRUM_VOLUME:
            controlValue = (uint16_t)((float)(controlValue)*255/99 + 0.5f);
			if(controlValue > 255)
					controlValue = 255;
			SetDrumVol(controlValue);
			break;

		case LOOPER_SCREEN_ONOFF:
			if(controlValue/64)
			{
				StateSele(LOOP_WORK_STATE);
			}
			else
			{
				StateSele(NORMAL_WORKING_STATE);
			}
			break;

		case LOOPER_REC_OVERDUB:
			{
				GetLoopState(DealVaule16, 1);
				if(DealVaule16[0] == 0 || DealVaule16[0] == 5)
				{
					SetLoopState(1);
				}
				else if(DealVaule16[0] == 1 || DealVaule16[0] == 3 || DealVaule16[0] == 4)
				{
					SetLoopState(2);
				}
				else if(DealVaule16[0] == 2)
				{
					SetLoopState(3);
				}
			}
			break;

		case LOOPER_PLAY_STOP:
			if(controlValue/64)
			{
				SetLoopState(2);
			}
			else
			{
				SetLoopState(4);
			}

			break;

		case LOOPER_SPEED:
			SetLoopPlaySpeed(!(controlValue/64));
			break;

		case LOOPER_PLAY_BACK:
			SetLoopPlayOrder(!(controlValue/64));
			break;

		case LOOPER_UNDO_REDO:
			UndoRedo(controlValue/64);
			break;

		case LOOPER_CLEAR:
			SetLoopState(5);
			break;

		case LOOPER_REC_LEVEL:
			{
				if(controlValue > 99)
					controlValue = 99;
				DealVaule16[0] = controlValue*255/99;
				SetLoopRecVol(DealVaule16[0]);
			}
			break;

		case LOOPER_LOOP_LEVEL:
			if(controlValue > 99)
				controlValue = 99;
			DealVaule16[0] = controlValue*255/99;
			SetLoopPlayVol(DealVaule16[0]);
			break;

		case LOOPER_PRE_POST:
			SetLoopState(5);
			SetLoopPRE_POST(controlValue/64);
			break;

		case CTRL_ONOFF:
			{
				uint16_t ctrlFun=0;

				GetCTRL_Fun(&ctrlFun);

				if(ctrlFun == 0)
				{
					GetCTRLMode(DealVaule16);
					for(int i=0;i<MAX_ALGOR_NUM;i++)
					{
						if(i>=FX1_ALGOR_NUM && i<=REVB_ALGOR_NUM)
						{
							GetAlgor(i, Algor, Offon);
							if(DealVaule16[i] == 1)
							{
								AlgorOFFON(i,  Algor[0],  !Offon[0]);
							}
						}
					}
					GetCTRL_ModeLED(DealVaule16);

					SetCTRL_ModeLED(!DealVaule16[0]);
				}
				else if(ctrlFun == 1)
				{
					MidiTempo();
				}
				else if(ctrlFun == 2)
				{
					GetEXPControlTarget(0, DealVaule16);
					MidiExpOnOff(!DealVaule16[0]);
				}
			}
			break;

		case TEMPO_MSB:
		case TEMPO_LSB:
			{
				uint16_t bpmVal[1];
				GetTapTemmpoVal(DealVaule16);

				bpmVal[0] = (uint16_t)((float)(60000.f/DealVaule16[0])+0.5f);

				if(controllerNumber == TEMPO_MSB)
				{
					bpmVal[0] = bpmVal[0]%128;
					bpmVal[0] = controlValue*128 + bpmVal[0];
				}
				else
				{
					bpmVal[0] = bpmVal[0]/128;
					bpmVal[0] = bpmVal[0]*128 + controlValue;
				}

				MidiSetTempo(bpmVal[0]);
			}
			break;

		case TAP_TEMPO:
			{
				MidiTempo();
			}
			break;

		case SCREEN_LOCK_UNLOCK:
			if(controlValue/64)
			{
				uint32_t Locked_BackState = LOCKED_STATE;
				Locked_BackState = GetPageUpState();
				StateSele(Locked_BackState);
			}
			else
			{
				StateSele(LOCKED_STATE);
			}
			break;

		case DRUM_TEMPO_H:
			{
				uint16_t BpmVal;
				BpmVal = controlValue + 128;

				if(BpmVal > 250)
					BpmVal = 250;

				SetDrumBpmVal(BpmVal);
			}
			break;

		case DRUM_TEMPO_L:
			{
				uint16_t BpmVal;

				BpmVal = controlValue;
				if(BpmVal < 40)
					BpmVal = 40;

				SetDrumBpmVal(BpmVal);
			}
			break;
		default :break;
	} 
}

void SysExRequestDeal(MidiCmd_t *midiCmd)
{
	uint8_t temp;
	uint8_t temp1;
	uint8_t temp2;
	uint8_t temp3;
	uint8_t temp4;

	uint32_t midiAddr = 0;

	temp1 = midiCmd->MidiCmdData_p[ADDR_MSB];
	temp2 = midiCmd->MidiCmdData_p[ADDR_MSB+1];
	temp3 = midiCmd->MidiCmdData_p[ADDR_MSB+2];
	temp4 = midiCmd->MidiCmdData_p[ADDR_MSB+3];

	midiAddr = (temp1<<24)|(temp2<<16)|(temp3<<8)|temp4;

	switch(midiAddr)
	{
		case EXP1_TARGET1:
		case EXP1_TARGET2:
		case EXP1_TARGET3:
		case EXP1_TARGET4:
			{
				GetEXPControlAlgorTarget(0, 
										 Paratype, 
										 Effect, 
										 ParaNum);

				DealVaule16[0] = (midiAddr - EXP1_TARGET1)/3;

				SendDataBuff[0] = Paratype[DealVaule16[0]];
				AlgorNumberToEncode(Paratype[DealVaule16[0]], Effect[DealVaule16[0]], AlgorEncode);
				SendDataBuff[1] = (AlgorEncode[0]>>8)&0xff;
				SendDataBuff[2] = AlgorEncode[0]&0xff;
				SendDataBuff[3] = ParaNum[DealVaule16[0]];

				SysExRequestSend(midiAddr,SendDataBuff,4);
			}
			break;

		case EXP1_EXPRESSION_MIN_1:
		case EXP1_EXPRESSION_MIN_2:
		case EXP1_EXPRESSION_MIN_3:
		case EXP1_EXPRESSION_MIN_4:
		case EXP1_EXPRESSION_MAX_1:
		case EXP1_EXPRESSION_MAX_2:
		case EXP1_EXPRESSION_MAX_3:
		case EXP1_EXPRESSION_MAX_4:
		case EXP1_EXPRESSION_CURVE_1:
		case EXP1_EXPRESSION_CURVE_2:
		case EXP1_EXPRESSION_CURVE_3:
		case EXP1_EXPRESSION_CURVE_4:
			{
				MidiGetEXP(0,midiAddr);
			}
			break;

		case EXP1_VOLUME_MIN:
		case EXP1_VOLUME_MAX:
		case EXP1_VOLUME_CURVE:
			{
				GetEXPAlgorControlPara ( 0, 
										 0,
										 ExpMin, 
										 ExpMax, 
										 ExpCurve);

				if(midiAddr == EXP1_VOLUME_MIN)
				{
					ExpMin[0] = ExpMin[0]/255*100;
					SendDataBuff[0] = ExpMin[0];
				}
				else if(midiAddr == EXP1_VOLUME_MAX)
				{
					ExpMax[0] = ExpMax[0]/255*100;
					SendDataBuff[0] = ExpMax[0];
				}
				else if(midiAddr == EXP1_VOLUME_CURVE)
				{
					ExpCurve[0] = ExpCurve[0]/255*100;
					SendDataBuff[0] = ExpCurve[0];
				}

				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case EXP2_TARGET1:
		case EXP2_TARGET2:
		case EXP2_TARGET3:
		case EXP2_TARGET4:
			{
				GetEXPControlAlgorTarget(1, 
										 Paratype, 
										 Effect, 
										 ParaNum);

				DealVaule16[0] = (midiAddr - EXP2_TARGET1)/3;

				SendDataBuff[0] = Paratype[DealVaule16[0]];
				AlgorNumberToEncode(Paratype[DealVaule16[0]], Effect[DealVaule16[0]], AlgorEncode);
				SendDataBuff[1] = (AlgorEncode[0]>>8)&0xff;
				SendDataBuff[2] = AlgorEncode[0]&0xff;
				SendDataBuff[3] = ParaNum[DealVaule16[0]];

				SysExRequestSend(midiAddr,SendDataBuff,4);
			}
			break;

		case EXP2_EXPRESSION_MIN_1:
		case EXP2_EXPRESSION_MIN_2:
		case EXP2_EXPRESSION_MIN_3:
		case EXP2_EXPRESSION_MIN_4:
		case EXP2_EXPRESSION_MAX_1:
		case EXP2_EXPRESSION_MAX_2:
		case EXP2_EXPRESSION_MAX_3:
		case EXP2_EXPRESSION_MAX_4:
		case EXP2_EXPRESSION_CURVE_1:
		case EXP2_EXPRESSION_CURVE_2:
		case EXP2_EXPRESSION_CURVE_3:
		case EXP2_EXPRESSION_CURVE_4:
			{
				MidiGetEXP(1,midiAddr);
			}
			break;

		case MIDI_PRESENT_DATA:
		case MIDI_RUNING_DATA:
			{
				uint8_t patchNum,bank,patch;

				if(midiAddr == MIDI_PRESENT_DATA)
				{
					patch = midiCmd->MidiCmdData_p[DATA_MSB+1];
					bank = midiCmd->MidiCmdData_p[DATA_MSB];
				}
				else
				{
					temp = GetBankNum();
					bank = !(temp/99);
					patch = temp%99;
				}
				patchNum = (!bank)*99 + patch;
				ReadParaSet(patchNum,
							0, 
							&SysexPresetPara);

				memset(&MidiIRDataBuff_t,0,sizeof(MidiIRDataBuff_t));

				if(midiAddr == MIDI_PRESENT_DATA)
				{
					Upload_Preset_Data(bank,
									   patch,
									   MidiIRPatchDataBuff,(PresetPara_t*)&SysexPresetPara);
				}
				else 
				{
					UploadUseData( bank,
									 patch,
									 MidiIRPatchDataBuff);
				}
				PresentPackNum = (PresentDataSize%PRESENT_SEND_SIZE>0)?
								  PresentDataSize/PRESENT_SEND_SIZE+1:
								  PresentDataSize/PRESENT_SEND_SIZE;

				PresentCurentNum = 0;

				SendDataBuff[0] = bank;
				SendDataBuff[1] = patch;
				SendDataBuff[2] = PresentDataSize/128;
				SendDataBuff[3] = PresentDataSize%128;
				SendDataBuff[4] = PRESENT_SEND_SIZE/128;
				SendDataBuff[5] = PRESENT_SEND_SIZE%128;

				if(midiAddr == MIDI_PRESENT_DATA)
					SysExRequestSend(PRESENT_DATA_START,SendDataBuff,6);
				else
					SysExRequestSend(CURRENT_DATA_START,SendDataBuff,6);
			}
			break;

		case MIDI_GLOBAL_DATA:
			{
				UploadGlobalData(SendDataBuff);
				SysExRequestSend(midiAddr,SendDataBuff,GlobalAddrSize*2 + 2);
			}
			break;

		case MIDI_IR_DATA:
			{
				uint8_t size;
				ReadFlashIRData(midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN, &IRWav);
				size = UploadIRData(SendDataBuff,midiCmd->MidiCmdData_p[DATA_MSB]);
				SysExRequestSend(midiAddr,SendDataBuff,size);
			}
			break;
		case MIDI_CLONE_DATA:
			{
				uint8_t size;
				ReadFlashCloneData(midiCmd->MidiCmdData_p[DATA_MSB], &CloneNam);
				size = UploadCloneData(SendDataBuff,midiCmd->MidiCmdData_p[DATA_MSB]);
				SysExRequestSend(midiAddr,SendDataBuff,size);
			}
			break;			
		case SOFTWARE_STATE:
				SendDataBuff[0] = 1;
				SendDataBuff[1] = MACHINE_TYPE;
				SysExRequestSend(midiAddr,SendDataBuff,2);
			break;

		case SOFTWARE_SYNC:
			{
				uint8_t bank,patch;
				MidiSync = 1;
				temp = GetBankNum();
				bank = !(temp/99);
				patch = temp%99;

				SendDataBuff[0] = 1;
				SendDataBuff[1] = bank;
				SendDataBuff[2] = patch+1;
				SysExRequestSend(SOFTWARE_SYNC,SendDataBuff,3);
			}
			break;

		case PRESENT_ALGOR_SEQUENCE:
			{
				ADSP_GetAlgorProcessSequence(DealVaule16);

				for(uint16_t i=0;i<9;i++)
				{
					SendDataBuff[i] = DealVaule16[i];
				}
				SysExRequestSend(PRESENT_ALGOR_SEQUENCE,SendDataBuff,9);
			}
			break;

		case GLOBAL_MACHINE_TYPE:
			SendDataBuff[0] = MACHINE_TYPE;
			SysExRequestSend(midiAddr,SendDataBuff,1);
			break;

		case GLOBAL_DREAM_LOOPER_SYNC:
			{
				uint16_t DreamLoopSync;
				GetDreamLoopSync(&DreamLoopSync);
				SendDataBuff[0] = DreamLoopSync;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_MIDI_SKINTYPE:
			{
				uint16_t Skintype;
				GetSkin(&Skintype);
				SendDataBuff[0] = Skintype;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_MIDI_LANGUAGETYPE:
			{
				uint16_t languagetype;
				Getlanguagetype(&languagetype);
				SendDataBuff[0] = languagetype;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_MIDI_LOOPERFS1_FUNC:
		case GLOBAL_MIDI_LOOPERFS2_FUNC:
		case GLOBAL_MIDI_LOOPERFS3_FUNC:
		case GLOBAL_MIDI_LOOPERFS4_FUNC:
			{
				uint16_t FS_Fun;
				GetLooperFS_Fun(midiAddr - GLOBAL_MIDI_LOOPERFS1_FUNC, &FS_Fun);

				SendDataBuff[0] =  FS_Fun;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_MIDI_BPM_SYNC:
			{
				uint16_t BpmSync;
				GetBpmSync(&BpmSync);
				SendDataBuff[0] = BpmSync;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_EQ_ONOFF:
			{
				SendDataBuff[0] = GetEQOnOff();
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case GLOBAL_EQ_PARA:
			{
				uint16_t para;
				para = GetGlobalEQPara(midiCmd->MidiCmdData_p[DATA_MSB]);
				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = para/128;
				SendDataBuff[2] = para%128;
				SysExRequestSend(midiAddr,SendDataBuff,3);
			}
			break;

		default:break;
	}
}

void SysExSendDeal(MidiCmd_t *midiCmd)
{
	uint8_t temp1;
	uint8_t temp2;
	uint8_t temp3;
	uint8_t temp4;

	uint32_t midiAddr = 0;

	temp1 = midiCmd->MidiCmdData_p[ADDR_MSB];
	temp2 = midiCmd->MidiCmdData_p[ADDR_MSB+1];
	temp3 = midiCmd->MidiCmdData_p[ADDR_MSB+2];
	temp4 = midiCmd->MidiCmdData_p[ADDR_MSB+3];

	midiAddr = (temp1<<24)|(temp2<<16)|(temp3<<8)|temp4;

	switch(midiAddr)
	{
		case CTRL_FX1:
		case CTRL_FX2:
		case CTRL_AMP:
		case CTRLl_NR:
		case CTRL_CAB:
		case CTRL_EQ :
		case CTRL_FX3:
		case CTRL_DLY:
		case CTRL_RVB:
			{
				MidiCTRLTarget(midiAddr,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case EXP1_TARGET1:
		case EXP1_TARGET2:
		case EXP1_TARGET3:
		case EXP1_TARGET4:
			{
				MidiSetEXPTarget(0,	midiAddr,midiCmd->MidiCmdData_p[DATA_MSB],
									(midiCmd->MidiCmdData_p[DATA_MSB + 1]<<8) | midiCmd->MidiCmdData_p[DATA_MSB + 2],
									midiCmd->MidiCmdData_p[DATA_MSB + 3]);
			}
			break;

		case EXP1_EXPRESSION_MIN_1:
		case EXP1_EXPRESSION_MIN_2:
		case EXP1_EXPRESSION_MIN_3:
		case EXP1_EXPRESSION_MIN_4:
		case EXP1_EXPRESSION_MAX_1:
		case EXP1_EXPRESSION_MAX_2:
		case EXP1_EXPRESSION_MAX_3:
		case EXP1_EXPRESSION_MAX_4:
		case EXP1_EXPRESSION_CURVE_1:
		case EXP1_EXPRESSION_CURVE_2:
		case EXP1_EXPRESSION_CURVE_3:
		case EXP1_EXPRESSION_CURVE_4:	
			{
				MidiSetEXPPara(0,midiAddr,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case EXP1_VOLUME_MIN:
		case EXP1_VOLUME_MAX:
		case EXP1_VOLUME_CURVE:
			{
				MidiSetEXPVolume(midiAddr - EXP1_VOLUME_MIN,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case EXP2_TARGET1:
		case EXP2_TARGET2:
		case EXP2_TARGET3:
		case EXP2_TARGET4:
			{
				MidiSetEXPTarget(1,	midiAddr,midiCmd->MidiCmdData_p[DATA_MSB],
									(midiCmd->MidiCmdData_p[DATA_MSB + 1]<<8) | midiCmd->MidiCmdData_p[DATA_MSB + 2],
									midiCmd->MidiCmdData_p[DATA_MSB + 3]);
			}
			break;

		case EXP2_EXPRESSION_MIN_1:
		case EXP2_EXPRESSION_MIN_2:
		case EXP2_EXPRESSION_MIN_3:
		case EXP2_EXPRESSION_MIN_4:
		case EXP2_EXPRESSION_MAX_1:
		case EXP2_EXPRESSION_MAX_2:
		case EXP2_EXPRESSION_MAX_3:
		case EXP2_EXPRESSION_MAX_4:
		case EXP2_EXPRESSION_CURVE_1:
		case EXP2_EXPRESSION_CURVE_2:
		case EXP2_EXPRESSION_CURVE_3:
		case EXP2_EXPRESSION_CURVE_4:
			{
				MidiSetEXPPara(1,midiAddr,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case  MIDI_TUNER_REF_PITCH:
			SetTunerRefFre(435 + midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case  MIDI_TUNER_MODE:
				TunerONOFF(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;
		case SYS_DRUM_STYLE:
			{
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SetDrumType(DealVaule16[0]);
			}
			break;

		case SYS_DRUM_VOLUME:
			{
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				DealVaule16[0] = DealVaule16[0]*255/99;
				SetDrumVol(DealVaule16[0]);
			}
			break;

		case SYS_CTRL_ONOFF:
			{
				MIDICtrlOnoff((midiCmd->MidiCmdData_p[DATA_MSB])/64);
			}
			break;

		case GLOBAL_INPUT:
				SetInputGain(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_OUTPUT_UNBAL:
				SetUnbalOutputGain(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_OUTPUT_BAL:
				SetBalOutputGain(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_OUTPUT_MODE:
			{
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				GetUnbalOutputCABState(DealVaule16);
			}
			break;

		case GLOBAL_TEMPO:
			{
				uint16_t BpmSync;
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB]*128 + midiCmd->MidiCmdData_p[DATA_MSB+1];
				GetBpmSync(&BpmSync);
				if(BpmSync == 0)
				{
					SetDrumBpmVal(DealVaule16[0]);
				}
				else
				{
					SetTapTemmpoVal((uint16_t)((float)(60000.f/DealVaule16[0])+0.5f));
				}
			}
			break;

		case GLOBAL_FS1_TAP	:
		case GLOBAL_FS1_HOLD:
		case GLOBAL_FS2_TAP	:
		case GLOBAL_FS2_HOLD:
		case GLOBAL_FS3_TAP	:
		case GLOBAL_FS3_HOLD:
		case GLOBAL_FS4_TAP	:
		case GLOBAL_FS4_HOLD:
		case GLOBAL_FS1_2	:
		case GLOBAL_FS2_3	:
		case GLOBAL_FS3_4	:
				SetFS_Fun(midiAddr - GLOBAL_FS1_TAP,FS_FUNC_PC_MCU[midiCmd->MidiCmdData_p[DATA_MSB]]);
			break;

		case GLOBAL_EXTER_FS_L_TAP	:
		case GLOBAL_EXTER_FS_L_HOLD	:
		case GLOBAL_EXTER_FS_R_TAP	:
		case GLOBAL_EXTER_FS_R_HOLD	:
		case GLOBAL_EXTER_FS_L_AND_R_TAP:
			if(midiCmd->MidiCmdData_p[DATA_MSB] < FS_MAX_FUN)
				SetFS_Fun(midiAddr - GLOBAL_FS1_TAP,midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_KNOB1_TARGET:
		case GLOBAL_KNOB2_TARGET:
		case GLOBAL_KNOB3_TARGET:
			{
				MidiSetKnob((midiAddr - GLOBAL_KNOB1_TARGET)/0x100,
							(midiCmd->MidiCmdData_p[DATA_MSB]),
							(midiCmd->MidiCmdData_p[DATA_MSB + 1]<<8)|midiCmd->MidiCmdData_p[DATA_MSB + 2],
							(midiCmd->MidiCmdData_p[DATA_MSB + 3]));
			}
			break;

		case GLOBAL_BRIGHTNESS:
				SetLCDBacklight(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_CONTRAST:
				SetLCDContrast(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_MIDI_CHANNEL:
			{
				SetUSBMIDI_CH(midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case UPATCH_NAME_1 :
		case UPATCH_NAME_2 :
		case UPATCH_NAME_3 :
		case UPATCH_NAME_4 :
		case UPATCH_NAME_5 :
		case UPATCH_NAME_6 :
		case UPATCH_NAME_7 :
		case UPATCH_NAME_8 :
		case UPATCH_NAME_9 :
		case UPATCH_NAME_10:
		case UPATCH_NAME_11:
		case UPATCH_NAME_12:
		case UPATCH_NAME_13:
		case UPATCH_NAME_14:
		case UPATCH_NAME_15:
		case UPATCH_NAME_16:
			{
				uint8_t i;

				for(i=0;i<16;i++)
				{
					if(midiCmd->MidiCmdData_p[DATA_MSB+i+2] != 0xf7)
					{
						DealVaule8[i] = midiCmd->MidiCmdData_p[DATA_MSB+i+2];
					}
					else
					{
						i = 16;
					}
				}

				SetBankName(DealVaule8);
				SavePara(midiCmd->MidiCmdData_p[DATA_MSB+1]);
			}
			break;

		case UFX1_MODULE_ONOFF:
		case UFX2_MODULE_ONOFF:
		case UAMP_MODULE_ONOFF:	
		case UNR_MODULE_ONOFF:
		case UCAB_MODULE_ONOFF:
		case UEQ_MODULE_ONOFF:
		case UFX3_MODULE_ONOFF:
		case UDLY_MODULE_ONOFF:
		case URVB_MODULE_ONOFF:
		case FFX1_MODULE_ONOFF:
		case FFX2_MODULE_ONOFF:
		case FAMP_MODULE_ONOFF:	
		case FNR_MODULE_ONOFF:
		case FCAB_MODULE_ONOFF:
		case FEQ_MODULE_ONOFF:
		case FFX3_MODULE_ONOFF:
		case FDLY_MODULE_ONOFF:
		case FRVB_MODULE_ONOFF:
			{
				AlgorType = (midiCmd->MidiCmdData_p[ADDR_MSB+1] >> 4) & 0xff - 1;

				GetAlgor(AlgorType, Algor, Offon);
				AlgorOFFON(AlgorType, Algor[0], midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case FFX1_TYPE:
		case FFX2_TYPE:
		case FAMP_TYPE:
		case FNR_TYPE:
		case FCAB_TYPE:
		case FEQ_TYPE:
		case FFX3_TYPE:
		case FDLY_TYPE:
		case FRVB_TYPE:
		case UFX1_TYPE:
		case UFX2_TYPE:
		case UAMP_TYPE:
		case UNR_TYPE:
		case UCAB_TYPE:
		case UEQ_TYPE:
		case UFX3_TYPE:
		case UDLY_TYPE:
		case URVB_TYPE:
			{	
				AlgorType = midiCmd->MidiCmdData_p[ADDR_MSB+1] - 1;

				AlgorEncode[0] = (midiCmd->MidiCmdData_p[DATA_MSB]<<8) & 0xff00;
				AlgorEncode[0] = AlgorEncode[0] | midiCmd->MidiCmdData_p[DATA_MSB+1];

				MidiSetAlgoreType(AlgorType,AlgorEncode[0]);
			}
			break;

		case FFX1_PARAMETERS:
		case FFX2_PARAMETERS:
		case FAMP_PARAMETERS:
		case FNR_PARAMETERS:
		case FCAB_PARAMETERS:
		case FEQ_PARAMETERS:
		case FFX3_PARAMETERS:
		case FDLY_PARAMETERS:
		case FRVB_PARAMETERS:
		case UFX1_PARAMETERS:
		case UFX2_PARAMETERS:
		case UAMP_PARAMETERS:
		case UNR_PARAMETERS:
		case UCAB_PARAMETERS:
		case UEQ_PARAMETERS:
		case UFX3_PARAMETERS:
		case UDLY_PARAMETERS:
		case URVB_PARAMETERS:
			{
				AlgorType = midiCmd->MidiCmdData_p[ADDR_MSB+1] - 1;
				AlgorEncode[0] = (midiCmd->MidiCmdData_p[DATA_MSB]<<8) & 0xff00;
				AlgorEncode[0] = AlgorEncode[0] | midiCmd->MidiCmdData_p[DATA_MSB+1];

				MidiSetAlgorPara(AlgorType,
				                 AlgorEncode[0],
				                 midiCmd->MidiCmdData_p[DATA_MSB+2],
				                 midiCmd->MidiCmdData_p[DATA_MSB+3] * 128 + midiCmd->MidiCmdData_p[DATA_MSB+4]);
			}
			break;

		case MIDI_IR_DATA:
			{
				uint8_t crc,get_data;
				uint16_t Pack_Num,addr;
				uint32_t temp;
				uint8_t res = 0;

				Pack_Num = ((midiCmd->MidiCmdData_p[DATA_MSB+1] * 128) | + midiCmd->MidiCmdData_p[DATA_MSB+2]);
				addr = Pack_Num * IR_DATA_SIZE;
				crc = 0;

				for(temp = 0 ;temp < (IR_DATA_SIZE*2);temp++)
				{
					MidiIRPatchDataBuff[(addr*2) + temp] = midiCmd->MidiCmdData_p[DATA_MSB + IR_DATA_ADDR + temp];
					crc += MidiIRPatchDataBuff[(addr*2) + temp];
				}

				get_data = ((midiCmd->MidiCmdData_p[DATA_MSB + IR_CRC_ADDR] << 4 )&0xf0) | midiCmd->MidiCmdData_p[DATA_MSB + IR_CRC_ADDR+1];

				if(crc == get_data)
				{
					if(Pack_Num == IR_PACK_SIZE)
					{
						#if 0
						DecodeToSysEx(MidiIRPatchDataBuff, ((1024<<3) + ((IR_NAME_MAX_NUM>>2)<<3)));				
						#else
						DecodeToSysEx(MidiIRPatchDataBuff, ((1024<<3) + ((IR_NAME_MAX_NUM>>2)<<3)));				
						for(temp = 0;temp < ((IR_NAME_MAX_NUM>>2)-4);temp++)
						{
							IRWav.IRName[temp] = MidiIRDataBuff_t[temp];
						}
						for(;temp < ((IR_NAME_MAX_NUM>>2));temp++)
						{
							IRWav.IRName[temp] = 0xffffffff;
						}
						get_data = ((IR_NAME_MAX_NUM>>2));
						#endif
						for(temp = 0;temp < 1024;temp++)
						{
							IRWav.IR_WavData[temp] = MidiIRDataBuff_t[temp + get_data];
						}
						WriteUserFlashIRData(midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN, &IRWav);
						if(HardwareParamter.GlobalPara.IRWavNum == (midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN))
						{
							GetAlgor(IR_CAB_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
							SetIRWavNum(midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN,ModuleOffon);
							SetAlgor(IR_CAB_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[IR_CAB_ALGOR_NUM], ModuleOffon);
						}
						SetImportIR(1);
					}
					res = 1;
				}
				else
				{
					res = 0;
				}

				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
				SendDataBuff[2] = midiCmd->MidiCmdData_p[DATA_MSB+2];
				SendDataBuff[3] = res;
				SysExRequestSend(midiAddr,SendDataBuff,4);
			}
			break;
		case MIDI_CLONE_DATA:
			{
				uint8_t crc,get_data;
				uint16_t Pack_Num,addr;
				uint32_t temp;
				uint8_t res = 0; 

				Pack_Num = ((midiCmd->MidiCmdData_p[DATA_MSB+1] << 7) |  midiCmd->MidiCmdData_p[DATA_MSB+2]);
				addr = Pack_Num * CLONE_DATA_SIZE;
				crc = 0;

				for(temp = 0 ;temp < (CLONE_DATA_SIZE*2);temp++)
				{
					MidiIRPatchDataBuff[(addr*2) + temp] = midiCmd->MidiCmdData_p[DATA_MSB + CLONE_DATA_ADDR + temp];
					crc += MidiIRPatchDataBuff[(addr*2) + temp];
				}
				get_data = ((midiCmd->MidiCmdData_p[DATA_MSB + CLONE_CRC_ADDR] << 4 )&0xf0) | midiCmd->MidiCmdData_p[DATA_MSB + CLONE_CRC_ADDR+1];
				if(crc == get_data)
				{
					if(Pack_Num == CLONE_PACK_SIZE)
					{
						DecodeToSysEx(MidiIRPatchDataBuff, sizeof(CloneNam_t) * 2);		

						for(temp = 0; temp < 4; temp++)
						{
							CloneNam.CloneName[temp] = MidiIRDataBuff_t[temp];
						}

						for(;temp < (CLONE_NAME_MAX_NUM>>2); temp++)
						{
							CloneNam.CloneName[temp] = 0x00;
						}

						get_data = ((CLONE_NAME_MAX_NUM>>2));

						for(temp = 0;temp < 2048;temp++)
						{
							CloneNam.Clone_NamData[temp] = MidiIRDataBuff_t[temp + get_data];
						}
						WriteUserFlashCloneData(midiCmd->MidiCmdData_p[DATA_MSB], &CloneNam);

						if(midiCmd->MidiCmdData_p[DATA_MSB] <= FX_CLONE_NUM_MAX)
						{
							GetAlgor(FX1_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
							SetCloneNamNum(FX1_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(FX1_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN)),ModuleOffon);
							SetAlgor(FX1_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[FX1_ALGOR_NUM], ModuleOffon);
							GetAlgor(FX2_DRV_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
							SetCloneNamNum(FX2_DRV_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(FX2_DRV_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN)),ModuleOffon);
							SetAlgor(FX2_DRV_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[FX2_DRV_ALGOR_NUM], ModuleOffon);
						}
						if(midiCmd->MidiCmdData_p[DATA_MSB] >= AMP_CLONE_NUM_MIN)
						{
							GetAlgor(AMP_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
							SetCloneNamNum(AMP_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(AMP_ALGOR_AMOUNT - CLONE_NAM_MAX_NUM)),ModuleOffon);
							SetAlgor(AMP_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[AMP_ALGOR_NUM], ModuleOffon);
						}
						SetImportToneClone(1);
					}
					res = 1;
				}
				else
				{
					res = 0;
				}
				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
				SendDataBuff[2] = midiCmd->MidiCmdData_p[DATA_MSB+2];
				SendDataBuff[3] = res;
				SysExRequestSend(midiAddr,SendDataBuff,4);
			}
			break;
		case SOFTWARE_JUMP:
			{
				if(MidiSync)
				{
					__asm("CPSID   I");
					SRC_DoSoftwareResetARMCore0(SRC);
					for(;;)
						__NOP();
				}
			}
			break;

		case PRESENT_TEMPO_TIME:
			{
				uint16_t tempoTime,bpmVal;

				bpmVal =midiCmd->MidiCmdData_p[DATA_MSB+0]<<12|
						midiCmd->MidiCmdData_p[DATA_MSB+1]<<8 |
						midiCmd->MidiCmdData_p[DATA_MSB+2]<<4 |
						midiCmd->MidiCmdData_p[DATA_MSB+3];

				if(bpmVal >=250)
				{
					bpmVal = 250;
				}
				if (bpmVal <= 40)
				{
					bpmVal = 40;
				}

				tempoTime = (uint16_t)((float)(60000.f/bpmVal)+0.5f);
				if(tempoTime > 4000) tempoTime = 4000;
				SetTapTemmpoVal(tempoTime);
			}
			break;

		case PRESENT_CTRL_FUN:
			{
				MidiSetCtrlFunc(midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case SAVE_CTRL:
			{
				MidiSavePresent(midiCmd->MidiCmdData_p[DATA_MSB+1]);
			}
			break;

		case GLOBAL_USB_AUDIO_L:
			{
				SetUSBAudioRecSelect(0,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_USB_AUDIO_R:
			{
				SetUSBAudioRecSelect(1,midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case MIDI_ACK_DATA:
			{
				SendDataBuff[0] = 1;
				SysExRequestSend(midiAddr,SendDataBuff,1);
			}
			break;

		case PRESENT_DATA_START:
		case CURRENT_DATA_START:
			{
				TransSize = (midiCmd->MidiCmdData_p[DATA_MSB+4]*128)+(midiCmd->MidiCmdData_p[DATA_MSB+5]);
				PresentDataSize = (midiCmd->MidiCmdData_p[DATA_MSB+2]*128)+(midiCmd->MidiCmdData_p[DATA_MSB+3]);
				PresentPackNum =(PresentDataSize%TransSize>0)?
								PresentDataSize/TransSize+1:
								PresentDataSize/TransSize;
				PresentCurentNum = 0;

				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
				SendDataBuff[2] = 1;

				midiAddr = (midiAddr == PRESENT_DATA_START)?
										PRESENT_START_ACK:
										CURRENT_START_ACK;

				SysExRequestSend(midiAddr,SendDataBuff,3);
			}
			break;

		case PRESENT_DATA_TRANS:
		case CURRENT_DATA_TRANS:
			{
				uint16_t i,current,readsize;

				current = (midiCmd->MidiCmdData_p[DATA_MSB+2]*128)+(midiCmd->MidiCmdData_p[DATA_MSB+3]);
				if(current < (PresentPackNum - 1))
				{
					readsize = TransSize;
				}
				else
				{
					readsize = (PresentDataSize%TransSize>0)?
								PresentDataSize%TransSize:
								PRESENT_SEND_SIZE;
				}

				for(i = 0;i<readsize;i++)
				{
					MidiIRPatchDataBuff[(current*TransSize)+i] = midiCmd->MidiCmdData_p[DATA_MSB+4+i];				
				}

				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
				SendDataBuff[2] = current/128;
				SendDataBuff[3] = current%128;
				SendDataBuff[4] = 1;

				midiAddr = (midiAddr == PRESENT_DATA_TRANS)?
										PRESENT_TRANS_ACK:
										CURRENT_TRANS_ACK;

				SysExRequestSend(midiAddr,SendDataBuff,5);
			}
			break;

		case CURRENT_DATA_END:
		case PRESENT_DATA_END:
			{
				uint16_t dataLen,i;
				uint8_t crc;
				uint8_t res=0;
				dataLen = PresetAddSize*2;
				crc = 0;

				for(i=0;i < dataLen;i++)
				{
					crc += MidiIRPatchDataBuff[i];
				}

				if(crc == ((MidiIRPatchDataBuff[dataLen] <<4) | (MidiIRPatchDataBuff[dataLen+1])))
				{
					PresetEffective(MidiIRPatchDataBuff);

					res = 1;

					midiAddr = (midiAddr == CURRENT_DATA_END)?
											CURRENT_END_ACK:
											PRESENT_END_ACK;
				}
				else
				{
					res = 0;

					midiAddr = (midiAddr == CURRENT_DATA_END)?
											CURRENT_END_ACK:
											PRESENT_END_ACK;
				}

				SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
				SendDataBuff[2] = PresentPackNum/128;
				SendDataBuff[3] = PresentPackNum%128;
				SendDataBuff[4] = res;

				SysExRequestSend(midiAddr,SendDataBuff,5);
			}
			break;

		case CURRENT_START_ACK:
		case PRESENT_START_ACK:
		case PRESENT_TRANS_ACK:
		case CURRENT_TRANS_ACK:
			{
				uint32_t addr;
				uint16_t current,i=0,readsize;

				if(midiAddr == PRESENT_START_ACK || midiAddr == CURRENT_START_ACK)
				{
					current = 0;
					midiAddr = (midiAddr == PRESENT_START_ACK)?
											PRESENT_DATA_TRANS:
											CURRENT_DATA_TRANS;
				}
				else
				{
					if(midiCmd->MidiCmdData_p[DATA_MSB+4])
						PresentCurentNum += 1;
					current =  PresentCurentNum;

					midiAddr = (midiAddr == PRESENT_TRANS_ACK)?
											PRESENT_DATA_TRANS:
											CURRENT_DATA_TRANS;
				}

				if(PresentPackNum <= current)
				{
					SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
					SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
					SendDataBuff[2] = PresentPackNum/128;
					SendDataBuff[3] = PresentPackNum%128;

					addr = (midiAddr == PRESENT_DATA_TRANS)?
										PRESENT_DATA_END :
										CURRENT_DATA_END;
					SysExRequestSend(addr,SendDataBuff,4);
				}
				else
				{
					SendDataBuff[0] = midiCmd->MidiCmdData_p[DATA_MSB];
					SendDataBuff[1] = midiCmd->MidiCmdData_p[DATA_MSB+1];
					SendDataBuff[2] = current/128;
					SendDataBuff[3] = current%128;

					if(current < (PresentPackNum - 1))
					{
						readsize = PRESENT_SEND_SIZE;
					}
					else
					{
						readsize = (PresentDataSize%PRESENT_SEND_SIZE>0)?
									PresentDataSize%PRESENT_SEND_SIZE:
									PRESENT_SEND_SIZE;
					}

					for(i=0;i<readsize;i++)
					{                  
						SendDataBuff[4+i] = MidiIRPatchDataBuff[PRESENT_SEND_SIZE*current + i];
					}

					SysExRequestSend(midiAddr,SendDataBuff,readsize+4);
				}
			}
			break;

		case PRESENT_ALGOR_SEQUENCE:
			{
				for(uint8_t i=0;i<9;i++)
				{
					DealVaule16[i] = midiCmd->MidiCmdData_p[DATA_MSB+i];
				}
				SetAlgorProcessSequence((uint8_t *)DealVaule16);
			}
			break;

		case GLOBAL_CAB_ISOLATE:
			{
				uint16_t cabL = 0,cabR = 0;
				cabL = midiCmd->MidiCmdData_p[DATA_MSB]<<8;
				cabR = midiCmd->MidiCmdData_p[DATA_MSB+1];
				DealVaule16[0] = cabL|cabR;
				SetNoCAB_Isolate(DealVaule16[0]);
			}
			break;

		case GLOBAL_BANK_PRESELE_FLAG:
			{
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SetBankPreSeleFlag(DealVaule16[0]);
			}
			break;

		case GLOBAL_EXP2_CONNECT_TYPE:
			{
				DealVaule16[0] = midiCmd->MidiCmdData_p[DATA_MSB];
				SetEXP2ConnectType(DealVaule16[0]);
			}
			break;

		case DELET_IR_FILE:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] <= (USER_IR_NUM_MAX - USER_IR_NUM_MIN))
				{
					DeleteUserIRWav(midiCmd->MidiCmdData_p[DATA_MSB] + USER_IR_NUM_MIN);
					GetAlgor(IR_CAB_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
					SetIRWavNum(midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN,ModuleOffon);
					SetAlgor(IR_CAB_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[IR_CAB_ALGOR_NUM], ModuleOffon);
					SetImportIR(1);
				}
			}
			break;

		case IR_RENAME:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] < (USER_IR_NUM_MAX - USER_IR_NUM_MIN))
				{
					uint8_t file;

					file = midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN;

					ReadFlashIRData(file, &IRWav);

					for(uint8_t i=0;i<(IR_NAME_MAX_NUM>>2);i++)
					{
						temp1 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 1];
						temp2 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 2];
						temp3 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 3];
						temp4 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 4];

						IRWav.IRName[i] = 	(temp1<<0)|(temp2<<8)|(temp3<<16)|(temp4<<24);
					}

					WriteUserFlashIRData(midiCmd->MidiCmdData_p[DATA_MSB]+USER_IR_NUM_MIN, &IRWav);
					SetImportIR(1);
				}
			}
			break;
		case DELET_CLONE_FILE:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] < (CLONE_NAM_MAX_NUM))
				{
					DeleteUserCloneNam(midiCmd->MidiCmdData_p[DATA_MSB]);
					if(midiCmd->MidiCmdData_p[DATA_MSB] <= FX_CLONE_NUM_MAX)
					{
						GetAlgor(FX1_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
						SetCloneNamNum(FX1_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(FX1_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN)),ModuleOffon);

						SetAlgor(FX1_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[FX1_ALGOR_NUM], ModuleOffon);
						GetAlgor(FX2_DRV_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
						SetCloneNamNum(FX2_DRV_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(FX2_DRV_ALGOR_AMOUNT - AMP_CLONE_NUM_MIN)),ModuleOffon);

						SetAlgor(FX2_DRV_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[FX2_DRV_ALGOR_NUM], ModuleOffon);
					}
					if(midiCmd->MidiCmdData_p[DATA_MSB] >= AMP_CLONE_NUM_MIN)
					{
						GetAlgor(AMP_ALGOR_NUM, &ModuleAlgor, &ModuleOffon);
						SetCloneNamNum(AMP_ALGOR_NUM,(midiCmd->MidiCmdData_p[DATA_MSB]+(AMP_ALGOR_AMOUNT - CLONE_NAM_MAX_NUM)),ModuleOffon);

						SetAlgor(AMP_ALGOR_NUM, HardwareParamter.PresetPara.LoadAlgorNum[AMP_ALGOR_NUM], ModuleOffon);
					}
					SetImportToneClone(1);
				}
			}
			break;
		case CLONE_RENAME:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] < (CLONE_NAM_MAX_NUM))
				{
					uint8_t file;

					file = midiCmd->MidiCmdData_p[DATA_MSB];

					ReadFlashCloneData(file, &CloneNam);

					for(uint8_t i=0;i<(CLONE_NAME_MAX_NUM>>2);i++)
					{
						temp1 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 1];
						temp2 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 2];
						temp3 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 3];
						temp4 = midiCmd->MidiCmdData_p[DATA_MSB + (i*4) + 4];

						CloneNam.CloneName[i] = (temp1<<0)|(temp2<<8)|(temp3<<16)|(temp4<<24);
					}

					WriteUserFlashCloneData(midiCmd->MidiCmdData_p[DATA_MSB], &CloneNam);
					SetImportToneClone(1);
				}
			}
			break;

		case USB_INPUT_GAIN:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] <= 40)
				{
					SetUSB_INGain(midiCmd->MidiCmdData_p[DATA_MSB]);
				}
			}
			break;

		case PRESENT_CTRL_LED:
			SetCTRL_ModeLED(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case PRESENT_EXP_TARGET:
			SetEXPControlTarget(midiCmd->MidiCmdData_p[DATA_MSB], midiCmd->MidiCmdData_p[DATA_MSB+1]);
			break;

		case GLOBAL_DREAM_LOOPER_SYNC:
			SetDreamLoopSync(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_NAME_NUM_SEL:
			SetNameNumSel(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_USB_OUT_GAIN:
			SetUSBOut_Gain(midiCmd->MidiCmdData_p[DATA_MSB]);
			break;

		case GLOBAL_MIDI_SKINTYPE:
			{
				SetSkin(midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_MIDI_LANGUAGETYPE:
			{
				Setlanguagetype( midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_MIDI_LOOPERFS1_FUNC:
		case GLOBAL_MIDI_LOOPERFS2_FUNC:
		case GLOBAL_MIDI_LOOPERFS3_FUNC:
		case GLOBAL_MIDI_LOOPERFS4_FUNC:
			{
				if(midiCmd->MidiCmdData_p[DATA_MSB] < 4)
					SetLooperFS_Fun(midiAddr - GLOBAL_MIDI_LOOPERFS1_FUNC, midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_MIDI_BPM_SYNC:
			{
				SetBpmSync(midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_EQ_ONOFF:
			{
				SetEQOnOff(midiCmd->MidiCmdData_p[DATA_MSB]);
			}
			break;

		case GLOBAL_EQ_PARA:
			{
				uint16_t para;
				para = midiCmd->MidiCmdData_p[DATA_MSB+1]*128+midiCmd->MidiCmdData_p[DATA_MSB+2];
				SetGlobalEQPara(midiCmd->MidiCmdData_p[DATA_MSB],para);
			}
			break;

		default:break;
	}
}

uint8_t CurveExp1[256] = {
0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,
3,3,4,4,4,4,4,4,4,5,5,5,5,5,5,5,6,6,6,6,6,7,7,7,7,7,7,8,8,8,8,8,
9,9,9,9,10,10,10,10,11,11,11,11,11,12,12,
12,13,13,13,13,14,14,14,15,15,15,15,16,16,16,17,
17,17,18,18,19,19,19,20,20,20,21,21,22,22,23,23,
23,24,24,25,25,26,26,27,27,28,28,29,29,30,30,31,
31,32,32,33,34,34,35,35,36,37,37,38,39,39,40,41,
41,42,43,44,44,45,46,47,48,48,49,50,51,52,53,54,
54,55,56,57,58,59,60,61,62,63,64,65,67,68,69,70,
71,72,73,75,76,77,78,80,81,82,84,85,86,88,89,91,
92,94,95,97,98,100,102,103,105,107,108,110,112,114,116,117,
119,121,123,125,127,129,131,134,136,138,140,142,145,147,149,152,
154,157,159,162,164,167,169,172,175,178,180,183,186,189,192,195,
198,202,205,208,211,215,218,221,225,229,232,236,240,243,247,251,255,255
};

uint8_t CurveLog1[256] = {
0,32,51,64,74,82,89,96,101,106,110,114,118,121,125,128,130,133,135,138,140,
142,144,146,148,150,152,153,155,156,158,159,161,162,164,165,166,167,168,170,
171,172,173,174,175,176,177,178,179,180,181,182,183,183,184,185,186,187,188,188,189,190,
191,191,192,193,193,194,195,195,196,197,197,198,199,199,200,200,
201,202,202,203,203,204,204,205,205,206,206,207,207,208,208,209,209,210,210,
211,211,212,212,213,213,214,214,214,215,215,216,216,217,217,217,218,218,219,219,219,220,
220,221,221,221,222,222,222,223,223,224,224,224,225,225,225,226,226,226,227,227,227,228,
228,228,229,229,229,230,230,230,230,231,231,231,232,232,232,233,233,233,233,234,234,234,
235,235,235,235,236,236,236,236,237,237,237,238,238,238,238,239,239,239,239,240,240,240,240,
241,241,241,241,242,242,242,242,243,243,243,243,243,244,244,244,244,245,245,245,245,245,246,
246,246,246,247,247,247,247,247,248,248,248,248,248,249,249,249,249,249,250,
250,250,250,250,251,251,251,251,251,252,252,252,252,252,253,253,253,253,253,
254,254,254,254,254,254,255,255,255,
};
