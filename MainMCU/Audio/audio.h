/*
 * 声明预设、音频状态和效果参数的读写与控制接口。
 * Declares interfaces for reading and updating presets, audio state and effect parameters.
 */

#ifndef __AUDIO_H
#define __AUDIO_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"
#include "MemoryAllocationFunDeclar.h"
#include "dsp_realtime_control.h"
#include "FlashDataProcess.h"
#include "board_gpio.h"
#include "dsp_realtime_control.h"

#include "algorithmParaNameConstData.h"

#include "algorithm_id_map.h"
#include "app_state_machine.h"
#include "drum.h"
#include "global_eq_parameters.h"

#include "assert_handler.h"
#include "diagnostic_dialog.h"
#include "dsp_overload_warning.h"

typedef struct {
	uint32_t GlobalSavetime;
	uint32_t SendToPC_Flag;
}StructAudio_t;

extern StructAudio_t StructAudio;

void AudioInit(HardwareParamter_t *HardwareParamter, Fun_t Fun);

void AlogParaPro_1ms(void);
void WorkState(uint8_t State);
uint8_t GetWorkState(void);
void SetAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON);
void GetAlgor(uint16_t AlgorType, uint16_t *Algor, uint16_t *OFFON);
void GetIRWavNum(uint16_t *IRWavNum);
void SetIRWavNum(uint16_t IRWavNum, uint16_t OFFON);
void SetCloneNamNum(uint16_t AlgorType,uint16_t CloneNamNum, uint16_t OFFON);
void AlgorOFFON(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON);
void GetAlgorOFFON(uint16_t *ModelOFFON);
uint8_t PresetParaChange(PresetPara_t *PresetData);
void SetPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t para);
void FillPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t para, uint16_t *ADSPSharePara);
void GetPara(uint16_t Paratype, uint16_t Effect, uint16_t ParaNum, uint16_t *para);
void GetPalVol(uint16_t *Vol);
void SetPalVol(uint16_t Vol);
void GetPatchVol(uint16_t *Vol);
void SetPatchVol(uint16_t Vol);

void GetVolEXPPositon(uint16_t *palPosition);
void SetVolEXPPositon(uint16_t palPosition);

void GetGlobalVol(uint16_t *Vol);
void SetGlobalVol(uint16_t Vol);
void GetKnobControl(uint8_t Knob, 
					uint16_t *Paratype, 
					uint16_t *Effect, 
					uint16_t *ParaNum);
void SetKnobControl(uint8_t Knob, 
					uint8_t Paratype, 
					uint16_t Effect, 
					uint16_t ParaNum);
uint32_t GetBankNum(void);
uint8_t *GetBankName(uint32_t bankNum);
void SetBankName(uint8_t *Name);
#ifdef AMPERO_FLEX_PRIMARY
uint8_t FlexPrimaryRecallFailed(void);
#endif
uint8_t ReadParaSet(uint8_t PresetNum, 
					uint8_t flag, 
					PresetPara_t *PresetPara);
uint8_t SavePara(uint8_t PresetNum);
void DeleteUserPatch(uint8_t PresetNum);
void DeleteUserIRWav(uint8_t IRNum);
uint16_t CheckUserIRWav(uint8_t IRNum);
void DeleteUserCloneNam(uint8_t CloneNum);
uint16_t CheckUserCloneNam(uint32_t CloneNum);

uint16_t CheckUserPatch(uint8_t PresetNum);

uint32_t ClearUserParaInit(void);
uint32_t ClearUserPara(void);
void ClearComplete(HardwareParamter_t *HardwareParamter);

void GetTunerONOFF(uint8_t *TunerONOFF);
void TunerONOFF(uint8_t TunerONOFF);
void GetTunerRefFre(uint16_t *Freq);
void SetTunerRefFre(uint16_t Freq);

void GetTunerMode(uint16_t *TunerMode);
void SetTunerMode(uint16_t TunerMode);

void GetTunerNote(uint16_t *Note);
void GetTunerNoteOffset(float *NoteOffset);
void GetTunerSharp(uint16_t *Sharp);

void GetDrumONOFF(uint8_t *DrumONOFF);
void DrumONOFF(uint8_t DrumONOFF);
void DrumPause(uint8_t DrumPause);
void GetDrumType(uint16_t *DrumType);
void SetDrumType(uint16_t DrumType);
void GetDrumBpmVal(uint16_t *BpmVal);
void SetDrumBpmVal(uint16_t BpmVal);
void GetDrumVol(uint16_t *DrumVol);
void SetDrumVol(uint16_t DrumVol);
void GetDrumPlayProgress(uint16_t *Progress);
void GetLoopPlayVol(uint16_t *LoopVol);
void SetLoopPlayVol(uint16_t LoopVol);
void GetLoopRecVol(uint16_t *LoopRecVol);
void SetLoopRecVol(uint16_t LoopRecVol);
void GetLoopPRE_POST(uint16_t *PRE_POST);
void SetLoopPRE_POST(uint16_t PRE_POST);
void GetLoopState(uint16_t *State, uint8_t is_from_dsp);
void SetLoopState(uint16_t State);

void GetTapTemmpoVal(uint16_t *TepTempoTime);
void SetTapTemmpoVal(uint16_t TepTempoTime);

void SetAlgorProcessSequence(uint8_t *Sequence);
void GetAlgorProcessSequence(uint8_t *Sequence);

void SetNoCAB_Isolate(uint16_t NoCAB_Isolate);
void GetNoCAB_Isolate(uint16_t *NoCAB_Isolate);

void SetBankPreSeleFlag(uint16_t BankPreSele);
void GetBankPreSeleFlag(uint16_t *BankPreSele);

void SetPreBankVal(uint16_t PreBankVal);
void GetPreBankVal(uint16_t *PreBankVal);

void SetUSB_INGain(uint16_t USB_IN_Gain);
void GetUSB_INGain(uint16_t *USB_IN_Gain);

void SetEXP2ConnectType(uint16_t EXP2ConnectType);
void GetEXP2ConnectType(uint16_t *EXP2ConnectType);

void UndoRedo(int flag);
void GetLoopPlaySpeed(uint16_t *Speed);
void SetLoopPlaySpeed(uint16_t Speed);
void GetLoopPlayOrder(uint16_t *Order);
void SetLoopPlayOrder(uint16_t Order);
void GetLoopPlayProgress(uint16_t *Progress, uint8_t is_from_dsp);
void GetLoopRecTime(uint16_t *Time);
void GetCTRL_TAP_Fun(uint16_t *CTRL_TAP_Fun);
void SetCTRL_TAP_Fun(uint16_t CTRL_TAP_Fun);

void GetCTRLMode(uint16_t *CTRLMode);
void SetCTRLMode(uint16_t *CTRLMode);

void GetCTRLModeBit(uint8_t CTRMModeNum, uint16_t *CTRLMode);
void SetCTRLModeBit(uint8_t CTRMModeNum, uint16_t *CTRLMode);

void GetCTRL_Fun(uint16_t *CTRL_Fun);
void SetCTRL_Fun(uint16_t CTRL_Fun);

void GetCTRL_ModeLED(uint16_t *CTRL_ModeLED);
void SetCTRL_ModeLED(uint16_t CTRL_ModeLED);

void GetCTRL2_FS(uint16_t *CTRL2_FS);
void SetCTRL2_FS(uint16_t CTRL2_FS);

void GetCTRL3_FS(uint16_t *CTRL3_FS);
void SetCTRL3_FS(uint16_t CTRL3_FS);

void GetEXPControlTarget(uint16_t EXP_Num, uint16_t *EXPTarget);

void SetEXPControlTarget(uint16_t EXP_Num, uint16_t EXPTarget);

void set_pedal_algo_target(uint16_t which_pedal,
						   uint8_t target_index,
						   uint16_t algo_type_index,
						   uint16_t algo_index,
						   uint16_t para_index);

void GetEXPControlAlgorTarget(uint16_t EXP_Num, uint16_t *Paratype, uint16_t *Effect, uint16_t *ParaNum);
void SetEXPControlAlgorTarget(uint16_t EXP_Num, uint16_t *Paratype, uint16_t *Effect, uint16_t *ParaNum);
void GetEXPAlgorControlPara(uint16_t EXP_Num, 
							uint16_t EXPControlType,
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Curve);
void SetEXPAlgorControlPara(uint16_t EXP_Num, 
							uint16_t EXPControlType, 
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Curve);

void GetEXPCalibrationMinMax(uint16_t EXP_Num, 
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Trigger);
void SetEXPCalibrationMinMax(uint16_t EXP_Num, 
							uint16_t Min, 
							uint16_t Max, 
							uint16_t Trigger);
void SaveEXPCalibrationData(void);

void GetInputGain(uint16_t *Gain);
void SetInputGain(uint16_t Gain);
void GetUnbalOutputGain(uint16_t *Gain);
void SetUnbalOutputGain(uint16_t Gain);
void GetBalOutputGain(uint16_t *Gain);
void SetBalOutputGain(uint16_t Gain);
void GetUnbalOutputCABState(uint16_t *CABState);
void SetUnbalOutputCABState(uint16_t CABState);
void GetFS_Fun(uint16_t FS_Num, uint16_t *FS_Fun);
void SetFS_Fun(uint16_t FS_Num, uint16_t FS_Fun);
void GetLCDBacklight(uint16_t *Backlight);
void SetLCDBacklight(uint16_t Backlight);
void GetLCDContrast(uint16_t *Contrast);
void SetLCDContrast(uint16_t Contrast);
void SetTouchLock(void);
void SetTouchUnLock(void);
uint32_t GetTouchLockState(void);

void GetUSBMIDI_CH(uint16_t *CH);
void SetUSBMIDI_CH(uint16_t CH);
uint8_t * GetVersions(void);
uint8_t * GetVersions1(void);

void GetUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t *RecSelect);
void SetUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t RecSelect);

void SetUSBOut_Gain(uint16_t USB_OutGain);
void GetUSBOut_Gain(uint16_t *USB_OutGain);
void SetNameNumSel(uint16_t NameNumSel);
void GetNameNumSel(uint16_t *NameNumSel);
void SetDreamLoopSync(uint16_t DreamLoopSync);
void GetDreamLoopSync(uint16_t *DreamLoopSync);

void GetCAB_OFF(uint16_t *CAB_OFF);
void SetCAB_OFF(uint16_t CAB_OFF);

void GetLooperFS_Fun(uint16_t FS_Num, uint16_t *FS_Fun);
void SetLooperFS_Fun(uint16_t FS_Num, uint16_t FS_Fun);

void Setlanguagetype(uint16_t languagetype);
void Getlanguagetype(uint16_t *languagetype);
void SetSkin(uint16_t Skintype);
void GetSkin(uint16_t *Skintype);
void SetBpmSync(uint16_t BpmSync);
void GetBpmSync(uint16_t *BpmSync);
void  SetSleepTime(uint16_t SleepTime);
uint16_t GetSleepTime(void);

void PresetParaReStore(uint8_t PresetNum);
uint8_t PresetParaBK(void);
void GetAudioProcessTime(uint32_t *ProcessTime);
void GetGainDetector(uint8_t *gain);

void SetSendToPC(void);
void ClearSendToPC(void);
uint32_t GetSendToPC(void);

uint16_t GetGlobalEQPara(uint16_t ParaNum);
void SetGlobalEQPara(uint16_t ParaNum,uint16_t val);
uint16_t GetEQOnOff(void);
void SetEQOnOff(uint16_t EQOnOff);
uint16_t GetGlobalEQ(uint16_t *OFFON, uint16_t *Param);
uint16_t SetGlobalEQ(uint16_t OFFON, uint16_t *Param);

uint16_t GetImportIR(uint16_t *flag);
uint16_t SetImportIR(uint16_t flag);
uint16_t GetImportToneClone(uint16_t *flag);
uint16_t SetImportToneClone(uint16_t flag);

void GetEXPAlgorMode(uint16_t EXP_Num, uint16_t ModeNum, uint16_t *EXPTargetAlgorMode);

void pedal_volume_init(void);

#endif
