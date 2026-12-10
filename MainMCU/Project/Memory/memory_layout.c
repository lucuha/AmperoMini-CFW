/*
 * 为 MCU 算法分配程序和工作区，并记录各区域的地址与大小。
 * Allocates program and working memory for MCU algorithms and records the address and size of each region.
 */

#include "memory_layout.h"
#include "MemoryAllocationFunDeclar.h"
#include "config.h"

typedef struct{
	uint32_t FX1_ALGOR_BinOffset[FX1_ALGOR_AMOUNT][2];
	uint32_t FX2_DRV_ALGOR_BinOffset[FX2_DRV_ALGOR_AMOUNT][2];
	uint32_t AMP_ALGOR_BinOffset[AMP_ALGOR_AMOUNT][2];
	uint32_t NR_ALGOR_BinOffset[NR_ALGOR_AMOUNT][2];
	uint32_t IR_CAB_ALGOR_BinOffset[IR_CAB_ALGOR_AMOUNT][2];
	uint32_t EQ_ALGOR_BinOffset[EQ_ALGOR_AMOUNT][2];
	uint32_t FX3_MOD_ALGOR_BinOffset[FX3_MOD_ALGOR_AMOUNT][2];
	uint32_t DLY_ALGOR_BinOffset[DLY_ALGOR_AMOUNT][2];
	uint32_t REVB_ALGOR_BinOffset[REVB_ALGOR_AMOUNT][2];
	uint32_t DRUM_ALGOR_BinOffset[DRUM_ALGOR_AMOUNT][2];
	uint32_t LOOP_ALGOR_BinOffset[LOOP_ALGOR_AMOUNT][2];
	uint32_t Tuner_ALGOR_BinOffset[Tuner_ALGOR_AMOUNT][2];
}AlgorSaveHand_t;

AlgorSaveHand_t *AlgorSaveHand;

MP1000_SECTION_INIT(uint8_t FX1_Program[FX1_ROM_OC_SIZE], "FX1_ROM");
MP1000_SECTION_INIT(uint8_t FX2_DRV_Program[FX2_DRV_ROM_OC_SIZE], "FX2_DRV_ROM");
MP1000_SECTION_INIT(uint8_t AMP_Program[AMP_ROM_OC_SIZE], "AMP_ROM");
MP1000_SECTION_INIT(uint8_t NR_Program[NR_ROM_OC_SIZE], "NR_ROM");
MP1000_SECTION_INIT(uint8_t IR_CAB_Program[IR_CAB_ROM_OC_SIZE], "IR_CAB_ROM");
MP1000_SECTION_INIT(uint8_t EQ_Program[EQ_ROM_OC_SIZE], "EQ_ROM");
MP1000_SECTION_INIT(uint8_t FX3_MOD_Program[FX3_MOD_ROM_OC_SIZE], "FX3_MOD_ROM");
MP1000_SECTION_INIT(uint8_t DLY_Program[DLY_ROM_OC_SIZE], "DLY_ROM");
MP1000_SECTION_INIT(uint8_t REVB_Program[REVB_ROM_OC_SIZE], "REVB_ROM");
MP1000_SECTION_INIT(uint8_t DRUM_Program[DRUM_ROM_OC_SIZE], "DRUM_ROM");
MP1000_SECTION_INIT(uint8_t LOOP_Program[LOOP_ROM_OC_SIZE], "LOOP_ROM");
MP1000_SECTION_INIT(uint8_t Tuner_Program[Tuner_ROM_OC_SIZE], "Tuner_ROM");

MP1000_SECTION_INIT(uint8_t FX1_Memory[FX1_RAM_OC_SIZE], "FX1_RAM");
MP1000_SECTION_INIT(uint8_t FX2_DRV_Memory[FX2_DRV_RAM_OC_SIZE], "FX2_DRV_RAM");
MP1000_SECTION_INIT(uint8_t AMP_Memory[AMP_RAM_OC_SIZE], "AMP_RAM");
MP1000_SECTION_INIT(uint8_t NR_Memory[NR_RAM_OC_SIZE], "NR_RAM");
MP1000_SECTION_INIT(uint8_t IR_CAB_Memory[IR_CAB_RAM_OC_SIZE], "IR_CAB_RAM");
MP1000_SECTION_INIT(uint8_t EQ_Memory[EQ_RAM_OC_SIZE], "EQ_RAM");
MP1000_SECTION_INIT(uint8_t FX3_MOD_Memory[FX3_MOD_RAM_OC_SIZE], "FX3_MOD_RAM");
MP1000_SECTION_INIT(uint8_t DLY_Memory[DLY_RAM_OC_SIZE], "DLY_RAM");
MP1000_SECTION_INIT(uint8_t REVB_Memory[REVB_RAM_OC_SIZE], "REVB_RAM");
MP1000_SECTION_INIT(uint8_t DRUM_Memory[DRUM_RAM_OC_SIZE], "DRUM_RAM");
MP1000_SECTION_INIT(uint8_t LOOP_Memory[LOOP_RAM_OC_SIZE], "LOOP_RAM");
MP1000_SECTION_INIT(uint8_t Tuner_Memory[Tuner_RAM_OC_SIZE], "Tuner_RAM");

MP1000_SECTION_INIT(uint8_t ALGOR_SDRAM_Memory[ALGOR_MEMORY_SIZE], "ALGOR_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t DLAY_SDRAM_Memory[DLAY_MEMORY_SIZE], "DLAY_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t REVB_SDRAM_Memory[REVB_MEMORY_SIZE], "REVB_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t DRUM_SDRAM_Memory[DRUM_MEMORY_SIZE], "DRUM_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t LOOP_SDRAM_Memory[LOOP_MEMORY_SIZE], "LOOP_MEMORY_SDRAM");

void MemoryAllocationInit(void)
{
	HardwareParamter.AlgorProgramStartAdder[FX1_ALGOR_NUM] = ((uint8_t *)&FX1_Program[0]);
	HardwareParamter.AlgorProgramSize[FX1_ALGOR_NUM] = sizeof(FX1_Program);

	HardwareParamter.AlgorProgramStartAdder[FX2_DRV_ALGOR_NUM] = ((uint8_t *)&FX2_DRV_Program[0]);
	HardwareParamter.AlgorProgramSize[FX2_DRV_ALGOR_NUM] = sizeof(FX2_DRV_Program);

	HardwareParamter.AlgorProgramStartAdder[AMP_ALGOR_NUM] = ((uint8_t *)&AMP_Program[0]);
	HardwareParamter.AlgorProgramSize[AMP_ALGOR_NUM] = sizeof(AMP_Program);

	HardwareParamter.AlgorProgramStartAdder[NR_ALGOR_NUM] = ((uint8_t *)&NR_Program[0]);
	HardwareParamter.AlgorProgramSize[NR_ALGOR_NUM] = sizeof(NR_Program);

	HardwareParamter.AlgorProgramStartAdder[IR_CAB_ALGOR_NUM] = ((uint8_t *)&IR_CAB_Program[0]);
	HardwareParamter.AlgorProgramSize[IR_CAB_ALGOR_NUM] = sizeof(IR_CAB_Program);

	HardwareParamter.AlgorProgramStartAdder[EQ_ALGOR_NUM] = ((uint8_t *)&EQ_Program[0]);
	HardwareParamter.AlgorProgramSize[EQ_ALGOR_NUM] = sizeof(EQ_Program);

	HardwareParamter.AlgorProgramStartAdder[FX3_MOD_ALGOR_NUM] = ((uint8_t *)&FX3_MOD_Program[0]);
	HardwareParamter.AlgorProgramSize[FX3_MOD_ALGOR_NUM] = sizeof(FX3_MOD_Program);

	HardwareParamter.AlgorProgramStartAdder[DLY_ALGOR_NUM] = ((uint8_t *)&DLY_Program[0]);
	HardwareParamter.AlgorProgramSize[DLY_ALGOR_NUM] = sizeof(DLY_Program);

	HardwareParamter.AlgorProgramStartAdder[REVB_ALGOR_NUM] = ((uint8_t *)&REVB_Program[0]);
	HardwareParamter.AlgorProgramSize[REVB_ALGOR_NUM] = sizeof(REVB_Program);

	HardwareParamter.AlgorProgramStartAdder[DRUM_ALGOR_NUM] = ((uint8_t *)&DRUM_Program[0]);
	HardwareParamter.AlgorProgramSize[DRUM_ALGOR_NUM] = sizeof(DRUM_Program);

	HardwareParamter.AlgorProgramStartAdder[LOOP_ALGOR_NUM] = ((uint8_t *)&LOOP_Program[0]);
	HardwareParamter.AlgorProgramSize[LOOP_ALGOR_NUM] = sizeof(LOOP_Program);

	HardwareParamter.AlgorProgramStartAdder[Tuner_ALGOR_NUM] = ((uint8_t *)&Tuner_Program[0]);
	HardwareParamter.AlgorProgramSize[Tuner_ALGOR_NUM] = sizeof(Tuner_Program);

	HardwareParamter.AlgorInterMemoryStartAdder[FX1_ALGOR_NUM] = ((uint8_t *)&FX1_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[FX1_ALGOR_NUM] = sizeof(FX1_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[FX2_DRV_ALGOR_NUM] = ((uint8_t *)&FX2_DRV_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[FX2_DRV_ALGOR_NUM] = sizeof(FX2_DRV_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[AMP_ALGOR_NUM] = ((uint8_t *)&AMP_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[AMP_ALGOR_NUM] = sizeof(AMP_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[NR_ALGOR_NUM] = ((uint8_t *)&NR_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[NR_ALGOR_NUM] = sizeof(NR_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[IR_CAB_ALGOR_NUM] = ((uint8_t *)&IR_CAB_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[IR_CAB_ALGOR_NUM] = sizeof(IR_CAB_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[EQ_ALGOR_NUM] = ((uint8_t *)&EQ_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[EQ_ALGOR_NUM] = sizeof(EQ_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[FX3_MOD_ALGOR_NUM] = ((uint8_t *)&FX3_MOD_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[FX3_MOD_ALGOR_NUM] = sizeof(FX3_MOD_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[DLY_ALGOR_NUM] = ((uint8_t *)&DLY_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[DLY_ALGOR_NUM] = sizeof(DLY_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[REVB_ALGOR_NUM] = ((uint8_t *)&REVB_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[REVB_ALGOR_NUM] = sizeof(REVB_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[DRUM_ALGOR_NUM] = ((uint8_t *)&DRUM_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[DRUM_ALGOR_NUM] = sizeof(DRUM_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[LOOP_ALGOR_NUM] = ((uint8_t *)&LOOP_Memory[0]);
	HardwareParamter.AlgorInterMemorySize[LOOP_ALGOR_NUM] = sizeof(LOOP_Memory);

	HardwareParamter.AlgorInterMemoryStartAdder[Tuner_ALGOR_NUM] = ((uint8_t *)&Tuner_Memory[0]);	
	HardwareParamter.AlgorInterMemorySize[Tuner_ALGOR_NUM] = sizeof(Tuner_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[ALGOR_SAVE_SDRAMMemory_NUM] = ((uint8_t *)&ALGOR_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[ALGOR_SAVE_SDRAMMemory_NUM] = sizeof(ALGOR_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[DLAY_LINE_SDRAMMemory_NUM] = ((uint8_t *)&DLAY_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[DLAY_LINE_SDRAMMemory_NUM] = sizeof(DLAY_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[REVERB_SDRAMMemory_NUM] = ((uint8_t *)&REVB_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[REVERB_SDRAMMemory_NUM] = sizeof(REVB_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[DRUM_SDRAMMemory_NUM] = ((uint8_t *)&DRUM_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[DRUM_SDRAMMemory_NUM] = sizeof(DRUM_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[LOOP_SDRAMMemory_NUM] = ((uint8_t *)&LOOP_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[LOOP_SDRAMMemory_NUM] = sizeof(LOOP_SDRAM_Memory);

	AlgorSaveHand = (AlgorSaveHand_t *)(HardwareParamter.AlgorSDRAMMemoryStartAdder[ALGOR_SAVE_SDRAMMemory_NUM]);
}

void GetAlgorProgram(uint32_t AlgorType, uint32_t Algor, uint32_t *AlgorProgramAdder, uint32_t *AlgorProgramSize)
{
	switch(AlgorType)
	{
		case FX1_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX1_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->FX1_ALGOR_BinOffset[Algor][1];
			break;
		case FX2_DRV_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX2_DRV_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->FX2_DRV_ALGOR_BinOffset[Algor][1];
			break;
		case AMP_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->AMP_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->AMP_ALGOR_BinOffset[Algor][1];
			break;
		case NR_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->NR_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->NR_ALGOR_BinOffset[Algor][1];
			break;
		case IR_CAB_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->IR_CAB_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->IR_CAB_ALGOR_BinOffset[Algor][1];
			break;
		case EQ_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->EQ_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->EQ_ALGOR_BinOffset[Algor][1];
			break;
		case FX3_MOD_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX3_MOD_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->FX3_MOD_ALGOR_BinOffset[Algor][1];
			break;
		case DLY_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->DLY_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->DLY_ALGOR_BinOffset[Algor][1];
			break;
		case REVB_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->REVB_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->REVB_ALGOR_BinOffset[Algor][1];
			break;
		case DRUM_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->DRUM_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->DRUM_ALGOR_BinOffset[Algor][1];
			break;
		case LOOP_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->LOOP_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->LOOP_ALGOR_BinOffset[Algor][1];
			break;
		case Tuner_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->Tuner_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand);
			*AlgorProgramSize = AlgorSaveHand->Tuner_ALGOR_BinOffset[Algor][1];
			break;
		default:
			*AlgorProgramAdder = 0;
			*AlgorProgramSize = 0;
			break;
	}
}

void AlgorBinCopy(uint32_t AlgorType, uint32_t AlgorSaveProgramAdder, uint32_t AlgorSaveProgramSize)
{
	uint32_t i;

	for(i=0;i<AlgorSaveProgramSize;i++)
		HardwareParamter.AlgorProgramStartAdder[AlgorType][i] = ((uint8_t *)AlgorSaveProgramAdder)[i];
}

void MemoryTest(void)
{
	uint32_t i,j;

	for(j=0;j<(sizeof(HardwareParamter.AlgorProgramSize)/4);j++)
	{
		for(i=0;i<HardwareParamter.AlgorProgramSize[j];i++)
		{
			HardwareParamter.AlgorProgramStartAdder[j][i] = 0x55;
			if(HardwareParamter.AlgorProgramStartAdder[j][i]!=0x55)
				while(1);
		}
		for(i=0;i<HardwareParamter.AlgorProgramSize[j];i++)
			HardwareParamter.AlgorProgramStartAdder[j][i] = 0x00;
	}

	for(j=0;j<(sizeof(HardwareParamter.AlgorInterMemorySize)/4);j++)
	{
		for(i=0;i<HardwareParamter.AlgorInterMemorySize[j];i++)
		{
			HardwareParamter.AlgorInterMemoryStartAdder[j][i] = 0x55;
			if(HardwareParamter.AlgorInterMemoryStartAdder[j][i]!=0x55)
				while(1);
		}
		for(i=0;i<HardwareParamter.AlgorInterMemorySize[j];i++)
			HardwareParamter.AlgorInterMemoryStartAdder[j][i] = 0x00;
	}

	for(j=0;j<(sizeof(HardwareParamter.AlgorSDRAMMemorySize)/4);j++)
	{
		for(i=0;i<HardwareParamter.AlgorSDRAMMemorySize[j];i++)
		{
			HardwareParamter.AlgorSDRAMMemoryStartAdder[j][i] = 0x55;
			if(HardwareParamter.AlgorSDRAMMemoryStartAdder[j][i]!=0x55)
				while(1);
		}
		for(i=0;i<HardwareParamter.AlgorSDRAMMemorySize[j];i++)
			HardwareParamter.AlgorSDRAMMemoryStartAdder[j][i] = 0x00;
	}	
}
