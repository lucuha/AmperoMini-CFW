/*
 * 声明 DSP 的 SPI 控制命令以及复位、静音和同步引脚接口。
 * Declares DSP control commands over SPI and the reset, mute and synchronization pin interfaces.
 */

#ifndef __ADSP_RT_CONTROL_H
#define __ADSP_RT_CONTROL_H

#include "fsl_device_registers.h"
#include "algorithm.h"
#include "config.h"
#include "MemoryAllocationFunDeclar.h"
#include "lpspi1_dma_master.h"
#include "time.h" 

typedef struct{
	__IO uint16_t ALgorVol;
	__IO uint16_t PedalVol;

	uint16_t AlgorProcessSequence[ALGOR_TYPE_NUM];

	__IO uint16_t AlgorFunction[ALGOR_TYPE_NUM];
	__IO uint16_t AlgorPara[ALGOR_TYPE_NUM][ALGOR_PARA_NUM];
	__IO uint16_t AlgorOFFON[ALGOR_TYPE_NUM];

	__IO uint16_t LoopState;
	__IO uint16_t LoopPRE_POST;
	__IO uint16_t LoopSPD;
	__IO uint16_t LoopRVE;
	__IO uint16_t LoopTime;
}ADSPSharePara_t;

#define CMD_BOOT		0x11
#define CMD_FW_UPDATE	0x12
#define CMD_FW_CHECKSUM	0x13
#define CMD_FW_LEN		0x14
#define CMD_FW_DATA		0x15
#define CMD_BOOT_ACK	0x1A

#define CMD_PLAY		0x21
#define CMD_REC			0x22
#define CMD_CLEAR		0x23
#define CMD_STOP		0x24
#define CMD_PRE_POST	0x25
#define CMD_HEAD_BACK	0x26
#define CMD_HALF_SPEED	0x27

#define CMD_MUTE			0x31
#define CMD_ALGORITHM_CUT	0x32
#define CMD_ALGORITHM_SW	0x33
#define CMD_ALGORITHM_SORT	0x34
#define CMD_TRAIL_SW		0x35
#define CMD_SET_ONE_PARAM	0x36
#define CMD_SET_ALL_PARAM	0x37
#define CMD_GET_ALL_PARAM	0x38
#define CMD_RT_ALL_PARAM	0x39

#define CMD_ACK			0x41
#define CMD_STATE		0x42
#define CMD_RT_STATE	0x43

#define TRANSFER_BAUDRATE 30000000U

extern volatile uint32_t lpspi_send_timer;
extern volatile uint32_t lpspi_rec_timer;

void AnalogPowerPinInit(void);
void AnalogPowerPinON(void);
void AnalogPowerPinOFF(void);

void MutePinInit(void);
void MutePinOFF(void);
void MutePinON(void);

void SPI_FlagPinInit(void);
uint32_t ReadSPI_Flag(void);

void ADSP_RstPinInit(void);
void ADSP_Enable(void);
void ADSP_Disable(void);

void DrumSyncPinInit(void);
void DrumSyncPin(uint8_t SyncOutState);

void ControlSPI_Init(uint32_t SPI_Freq);

uint8_t ADSP_SetWorkState(uint8_t State);
uint8_t ADSP_GetWorkState(uint8_t *State);
uint8_t ADSP_SetAlgorParam(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON, uint16_t *Param);
uint8_t ADSP_GetAlgorParam(uint16_t AlgorType, uint16_t Algor, __IO uint16_t *OFFON, uint16_t *Param);
uint8_t ADSP_SetAlgor(uint16_t AlgorType, uint16_t Algor, uint16_t OFFON);
uint8_t ADSP_GetAlgor(uint16_t AlgorType, uint16_t Algor, __IO uint16_t *OFFON);
uint8_t ADSP_LoadIRData(uint8_t *IRData, uint32_t Size);
uint8_t ADSP_ReadIRData(uint8_t *IRData, uint32_t *Size);
uint8_t ADSP_LoadCloneData(uint8_t *IRData, uint32_t Size);
uint8_t ADSP_ReadCloneData(uint8_t *IRData, uint32_t *Size);
uint8_t ADSP_GetAlgorOFFON(__IO uint16_t *ModelOFFON);
uint8_t ADSP_SetPresetPara(ADSPSharePara_t PresetData);
uint8_t ADSP_GetPresetPara(ADSPSharePara_t *PresetData);

uint8_t ADSP_SetPara(uint16_t AlgorType, uint16_t Algor, uint16_t ParaNum, uint16_t para);
uint8_t ADSP_GetPara(uint16_t AlgorType, uint16_t Algor, uint16_t ParaNum, uint16_t *para);

uint8_t ADSP_GetTapTempo(uint32_t *TapTempo);
uint8_t ADSP_SetTapTempo(uint32_t TapTempo);

uint8_t ADSP_SetGlobalEQ(uint16_t OFFON, uint16_t *Param);
uint8_t ADSP_GetGlobalEQ(uint16_t *OFFON, uint16_t *Param);
uint8_t ADSP_GetPalVol(uint16_t *Vol);
uint8_t ADSP_SetPalVol(uint16_t Vol);
uint8_t ADSP_GetPatchVol(uint16_t *Vol);
uint8_t ADSP_SetPatchVol(uint16_t Vol);
uint8_t ADSP_GetGlobalVol(uint16_t *Vol);
uint8_t ADSP_SetGlobalVol(uint16_t Vol);
uint8_t ADSP_GetDrumVol(uint16_t *Vol);
uint8_t ADSP_SetDrumVol(uint16_t Vol);
uint8_t ADSP_SetPalPosition(uint16_t palPosition);

uint8_t ADSP_GetBypassType(uint16_t AlgorType, uint16_t Algor, uint16_t *BypassType);
uint8_t ADSP_SetBypassType(uint16_t AlgorType, uint16_t Algor, uint16_t BypassType);

uint8_t ADSP_GetTrailOFFON(uint16_t *OFFON);
uint8_t ADSP_SetTrailOFFON(uint16_t OFFON);

uint8_t ADSP_GetExtPara(uint16_t AlgorType, uint16_t Algor, uint16_t *BypassType);
uint8_t ADSP_GetUSBAudioRecSelect(uint16_t *RecSelect);
uint8_t ADSP_SetUSBAudioRecSelect(uint16_t *RecSelect);

typedef struct
{
    uint32_t process_time;
    uint8_t gain[3];
}dsp_monitor_t;
uint8_t ADSP_GetAudioProcessTime(dsp_monitor_t *dsp_monitor);
uint8_t ADSP_GetInputGain(uint16_t *Gain);
uint8_t ADSP_SetInputGain(uint16_t Gain);

uint8_t ADSP_SetDrumBPM(uint16_t bpm);

uint8_t ADSP_GetLoopPlayVol(uint16_t *LoopVol);
uint8_t ADSP_SetLoopPlayVol(uint16_t LoopVol);
uint8_t ADSP_GetLoopRecVol(uint16_t *RecVol);
uint8_t ADSP_SetLoopRecVol(uint16_t RecVol);
uint8_t ADSP_GetAlgorProcessSequence(uint16_t *Sequence);
uint8_t ADSP_SetAlgorProcessSequence(uint16_t *Sequence);
uint8_t ADSP_GetCABIsolate(uint16_t *Isolate);
uint8_t ADSP_SetCABIsolate(uint16_t Isolate);

uint8_t ADSP_GetLoopPRE_POST(uint16_t *PRE_POST);
uint8_t ADSP_SetLoopPRE_POST(uint16_t PRE_POST);
uint8_t ADSP_GetLoopState(uint16_t *State);
uint8_t ADSP_SetLoopState(uint16_t State);
uint8_t ADSP_GetLoopPlaySpeed(uint16_t *Speed);
uint8_t ADSP_SetLoopPlaySpeed(uint16_t Speed);
uint8_t ADSP_GetLoopPlayOrder(uint16_t *Order);
uint8_t ADSP_SetLoopPlayOrder(uint16_t Order);
uint8_t ADSP_GetLoopRecTime(uint16_t *time);
uint8_t ADSP_GetLoopPlayProgress(uint16_t *Progress);

uint8_t ADSP_SetDrumLoopSync(uint16_t DrumLoopSync);
uint8_t ADSP_GetDrumLoopSync(uint16_t *DrumLoopSync);

uint8_t ADSP_LOOP_Undo(void);
uint8_t ADSP_LOOP_Redo(void);

uint8_t ADSP_ClearLoopData(void);
uint8_t ADSP_GetUnbalOutputCABState(uint16_t *CABState);
uint8_t ADSP_SetUnbalOutputCABState(uint16_t CABState);
uint8_t ADSP_GetVersions(uint8_t *Versions);

uint8_t ADSP_WriteFlash(uint16_t pack_num, uint16_t pack_id, uint8_t *data);
uint8_t ADSP_ReadFlash(uint16_t pack_num, uint16_t pack_id, uint8_t *data);

uint8_t ADSP_BootSelect(uint8_t boot_select);

uint8_t ADSP_CheckRun(void);
uint8_t ADSP_CheckDrumPin(uint16_t state);

#endif
