/*
 * 声明向编辑器发送预设、效果参数与系统状态更新的接口。
 * Declares the interfaces for sending preset, effect parameter and system state updates to the editor.
 */

#ifndef AUDIOTOMIDI_H_
#define AUDIOTOMIDI_H_

#include "audio.h"
#include "MidiDeal.h"

void ReturnAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON);

void ReturnIRWavNum(uint16_t IRWavNum);

void ReturnIR_FileChang(uint32_t FileNum, uint16_t OFFON);

void ReturnAlgorOFFON(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON);

void ReturnPara(uint16_t Paratype, uint16_t Effect, uint16_t GlobalAddr, uint16_t para);

void ReturnSetPalVol(uint16_t Vol);

void ReturnPatchVol(uint16_t Vol);

void ReturnVolEXPPositon(uint16_t palPosition);

void ReturnGlobalVol(uint16_t Vol);

void ReturnKnobControl(uint8_t Knob, 
					uint8_t Paratype, 
					uint16_t Effect, 
					uint16_t GlobalAddr);

void ReturnBankNum(uint32_t BankNum);

void ReturnBankName(uint8_t *Name);

uint8_t ReturnPresetParaChange(PresetPara_t *PresetData);

void ReturnSetCTRLMode(uint16_t *CTRLMode);

void ReturnTunerONOFF(uint8_t TunerONOFF);

void ReturnTunerRefFre(uint16_t Freq);

void ReturnDrumONOFF(uint8_t DrumONOFF);

void ReturnDrumPause(uint8_t DrumPause);

void ReturnDrumType(uint16_t DrumType);

void ReturnDrumBpmVal(uint16_t BpmVal);

void ReturnSetTapTemmpoVal(uint16_t TepTempoTime);

void ReturnDrumVol(uint16_t DrumVol);

void ReturnLoopPlayVol(uint16_t LoopVol);

void ReturnLoopRecVol(uint16_t LoopRecVol);

void ReturnLoopPRE_POST(uint16_t PRE_POST);

void ReturnLoopState(uint16_t State);

void ReturnLoopPlaySpeed(uint16_t Speed);

void ReturnLoopPlayOrder(uint16_t Order);

void ReturnCTRL_TAP_Fun(uint16_t CTRL_TAP_Fun);

void ReturnEXPControlTarget(uint16_t EXP_Num, uint16_t EXPTarget);

void send_pedal_algo_target_to_pc(uint16_t which_pedal, uint8_t target_index, uint16_t algo_type_index, uint16_t algo_index, uint16_t para_index);

void ReturnEXPControlAlgorTarget(uint16_t EXP_Num, 
							uint16_t *Paratype, 
							uint16_t *Effect, 
							uint16_t *GlobalAddr);

void ReturnEXPAlgorControlPara(uint16_t EXP_Num, 
							uint16_t EXPControlType, 
							uint16_t *Min, 
							uint16_t *Max, 
							uint16_t *Curve);

void ReturnEXPCalibrationMinMax(uint16_t EXP_Num, uint16_t Min, uint16_t Max);

void ReturnInputGain(uint16_t Gain);

void ReturnUnbalOutputGain(uint16_t Gain);

void ReturnBalOutputGain(uint16_t Gain);

void ReturnUnbalOutputCABState(uint16_t CABState);

void ReturnFS_Fun(uint16_t FS_Num, uint16_t FS_Fun);

void ReturnLCDBacklight(uint16_t Backlight);

void ReturnLCDContrast(uint16_t Contrast);

void ReturnTouchUnLock(uint32_t lockstate);

void ReturnUSBMIDI_CH(uint16_t CH);

void ReturnSendToPC(uint16_t FLAG);

void ReturnSetCTRL_Fun(uint16_t CTRL_Fun);

void ReturnSetSavePara(uint8_t PresetNum);

void ReturnUSBAudioRecSelect(uint16_t USBAudioCh, uint16_t RecSelect);

void ReturnClearUserPara(uint16_t Progress);

void ReturnSetCAB_OFF(uint16_t CAB_OFF);

void ReturnAlgorProcessSequence(uint16_t *Sequence);

void ReturnCABIsolate(uint16_t Isolate);

void ReturnBankPreSeleFlag(uint16_t BankPreSeleFlag);

void ReturnEXP2ConnectType(uint16_t EXP2ConnectType);

void ReturnSetUSB_INGain(uint16_t USB_IN_Gain);

void ReturnSetCTRL_ModeLED(uint16_t CTRL_ModeLED);

void ReturnSetUSB_Gain(uint16_t USB_OutGain);

void ReturnSetNameNumSel(uint16_t NameNumSel);

void ReturnSetDreamLoopSync(uint16_t DreamLoopSync);

void ReturnSetBpmSync(uint16_t BpmSync);

void ReturnSetEQOnOff(uint16_t EQOnOff);
void ReturnSetGlobalEQPara(uint16_t ParaNum,uint16_t val);

#endif
