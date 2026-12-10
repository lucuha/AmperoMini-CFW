/*
 * 为 DSP 算法分配程序和工作区，并记录各区域的地址与大小。
 * Allocates program and working memory for DSP algorithms and records the address and size of each region.
 */

#include "memory_layout.h"
#include "MemoryAllocationFunDeclar.h"
#include "config.h"

#define ALGORITHM_FORMAT_TAG 0x3035504DU

// Every field consists solely of uint32_t words, so ordinary struct layout
// has the same offsets as the packed form on this target.
#ifdef __CC_ARM
__packed
#endif
typedef struct{
	uint32_t rcr;

	uint32_t NR_Cun;
	uint32_t NR_ALGOR_BinOffset[NR_ALGOR_AMOUNT][2];

	uint32_t FX1_Cun;
	uint32_t FX1_ALGOR_BinOffset[FX1_ALGOR_AMOUNT][2];

	uint32_t FX2_DRV_Cun;
	uint32_t FX2_DRV_ALGOR_BinOffset[FX2_DRV_ALGOR_AMOUNT][2];

	uint32_t AMP_Cun;
	uint32_t AMP_ALGOR_BinOffset[AMP_ALGOR_AMOUNT][2];

	uint32_t IR_CAB_Cun;
	uint32_t IR_CAB_ALGOR_BinOffset[1][2];

	uint32_t EQ_Cun;
	uint32_t EQ_ALGOR_BinOffset[EQ_ALGOR_AMOUNT][2];

	uint32_t FX3_MOD_Cun;
	uint32_t FX3_MOD_ALGOR_BinOffset[FX3_MOD_ALGOR_AMOUNT][2];

	uint32_t DLY_MOD_Cun;
	uint32_t DLY_ALGOR_BinOffset[DLY_ALGOR_AMOUNT][2];

	uint32_t REVB_Cun;
	uint32_t REVB_ALGOR_BinOffset[REVB_ALGOR_AMOUNT][2];

	uint32_t format;
}AlgorSaveHand_t;

static const AlgorSaveHand_t *AlgorSaveHand;

MP1000_SECTION_INIT(uint8_t FX1_Program[FX1_ROM_OC_SIZE], "FX1_ROM");
MP1000_SECTION_INIT(uint8_t FX2_DRV_Program[FX2_DRV_ROM_OC_SIZE], "FX2_DRV_ROM");
MP1000_SECTION_INIT(uint8_t AMP_Program[AMP_ROM_OC_SIZE], "AMP_ROM");
MP1000_SECTION_INIT(uint8_t NR_Program[NR_ROM_OC_SIZE], "NR_ROM");
MP1000_SECTION_INIT(uint8_t IR_CAB_Program[IR_CAB_ROM_OC_SIZE], "IR_CAB_ROM");
MP1000_SECTION_INIT(uint8_t EQ_Program[EQ_ROM_OC_SIZE], "EQ_ROM");
MP1000_SECTION_INIT(uint8_t FX3_MOD_Program[FX3_MOD_ROM_OC_SIZE], "FX3_MOD_ROM");
MP1000_SECTION_INIT(uint8_t DLY_Program[DLY_ROM_OC_SIZE], "DLY_ROM");
MP1000_SECTION_INIT(uint8_t REVB_Program[REVB_ROM_OC_SIZE], "REVB_ROM");

MP1000_SECTION_INIT(uint8_t FX1_Memory[FX1_RAM_OC_SIZE], "FX1_RAM");
MP1000_SECTION_INIT(uint8_t FX2_DRV_Memory[FX2_DRV_RAM_OC_SIZE], "FX2_DRV_RAM");
MP1000_SECTION_INIT(uint8_t AMP_Memory[AMP_RAM_OC_SIZE], "AMP_RAM");
MP1000_SECTION_INIT(uint8_t NR_Memory[NR_RAM_OC_SIZE], "NR_RAM");
MP1000_SECTION_INIT(uint8_t IR_CAB_Memory[IR_CAB_RAM_OC_SIZE], "IR_CAB_RAM");
MP1000_SECTION_INIT(uint8_t EQ_Memory[EQ_RAM_OC_SIZE], "EQ_RAM");
MP1000_SECTION_INIT(uint8_t FX3_MOD_Memory[FX3_MOD_RAM_OC_SIZE], "FX3_MOD_RAM");
MP1000_SECTION_INIT(uint8_t DLY_Memory[DLY_RAM_OC_SIZE], "DLY_RAM");
MP1000_SECTION_INIT(uint8_t REVB_Memory[REVB_RAM_OC_SIZE], "REVB_RAM");

#ifdef AMPERO_GENERATED_EFFECTS
#include "generated_adsp_algor.c"
#else
#include "ADSP_Algor.c"
#endif
#define ALGOR_SDRAM_Memory (_acADSP_Algor)
MP1000_SECTION_INIT(uint8_t FX2_DRV_SDRAM_Memory[FX2_DRV_MEMORY_SIZE], "FX2_DRV_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t DLAY_SDRAM_Memory[DLAY_MEMORY_SIZE], "DLAY_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t REVB_SDRAM_Memory[REVB_MEMORY_SIZE], "REVB_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t FX1_SDRAM_Memory[FX1_MEMORY_SIZE], "FX1_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t LOOP_SDRAM_Memory[LOOP_MEMORY_SIZE], "LOOP_MEMORY_SDRAM");
MP1000_SECTION_INIT(uint8_t AMP_SDRAM_Memory[AMP_MEMORY_SIZE], "AMP_MEMORY_SDRAM");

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

	HardwareParamter.AlgorSDRAMMemoryStartAdder[ALGOR_SAVE_SDRAMMemory_NUM] = ((uint8_t *)&ALGOR_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[ALGOR_SAVE_SDRAMMemory_NUM] = sizeof(ALGOR_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[FX2_DRV_SDRAMMemory_NUM] = ((uint8_t *)&FX2_DRV_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[FX2_DRV_SDRAMMemory_NUM] = sizeof(FX2_DRV_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[DLAY_LINE_SDRAMMemory_NUM] = ((uint8_t *)&DLAY_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[DLAY_LINE_SDRAMMemory_NUM] = sizeof(DLAY_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[REVERB_SDRAMMemory_NUM] = ((uint8_t *)&REVB_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[REVERB_SDRAMMemory_NUM] = sizeof(REVB_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[FX1_SDRAMMemory_NUM] = ((uint8_t *)&FX1_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[FX1_SDRAMMemory_NUM] = sizeof(FX1_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[LOOP_SDRAMMemory_NUM] = ((uint8_t *)&LOOP_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[LOOP_SDRAMMemory_NUM] = sizeof(LOOP_SDRAM_Memory);

	HardwareParamter.AlgorSDRAMMemoryStartAdder[AMP_SDRAMMemory_NUM] = ((uint8_t *)&AMP_SDRAM_Memory[0]);
	HardwareParamter.AlgorSDRAMMemorySize[AMP_SDRAMMemory_NUM] = sizeof(AMP_SDRAM_Memory);

	AlgorSaveHand = (const AlgorSaveHand_t *)ALGOR_SDRAM_Memory;
	if (sizeof(ALGOR_SDRAM_Memory) < sizeof(AlgorSaveHand_t) || AlgorSaveHand->format != ALGORITHM_FORMAT_TAG)
	{
		AlgorSaveHand = NULL;
	}

	for(int i=0;i<MAX_ALGOR_NUM;i++)
	{
		HardwareParamter.AlgorNum[i] = 0xffff;
	}

	__NOP();
}

void GetAlgorProgram(uint32_t AlgorType, uint32_t Algor, uint32_t *AlgorProgramAdder, uint32_t *AlgorProgramSize)
{
	if (AlgorSaveHand == NULL)
	{
		*AlgorProgramAdder = 0;
		*AlgorProgramSize = 0;
		return;
	}
	switch(AlgorType)
	{
		case FX1_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX1_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->FX1_ALGOR_BinOffset[Algor][1];
			break;
		case FX2_DRV_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX2_DRV_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->FX2_DRV_ALGOR_BinOffset[Algor][1];
			break;
		case AMP_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->AMP_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->AMP_ALGOR_BinOffset[Algor][1];
			break;
		case NR_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->NR_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->NR_ALGOR_BinOffset[Algor][1];
			break;
		case IR_CAB_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->IR_CAB_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->IR_CAB_ALGOR_BinOffset[Algor][1];
			break;
		case EQ_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->EQ_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->EQ_ALGOR_BinOffset[Algor][1];
			break;
		case FX3_MOD_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->FX3_MOD_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->FX3_MOD_ALGOR_BinOffset[Algor][1];
			break;
		case DLY_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->DLY_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->DLY_ALGOR_BinOffset[Algor][1];
			break;
		case REVB_ALGOR_NUM:
			*AlgorProgramAdder = AlgorSaveHand->REVB_ALGOR_BinOffset[Algor][0]+((uint32_t)AlgorSaveHand) + 4;
			*AlgorProgramSize = AlgorSaveHand->REVB_ALGOR_BinOffset[Algor][1];
			break;
		default:
			*AlgorProgramAdder = NULL;
			*AlgorProgramSize = NULL;
			break;
	}
}

void AlgorBinCopy(uint32_t AlgorType, 
					uint32_t Algor, 
					AlgorFunctionInit_t *AlgorFunctionInit, 
					AlgorFunction_t *AlgorFunction)
{
	uint32_t i;
	uint32_t AlgorSaveProgramAdder;
	uint32_t AlgorSaveProgramSize;

	if(AlgorType == IR_CAB_ALGOR_NUM)
		Algor = 0;

	if((HardwareParamter.AlgorNum[AlgorType] != Algor))
	{
		GetAlgorProgram(AlgorType, Algor, &AlgorSaveProgramAdder, &AlgorSaveProgramSize);
		if (AlgorSaveProgramSize == 0)
		{
			*AlgorFunctionInit = NULL;
			*AlgorFunction = NULL;
			return;
		}

		for(i=0;i<HardwareParamter.AlgorProgramSize[AlgorType];i++)
			HardwareParamter.AlgorProgramStartAdder[AlgorType][i] = 0;

		for(i=0;i<HardwareParamter.AlgorInterMemorySize[AlgorType];i++)
			HardwareParamter.AlgorInterMemoryStartAdder[AlgorType][i] = 0;

		for(i=0;i<AlgorSaveProgramSize;i++)
			HardwareParamter.AlgorProgramStartAdder[AlgorType][i] = ((uint8_t *)AlgorSaveProgramAdder)[i];

		HardwareParamter.AlgorList[AlgorType] = \
			*((ALGOR_LIST_t *)HardwareParamter.AlgorProgramStartAdder[AlgorType]);

		HardwareParamter.AlgorNum[AlgorType] = Algor;
	}

	*AlgorFunctionInit = HardwareParamter.AlgorList[AlgorType].AlgorFunInit;
	*AlgorFunction = HardwareParamter.AlgorList[AlgorType].AlgorFun;

	__NOP();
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
