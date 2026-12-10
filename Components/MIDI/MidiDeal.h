/*
 * 定义 MIDI 命令与数据字段，并声明控制消息和 SysEx 请求的处理接口。
 * Defines MIDI commands and data fields and declares the handlers for control messages and SysEx requests.
 */

#ifndef _MIDIDEAL_H_
#define _MIDIDEAL_H_

#include "MidiProcess.h"
#include "audio.h"
#include "SyncTab.h"

#define MAX_PASSWORD_LEN	60
typedef struct {
	__IO uint8_t SoftwareID[MAX_PASSWORD_LEN];
	__IO uint8_t SoftwarePassword[MAX_PASSWORD_LEN];
	__IO uint8_t SoftwareDecode[MAX_PASSWORD_LEN];
	__IO uint32_t FomerPassword;
}Password_t;

extern Password_t Password;

#define PC_DATA    0XC0
#define CC_DATA    0XB0
#define SYSEX_DATA 0XF0

#define DEVICE_QUERY         0x01
#define SENDER_LOCARION_INFO 0x7f
#define SENDER_HEADER        0x02 
#define ACK_NCK              0x03 
#define SEND_DATA_PACKETS    0x04
#define SEND_EOF             0x05
#define SEND_END             0x06
#define GET_DRIVE_ID         0x07
#define SEND_DECODE_DATA     0x08
#define DRIVE_JUMP           0x09

#define CC_BANK_SELECT    	0x00

#define DATA_REQUEST 		0x11
#define DATA_SEND    		0x12

#define BANK_MSB               	0
#define PATCH_VOLUME           	7
#define VOLUME_EXP_POSITION    	8
#define EXP_1                   11
#define EXP_1_ONOFF            	13
#define KNOB_1_MSB             	16
#define KNOB_1_LSB             	17
#define KNOB_2_MSB             	18
#define KNOB_2_LSB             	19
#define KNOB_3_MSB             	20
#define KNOB_3_LSB             	21
#define BANK_DEL               	22
#define BANK_ADD               	23
#define PATCH_DEL              	24
#define PATCH_ADD              	25
#define BANK_PRE_DEL            26
#define BANK_PRE_ADD            27
#define FX1_MODULE_ONOFF       	48
#define FX2_MODULE_ONOFF       	49
#define AMP_MODULE_ONOFF       	50
#define NR_MODULE_ONOFF        	51
#define CAB_MODULE_ONOFF       	52
#define EQ_MODULE_ONOFF        	53
#define FX3_MODULE_ONOFF       	54
#define DLY_MODULE_ONOFF       	55
#define RVB_MODULE_ONOFF       	56
#define TUNER_ONOFF            	57
#define DRUM_SCREEN_ONOFF      	58
#define DRUM_PLAY_STOP         	59
#define DRUM_STYLE             	60
#define DRUM_VOLUME            	61
#define LOOPER_SCREEN_ONOFF    	62
#define LOOPER_REC_OVERDUB     	63
#define LOOPER_PLAY_STOP       	64
#define LOOPER_SPEED           	65
#define LOOPER_PLAY_BACK       	66
#define LOOPER_UNDO_REDO       	67
#define LOOPER_CLEAR           	68
#define LOOPER_REC_LEVEL       	69
#define LOOPER_LOOP_LEVEL      	70
#define LOOPER_PRE_POST        	71
#define CTRL_ONOFF             	72
#define TEMPO_MSB              	73
#define TEMPO_LSB              	74
#define TAP_TEMPO              	75
#define DRUM_TEMPO_H            78
#define DRUM_TEMPO_L            79
#define CTRL1_SWITCH            85
#define CTRL2_SWITCH            86
#define CTRL3_SWITCH            87
#define CTRL4_SWITCH            88
#define SCREEN_LOCK_UNLOCK     	0x4c

#define INFO_STATE             	0X00
#define SYSEX_ID               	0X01
#define DEVID                  	0X03
#define PRODUCT_ID             	0X04
#define COMMAND_ID             	0X08
#define ADDR_MSB               	0X09
#define DATA_MSB               	0X0d
#define END_DATA               	0X12

#define CTRL_FX1              	0x00000000
#define CTRL_FX2              	0x00000001
#define CTRL_AMP              	0x00000002
#define CTRLl_NR               	0x00000003
#define CTRL_CAB               	0x00000004
#define CTRL_EQ                	0x00000005
#define CTRL_FX3               	0x00000006
#define CTRL_DLY               	0x00000007
#define CTRL_RVB               	0x00000008
#define SYS_CTRL_ONOFF         	0x00000009

#define EXP1_TARGET1            0x00000100
#define EXP1_TARGET2            0x00000103
#define EXP1_TARGET3            0x00000106
#define EXP1_TARGET4            0x00000109

#define EXP1_EXPRESSION_MIN_1   0x00000200
#define EXP1_EXPRESSION_MAX_1   0x00000201
#define EXP1_EXPRESSION_CURVE_1 0x00000202
#define EXP1_EXPRESSION_MIN_2   0x00000203
#define EXP1_EXPRESSION_MAX_2   0x00000204
#define EXP1_EXPRESSION_CURVE_2 0x00000205
#define EXP1_EXPRESSION_MIN_3   0x00000206
#define EXP1_EXPRESSION_MAX_3   0x00000207
#define EXP1_EXPRESSION_CURVE_3 0x00000208
#define EXP1_EXPRESSION_MIN_4   0x00000209
#define EXP1_EXPRESSION_MAX_4   0x0000020a
#define EXP1_EXPRESSION_CURVE_4 0x0000020b
#define EXP1_VOLUME_MIN         0x0000020c
#define EXP1_VOLUME_MAX         0x0000020d
#define EXP1_VOLUME_CURVE       0x0000020e
#define SYS_EXP1_ONOFF       			0x0000020f

#define EXP2_TARGET1   			0x00000300
#define EXP2_TARGET2   			0x00000303
#define EXP2_TARGET3   			0x00000306
#define EXP2_TARGET4   			0x00000309

#define EXP2_EXPRESSION_MIN_1   0x00000400
#define EXP2_EXPRESSION_MAX_1   0x00000401
#define EXP2_EXPRESSION_CURVE_1 0x00000402
#define EXP2_EXPRESSION_MIN_2   0x00000403
#define EXP2_EXPRESSION_MAX_2   0x00000404
#define EXP2_EXPRESSION_CURVE_2 0x00000405
#define EXP2_EXPRESSION_MIN_3   0x00000406
#define EXP2_EXPRESSION_MAX_3   0x00000407
#define EXP2_EXPRESSION_CURVE_3 0x00000408
#define EXP2_EXPRESSION_MIN_4   0x00000409
#define EXP2_EXPRESSION_MAX_4   0x0000040a
#define EXP2_EXPRESSION_CURVE_4 0x0000040b
#define EXP2_SETTINGS_POLARITY  0x0000040c
#define EXP2_CONNECT  					0x0000040d

#define SOFTWARE_STATE    		0x00000500
#define SOFTWARE_SYNC     		0x00000501
#define SOFTWARE_JUMP     		0x00000502

#define MIDI_TUNER_REF_PITCH    0x00010000
#define MIDI_TUNER_MODE         0x00010001
#define MIDI_TUNER_ONOFF        0x00010002

#define SYS_DRUM_SCREEN_ONOFF  	0x00010100
#define SYS_DRUM_PLAY_STOP      0x00010101
#define SYS_DRUM_STYLE          0x00010102
#define SYS_DRUM_VOLUME         0x00010103

#define GLOBAL_INPUT        	0x00020000
#define GLOBAL_OUTPUT_UNBAL 	0x00020010
#define GLOBAL_OUTPUT_BAL   	0x00020011
#define GLOBAL_OUTPUT_MODE  	0x00020012
#define GLOBAL_TEMPO        	0x00020020

#define GLOBAL_FS1_TAP      	0x00020100
#define GLOBAL_FS1_HOLD     	0x00020101
#define GLOBAL_FS2_TAP      	0x00020102
#define GLOBAL_FS2_HOLD     	0x00020103
#define GLOBAL_FS3_TAP      	0x00020104
#define GLOBAL_FS3_HOLD     	0x00020105
#define GLOBAL_FS4_TAP      	0x00020106
#define GLOBAL_FS4_HOLD     	0x00020107
#define GLOBAL_FS1_2        	0x00020108
#define GLOBAL_FS2_3        	0x00020109
#define GLOBAL_FS3_4        	0x0002010A

#define GLOBAL_KNOB1_TARGET 	0x00020200
#define GLOBAL_KNOB2_TARGET 	0x00020300
#define GLOBAL_KNOB3_TARGET 	0x00020400

#define GLOBAL_BRIGHTNESS   	0x00020600
#define GLOBAL_CONTRAST     	0x00020601
#define GLOBAL_MIDI_CHANNEL 	0x00020602

#define PRESENT_VOLUME       	0x00020603
#define GLOBAL_PATCH        	0x00020604
#define PRESENT_TEMPO_TIME    	0x00020605
#define PRESENT_CTRL_FUN      	0x00020606
#define SAVE_CTRL           	0x00020607
#define SYS_FACTORY          	0x00020608
#define SYS_CTRL_TAP_FLAG   	0x00020609

#define GLOBAL_USB_AUDIO_L    	0x0002060A 
#define GLOBAL_USB_AUDIO_R    	0x0002060B 
#define GLOBAL_NOCAB_ONOFF    	0x0002060C 

#define GLOBAL_MACHINE_TYPE  	0x00020113

#if(DEV_TYPE == DEV_TYPE_AMPERO_MINI)
#define MACHINE_TYPE     		5
#endif

#define GLOBAL_DREAM_LOOPER_SYNC  	0x00020110
#define GLOBAL_NAME_NUM_SEL     	0x00020111
#define GLOBAL_USB_OUT_GAIN      	0x00020112

#define PRESENT_EXP_TARGET 				0x00020624

#define PRESENT_CTRL_LED 					0x00020623

#define PRESENT_ALGOR_SEQUENCE 		0x0002060D

#define GLOBAL_CAB_ISOLATE				0x0002060E
#define GLOBAL_BANK_PRESELE_FLAG	0x0002060F
#define GLOBAL_EXP2_CONNECT_TYPE	0x00020610
#define USB_INPUT_GAIN       			0x00020611

#define GLOBAL_EXTER_FS_L_TAP				0x0002010B
#define GLOBAL_EXTER_FS_L_HOLD			0x0002010C
#define GLOBAL_EXTER_FS_R_TAP				0x0002010D
#define GLOBAL_EXTER_FS_R_HOLD			0x0002010E
#define GLOBAL_EXTER_FS_L_AND_R_TAP	0x0002010F

#define GLOBAL_MIDI_SKINTYPE			  0x00020120
#define GLOBAL_MIDI_LANGUAGETYPE		0x00020121
#define GLOBAL_MIDI_LOOPERFS1_FUNC	0x00020122
#define GLOBAL_MIDI_LOOPERFS2_FUNC	0x00020123
#define GLOBAL_MIDI_LOOPERFS3_FUNC	0x00020124
#define GLOBAL_MIDI_LOOPERFS4_FUNC	0x00020125
#define GLOBAL_MIDI_BPM_SYNC				0x00020126

#define GLOBAL_EQ_ONOFF				0x00020127
#define GLOBAL_EQ_PARA				0x00020128

#define IR_RENAME         		0x00020620
#define DELET_IR_FILE       	0x00020621

#define CLONE_RENAME         	0x00020520
#define DELET_CLONE_FILE       	0x00020521

#define MIDI_CLONE_DATA     0x00020500
#define MIDI_IR_DATA      	0x00020700
#define MIDI_PRESENT_DATA 	0x00020800
#define MIDI_GLOBAL_DATA  	0x00020900
#define MIDI_RUNING_DATA  	0x00020A00
#define MIDI_ACK_DATA     	0x00020b00

#define PRESENT_DATA_START 	0x00020c00
#define PRESENT_START_ACK  	0x00020d00
#define PRESENT_DATA_TRANS 	0x00020e00
#define PRESENT_TRANS_ACK  	0x00020f00
#define PRESENT_DATA_END   	0x00021000
#define PRESENT_END_ACK    	0x00021100

#define CURRENT_DATA_START 	0x00021200
#define CURRENT_START_ACK  	0x00021300
#define CURRENT_DATA_TRANS 	0x00021400
#define CURRENT_TRANS_ACK  	0x00021500
#define CURRENT_DATA_END   	0x00021600
#define CURRENT_END_ACK    	0x00021700

#define UPATCH_NAME_1  		0x10000000
#define UPATCH_NAME_2  		0x10000002
#define UPATCH_NAME_3  		0x10000004
#define UPATCH_NAME_4  		0x10000006
#define UPATCH_NAME_5  		0x10000008
#define UPATCH_NAME_6  		0x1000000A
#define UPATCH_NAME_7  		0x1000000C
#define UPATCH_NAME_8  		0x1000000E
#define UPATCH_NAME_9  		0x10000010
#define UPATCH_NAME_10 		0x10000012
#define UPATCH_NAME_11 		0x10000014
#define UPATCH_NAME_12 		0x10000016
#define UPATCH_NAME_13 		0x10000018
#define UPATCH_NAME_14 		0x1000001A
#define UPATCH_NAME_15 		0x1000001C
#define UPATCH_NAME_16 		0x1000001E

#define UFX1_MODULE_ONOFF 	0x10010000
#define UFX1_TYPE          	0x10010001
#define UFX1_PARAMETERS    	0x10010002

#define UFX2_MODULE_ONOFF 	0x10020000
#define UFX2_TYPE          	0x10020001
#define UFX2_PARAMETERS    	0x10020002

#define UAMP_MODULE_ONOFF 	0x10030000
#define UAMP_TYPE          	0x10030001
#define UAMP_PARAMETERS    	0x10030002

#define UNR_MODULE_ONOFF  	0x10040000
#define UNR_TYPE           	0x10040001
#define UNR_PARAMETERS     	0x10040002

#define UCAB_MODULE_ONOFF 	0x10050000
#define UCAB_TYPE          	0x10050001
#define UCAB_PARAMETERS    	0x10050002

#define UEQ_MODULE_ONOFF  	0x10060000
#define UEQ_TYPE           	0x10060001
#define UEQ_PARAMETERS     	0x10060002

#define UFX3_MODULE_ONOFF 	0x10070000
#define UFX3_TYPE          	0x10070001
#define UFX3_PARAMETERS    	0x10070002

#define UDLY_MODULE_ONOFF 	0x10080000
#define UDLY_TYPE          	0x10080001
#define UDLY_PARAMETERS    	0x10080002

#define URVB_MODULE_ONOFF 	0x10090000
#define URVB_TYPE          	0x10090001
#define URVB_PARAMETERS    	0x10090002

#define FPATCH_NAME_1  		0x20000000
#define FPATCH_NAME_2  		0x20000002
#define FPATCH_NAME_3  		0x20000004
#define FPATCH_NAME_4  		0x20000006
#define FPATCH_NAME_5  		0x20000008
#define FPATCH_NAME_6  		0x2000000A
#define FPATCH_NAME_7  		0x2000000C
#define FPATCH_NAME_8  		0x2000000E
#define FPATCH_NAME_9  		0x20000010
#define FPATCH_NAME_10 		0x20000012
#define FPATCH_NAME_11 		0x20000014
#define FPATCH_NAME_12 		0x20000016
#define FPATCH_NAME_13 		0x20000018
#define FPATCH_NAME_14 		0x2000001A
#define FPATCH_NAME_15 		0x2000001C
#define FPATCH_NAME_16 		0x2000001E

#define FFX1_MODULE_ONOFF 	0x20010000
#define FFX1_TYPE          	0x20010001
#define FFX1_PARAMETERS    	0x20010002

#define FFX2_MODULE_ONOFF 	0x20020000
#define FFX2_TYPE          	0x20020001
#define FFX2_PARAMETERS    	0x20020002

#define FAMP_MODULE_ONOFF 	0x20030000
#define FAMP_TYPE          	0x20030001
#define FAMP_PARAMETERS    	0x20030002

#define FNR_MODULE_ONOFF  	0x20040000
#define FNR_TYPE           	0x20040001
#define FNR_PARAMETERS     	0x20040002

#define FCAB_MODULE_ONOFF 	0x20050000
#define FCAB_TYPE          	0x20050001
#define FCAB_PARAMETERS    	0x20050002

#define FEQ_MODULE_ONOFF  	0x20060000
#define FEQ_TYPE           	0x20060001
#define FEQ_PARAMETERS     	0x20060002

#define FFX3_MODULE_ONOFF 	0x20070000
#define FFX3_TYPE          	0x20070001
#define FFX3_PARAMETERS    	0x20070002

#define FDLY_MODULE_ONOFF 	0x20080000
#define FDLY_TYPE          	0x20080001
#define FDLY_PARAMETERS    	0x20080002

#define FRVB_MODULE_ONOFF 	0x20090000
#define FRVB_TYPE          	0x20090001
#define FRVB_PARAMETERS    	0x20090002

typedef struct{
    uint8_t 	ExpModule;
    uint16_t 	ExpEffect;
    uint8_t 	ExpParam;
    uint8_t 	ExpMin;
    uint8_t 	ExpMax;
    uint8_t 	ExpCurve;
}Upload_EXP_t;

typedef struct{
    uint8_t 	ModuleState;
    uint16_t 	Effect;
    uint16_t 	Param[ALGOR_PARA_NUM];
}Upload_Effects_t;

typedef struct Upload_QuickAccessKnob
{
    uint8_t 	ModuleID;
    uint16_t 	EffectID;
    uint8_t 	ParamID;
}Upload_QuickAccessKnob_t;

typedef struct{
	uint8_t Bank;
	uint8_t Patch;
	uint8_t DeleteState;
	uint8_t Volume;
	uint8_t PresetName[NAME_SIZE];

	uint8_t CtrlState;
	uint8_t Exp1State;

	uint8_t CtrlFX1;
	uint8_t CtrlFX2;
	uint8_t CtrlAMP;
	uint8_t CtrlNR;
	uint8_t CtrlCAB;
	uint8_t CtrlEQ;
	uint8_t CtrlFX3;
	uint8_t CtrlDLY;
	uint8_t CtrlRVB;
	uint8_t CTRL_Fun;
	uint8_t Exp1VolumnMin;
	uint8_t Exp1VolumnMax;
	uint8_t Exp1VolumnCurve;
	Upload_EXP_t 		Exps[8];
	Upload_Effects_t 	Modules[9];
	uint32_t 			TempoTime;
	Upload_QuickAccessKnob_t Knob[3];
	uint8_t		CtrlTapFlag;
	uint16_t 	AlgorSequence[DRUM_ALGOR_NUM];
	uint8_t		CtrlLED;

	uint8_t EXPTarget[EXP_NUM];

	uint8_t 	ReserveData[29];
}UploadPreset_t;

enum PresentAddr
{
	PresentAddrBank			=0	,
	PresentAddrPatch        	,
	PresentAddrDeleteState  	,
	PresentAddrVolume       	,
	PresentAddrPresetName   	,

	PresentAddrCtrlState 	=24	,
	PresentAddrExp1State 		,

	PresentAddrCtrlFX1   		,
	PresentAddrCtrlFX2   		,
	PresentAddrCtrlAMP   		,
	PresentAddrCtrlNR    		,
	PresentAddrCtrlCAB   		,
	PresentAddrCtrlEQ    		,
	PresentAddrCtrlFX3   		,
	PresentAddrCtrlDLY   		,
	PresentAddrCtrlRVB   		,
	PresentAddrCtrlFun   		,
	PresentAddrExp1VolumnMin   	,
	PresentAddrExp1VolumnMax   	,
	PresentAddrExp1VolumnCurve 	,

	PresentAddr1ExpModule		,
	PresentAddr1ExpEffect		,
	PresentAddr1ExpParam 	=42	,
	PresentAddr1ExpMin			,
	PresentAddr1ExpMax			,
	PresentAddr1ExpCurve		,

	PresentAddr2ExpModule		,
	PresentAddr2ExpEffect		,
	PresentAddr2ExpParam 	=49	,
	PresentAddr2ExpMin			,
	PresentAddr2ExpMax			,
	PresentAddr2ExpCurve		,

	PresentAddr3ExpModule		,
	PresentAddr3ExpEffect		,
	PresentAddr3ExpParam 	=56	,
	PresentAddr3ExpMin			,
	PresentAddr3ExpMax			,
	PresentAddr3ExpCurve		,

	PresentAddr4ExpModule		,
	PresentAddr4ExpEffect		,
	PresentAddr4ExpParam 	=63	,
	PresentAddr4ExpMin			,
	PresentAddr4ExpMax			,
	PresentAddr4ExpCurve		,

	PresentAddr5ExpModule		,
	PresentAddr5ExpEffect		,
	PresentAddr5ExpParam 	=70	,
	PresentAddr5ExpMin			,
	PresentAddr5ExpMax			,
	PresentAddr5ExpCurve		,

	PresentAddr6ExpModule		,
	PresentAddr6ExpEffect		,
	PresentAddr6ExpParam 	=77	,
	PresentAddr6ExpMin			,
	PresentAddr6ExpMax			,
	PresentAddr6ExpCurve		,

	PresentAddr7ExpModule		,
	PresentAddr7ExpEffect	    ,
	PresentAddr7ExpParam 	=84	,
	PresentAddr7ExpMin	     	,
	PresentAddr7ExpMax	      	,
	PresentAddr7ExpCurve	    ,

	PresentAddr8ExpModule		,
	PresentAddr8ExpEffect	    ,
	PresentAddr8ExpParam 	=91	,
	PresentAddr8ExpMin	      	,
	PresentAddr8ExpMax	      	,
	PresentAddr8ExpCurve	    ,

	PresentAddr1ModuleState    	,
	PresentAddr1Effect         	,
	PresentAddr1Param		=98	,

	PresentAddr2ModuleState	=128,
	PresentAddr2Effect         	,
	PresentAddr2Param		=131,

	PresentAddr3ModuleState	=161,
	PresentAddr3Effect         	,
	PresentAddr3Param		=164,

	PresentAddr4ModuleState	=194,
	PresentAddr4Effect         	,
	PresentAddr4Param		=197,

	PresentAddr5ModuleState	=227,
	PresentAddr5Effect         	,
	PresentAddr5Param		=230,

	PresentAddr6ModuleState	=260,
	PresentAddr6Effect         	,
	PresentAddr6Param		=263,

	PresentAddr7ModuleState	=293,
	PresentAddr7Effect         	,
	PresentAddr7Param		=296,

	PresentAddr8ModuleState	=326,
	PresentAddr8Effect         	,
	PresentAddr8Param		=329,

	PresentAddr9_moduleState=359,
	PresentAddr9_effect        	,
	PresentAddr9_param		=362,

	PresentAddrTempoTime	=392,

	PresentAddrModuleID1	=396,
	PresentAddrEffectID1		,
	PresentAddrParamID1		=399,

	PresentAddrModuleID2		,
	PresentAddrEffectID2		,
	PresentAddrParamID2		=403,

	PresentAddrModuleID3		,
	PresentAddrEffectID3		,
	PresentAddrParamID3		=407,

	PresetAddCtrlTapFlag		,

	PresetAddAlgorSequence	=409,
	PresetAddCtrlLED				=427,

	PresetAddEXP0Target 	= 428,
	PresetAddEXP1Target 	= 429,
	PresetVolPalPosition    = 430,
	PresetAddReserveData	= 431,

	PresetAddSize					= 459
};

enum GlobalAddr
{
	GlobalAddrTunerRefPitch = 0	,
	GlobalAddrTunerTurnModel	,

	GlobalAddrDrumPlayState 	,
	GlobalAddrDrumStyle				,
	GlobalAddrDrumVol					,

	GlobalAddrFirmwareVersion	,

	GlobalAddrInput			= 9	,
	GlobalAddrUnbalOutPut		,
	GlobalAddrBalOutPut			,
	GlobalAddrUnbalOutModel	,
	GlobalAddrDrumTempo			,

	GlobalAddrFS1Tap	= 15,
	GlobalAddrFS1Hold			,
	GlobalAddrFS2Tap			,	
	GlobalAddrFS2Hold			,
	GlobalAddrFS3Tap			,
	GlobalAddrFS3Hold			,
	GlobalAddrFS4Tap			,
	GlobalAddrFS4Hold			,
	GlobalAddrFS1Plus			,
	GlobalAddrFS2Plus			,
	GlobalAddrFS3Plus			,

	GlobalAddrBufferSize		,
	GlobalAddrBrightness		,
	GlobalAddrContrast			,
	GlobalAddrMidiChannel		,

	GlobalAddrCabState			,
	GlobalAddrUSBAudioL	=32	,
	GlobalAddrUSBAudioR			,
	GlobalAddrNocab					,

	GlobalAddrCABIsolate				,
	GlobalAddrBankPreSeleFlag=37,
	GlobalAddrEXP2ConnectType		,

	GlobalAddrExternalFSLClick	,
	GlobalAddrExternalFSLHold		,
	GlobalAddrExternalFSRClick	,
	GlobalAddrExternalFSRHold		,
	GlobalAddrExternalFSLAndFSRClick,

	GlobalAddrUSBInputGain			,

	GlobalAddrDreamLoopSync			,
	GlobalAddrNameNumSel				,
	GlobalAddrUSB_OUT_Gain			,

	GlobalSkinType,

	GlobalLanguageType,

	GlobalLooperFS1,
	GlobalLooperFS2,
	GlobalLooperFS3,
	GlobalLooperFS4,

	GlobalBpmSync,

	GlobalEqOnoff=53,
	GlobalEqPara1=54,
	GlobalEqPara2=56,
	GlobalEqPara3=58,
	GlobalEqPara4=60,
	GlobalEqPara5=62,
	GlobalEqPara6=64,
	GlobalEqPara7=66,
	GlobalEqPara8=68,

	GlobalAddrReserveData=70	,		

	GlobalAddrSize=100
};

#define CACHE_SIZE 512
#define PRESENT_SEND_SIZE 192

extern uint8_t KNOB_FUNC_PC_MCU[12];
extern uint8_t FS_FUNC_PC_MCU[FS_MAX_FUN];
extern uint8_t SendDataBuff[CACHE_SIZE];
extern uint8_t *BankNameStr;
extern uint8_t BankNameStr_t[NAME_SIZE];

void CCRequestSend(uint8_t type,uint8_t data);

void CCControlDeal(MidiCmd_t *midiCmd);

void SysExRequestDeal(MidiCmd_t *midiCmd);

void SysExSendDeal(MidiCmd_t *midiCmd);

void MidiUpdata(MidiCmd_t *midiCmd);

void SysExRequestSend(uint32_t addr,uint8_t *data,uint16_t len);

void MidiHeartbeat(void);
void EXP_MIDI_Process(uint16_t controlmidiValue, uint16_t EXP_Num);
#define DELPATCH 0
#define ADDPATCH 1
#define DELBANK  2
#define ADDBANK  3

#define UPWARD 0
#define DOWNWARD 1
void PatchChange(uint8_t mode,uint8_t direction);

void MidiSetTempo(uint8_t BPM);

void CCKnobDeal(uint8_t addr,uint8_t vaule);

void MidiSetVolume(uint8_t vol);

void MidiExpOnOff(uint8_t onoff);

void MidiSetModuleONOFF(uint8_t moudule,uint16_t onoff);

#endif
