/*
 * 定义 DSP 固件及算法代码和数据使用的内存区域大小。
 * Defines memory region sizes for the DSP firmware, algorithm code and data.
 */

#ifndef __MEMORY_ALLOCATION_H
#define __MEMORY_ALLOCATION_H
#define VORT_ROM_SIZE				(1*1024)
#define Firmware_ROM_OC_SIZE		((143*1024)-(2*1024))
#define FX1_ROM_OC_SIZE				((25*1024))
#define FX2_DRV_ROM_OC_SIZE			((25*1024))
#define AMP_ROM_OC_SIZE				((30*1024)+(2*1024))
#define NR_ROM_OC_SIZE				((13*1024))
#define IR_CAB_ROM_OC_SIZE			((1*1024))
#define EQ_ROM_OC_SIZE				((19*1024))
#define FX3_MOD_ROM_OC_SIZE			((20*1024))
#define DLY_ROM_OC_SIZE				((15*1024))
#define REVB_ROM_OC_SIZE			((25*1024))
#define DRUM_ROM_OC_SIZE			((1*1024))
#define LOOP_ROM_OC_SIZE			((1*1024))
#define Tuner_ROM_OC_SIZE			((1*1024))

#define ROM_TOTAL_SIZE				(VORT_ROM_SIZE+\
									FX1_ROM_OC_SIZE+\
									FX2_DRV_ROM_OC_SIZE+\
									AMP_ROM_OC_SIZE+\
									NR_ROM_OC_SIZE+\
									IR_CAB_ROM_OC_SIZE+\
									EQ_ROM_OC_SIZE+\
									FX3_MOD_ROM_OC_SIZE+\
									DLY_ROM_OC_SIZE+\
									REVB_ROM_OC_SIZE+\
									DRUM_ROM_OC_SIZE+\
									LOOP_ROM_OC_SIZE+\
									Tuner_ROM_OC_SIZE+\
									Firmware_ROM_OC_SIZE)

#if (ROM_TOTAL_SIZE!=(320*1024))
	#error "内部ROM总共只有320K字节"
#endif

#define HEAP_RAM_OC_SIZE			(2*1024)
#define STACK_RAM_OC_SIZE			(2*1024)
#define Firmware_RAM_OC_SIZE		((60*1024)+(30*1024)+(29*1024)-(32*1024))
#define FX1_RAM_OC_SIZE				(9*1024)
#define FX2_DRV_RAM_OC_SIZE			(9*1024)
#define AMP_RAM_OC_SIZE				(6*1024)
#define NR_RAM_OC_SIZE				(2*1024)
#define IR_CAB_RAM_OC_SIZE			((60*1024)-(30*1024)-(29*1024))
#define EQ_RAM_OC_SIZE				(2*1024)
#define FX3_MOD_RAM_OC_SIZE			(10*1024)
#define DLY_RAM_OC_SIZE				(4*1024)
#define REVB_RAM_OC_SIZE			(10*1024)
#define DRUM_RAM_OC_SIZE			(5*1024)
#define LOOP_RAM_OC_SIZE			(10*1024)
#define Tuner_RAM_OC_SIZE			(1*1024)

#define RAM_TOTAL_SIZE				(HEAP_RAM_OC_SIZE+\
									STACK_RAM_OC_SIZE+\
									FX1_RAM_OC_SIZE+\
									FX2_DRV_RAM_OC_SIZE+\
									AMP_RAM_OC_SIZE+\
									NR_RAM_OC_SIZE+\
									IR_CAB_RAM_OC_SIZE+\
									EQ_RAM_OC_SIZE+\
									FX3_MOD_RAM_OC_SIZE+\
									DLY_RAM_OC_SIZE+\
									REVB_RAM_OC_SIZE+\
									DRUM_RAM_OC_SIZE+\
									LOOP_RAM_OC_SIZE+\
									Tuner_RAM_OC_SIZE+\
									Firmware_RAM_OC_SIZE)

#if (RAM_TOTAL_SIZE!=((192*1024)-(32*1024)))
	#error "内部RAM总共只有192K字节"
#endif

#define OCRAM_TOTAL_SIZE (32*1024)

#define VOIDEO_MEMORY_SIZE			((5*1024*1024)-(9*128*1024)-(64*1024))
#define ALGOR_MEMORY_SIZE			(64*1024)
#define FX2_DRV_MEMORY_SIZE			(256*1024)
#define DLAY_MEMORY_SIZE			((3*1024*1024))
#define REVB_MEMORY_SIZE			(3*128*1024)
#define FX1_MEMORY_SIZE				(4*128*1024)
#define FX3_MOD_MEMORY_SIZE			(128*1024)
#define AMP_MEMORY_SIZE				(256*1024)
#define LOOP_MEMORY_SIZE			((32*1024*1024)-\
									 VOIDEO_MEMORY_SIZE-\
									 ALGOR_MEMORY_SIZE-\
									 FX2_DRV_MEMORY_SIZE-\
									 DLAY_MEMORY_SIZE-\
									 REVB_MEMORY_SIZE-\
									 FX1_MEMORY_SIZE-\
									 FX3_MOD_MEMORY_SIZE-\
									 AMP_MEMORY_SIZE)

#define SDRAM_TOTAL_SIZE			(VOIDEO_MEMORY_SIZE+\
									ALGOR_MEMORY_SIZE+\
									FX2_DRV_MEMORY_SIZE+\
									DLAY_MEMORY_SIZE+\
									REVB_MEMORY_SIZE+\
									FX1_MEMORY_SIZE+\
									LOOP_MEMORY_SIZE+\
									FX3_MOD_MEMORY_SIZE+\
									AMP_MEMORY_SIZE)

#if (SDRAM_TOTAL_SIZE!=(32*1024*1024))
	#error "SDRAM总共只有32M字节"
#endif

#define ITCM_Start_Adders	0x00000000
#define DTCM_Start_Adders	0x20000000
#define OCRAM_Start_Adders	0x20200000
#define SDRAM_Start_Adders	0x80000000

#define vort_start			(ITCM_Start_Adders)
#define vort_size			(VORT_ROM_SIZE)

#define Firmware_ROM_start	(vort_start+vort_size)
#define Firmware_ROM_size	(Firmware_ROM_OC_SIZE)

#define FX1_ROM_start		(Firmware_ROM_start+Firmware_ROM_size)
#define FX1_ROM_size		(FX1_ROM_OC_SIZE)

#define FX2_DRV_ROM_start	(FX1_ROM_start+FX1_ROM_size)
#define FX2_DRV_ROM_size	(FX2_DRV_ROM_OC_SIZE)

#define AMP_ROM_start		(FX2_DRV_ROM_start+FX2_DRV_ROM_size)
#define AMP_ROM_size		(AMP_ROM_OC_SIZE)

#define NR_ROM_start		(AMP_ROM_start+AMP_ROM_size)
#define NR_ROM_size			(NR_ROM_OC_SIZE)

#define IR_CAB_ROM_start	(NR_ROM_start+NR_ROM_size)
#define IR_CAB_ROM_size		(IR_CAB_ROM_OC_SIZE)

#define EQ_ROM_start		(IR_CAB_ROM_start+IR_CAB_ROM_size)
#define EQ_ROM_size			(EQ_ROM_OC_SIZE)

#define FX3_MOD_ROM_start	(EQ_ROM_start+EQ_ROM_size)
#define FX3_MOD_ROM_size	(FX3_MOD_ROM_OC_SIZE)

#define DLY_ROM_start		(FX3_MOD_ROM_start+FX3_MOD_ROM_size)
#define DLY_ROM_size		(DLY_ROM_OC_SIZE)

#define REVB_ROM_start		(DLY_ROM_start+DLY_ROM_size)
#define REVB_ROM_size		(REVB_ROM_OC_SIZE)

#define DRUM_ROM_start		(REVB_ROM_start+REVB_ROM_size)
#define DRUM_ROM_size		(DRUM_ROM_OC_SIZE)

#define LOOP_ROM_start		(DRUM_ROM_start+DRUM_ROM_size)
#define LOOP_ROM_size		(LOOP_ROM_OC_SIZE)

#define Tuner_ROM_start		(LOOP_ROM_start+LOOP_ROM_size)
#define Tuner_ROM_size		(Tuner_ROM_OC_SIZE)

#define HEAP_RAM_start		(DTCM_Start_Adders)
#define HEAP_RAM_size		(HEAP_RAM_OC_SIZE)

#define STACK_RAM_start		(HEAP_RAM_start+HEAP_RAM_size)
#define STACK_RAM_size		(STACK_RAM_OC_SIZE)

#define Firmware_RAM_start	(STACK_RAM_start+STACK_RAM_size)
#define Firmware_RAM_size	(Firmware_RAM_OC_SIZE)

#define FX1_RAM_start		(Firmware_RAM_start+Firmware_RAM_size)
#define FX1_RAM_size		(FX1_RAM_OC_SIZE)

#define FX2_DRV_RAM_start	(FX1_RAM_start+FX1_RAM_size)
#define FX2_DRV_RAM_size	(FX2_DRV_RAM_OC_SIZE)

#define AMP_RAM_start		(FX2_DRV_RAM_start+FX2_DRV_RAM_size)
#define AMP_RAM_size		(AMP_RAM_OC_SIZE)

#define NR_RAM_start		(AMP_RAM_start+AMP_RAM_size)
#define NR_RAM_size			(NR_RAM_OC_SIZE)

#define IR_CAB_RAM_start	(NR_RAM_start+NR_RAM_size)
#define IR_CAB_RAM_size		(IR_CAB_RAM_OC_SIZE)

#define EQ_RAM_start		(IR_CAB_RAM_start+IR_CAB_RAM_size)
#define EQ_RAM_size			(EQ_RAM_OC_SIZE)

#define FX3_MOD_RAM_start	(EQ_RAM_start+EQ_RAM_size)
#define FX3_MOD_RAM_size	(FX3_MOD_RAM_OC_SIZE)

#define DLY_RAM_start		(FX3_MOD_RAM_start+FX3_MOD_RAM_size)
#define DLY_RAM_size		(DLY_RAM_OC_SIZE)

#define REVB_RAM_start		(DLY_RAM_start+DLY_RAM_size)
#define REVB_RAM_size		(REVB_RAM_OC_SIZE)

#define DRUM_RAM_start		(REVB_RAM_start+REVB_RAM_size)
#define DRUM_RAM_size		(DRUM_RAM_OC_SIZE)

#define LOOP_RAM_start		(DRUM_RAM_start+DRUM_RAM_size)
#define LOOP_RAM_size		(LOOP_RAM_OC_SIZE)

#define Tuner_RAM_start		(LOOP_RAM_start+LOOP_RAM_size)
#define Tuner_RAM_size		(Tuner_RAM_OC_SIZE)

#define OCRAM_start		(OCRAM_Start_Adders)
#define OCRAM_size		(OCRAM_TOTAL_SIZE)

#define VOIDEO_MEMORY_start		(SDRAM_Start_Adders)
#define VOIDEO_MEMORY_size		(VOIDEO_MEMORY_SIZE)

#define ALGOR_MEMORY_start		(VOIDEO_MEMORY_start+VOIDEO_MEMORY_size)
#define ALGOR_MEMORY_size		(ALGOR_MEMORY_SIZE)

#define FX2_DRV_MEMORY_start	(ALGOR_MEMORY_start+ALGOR_MEMORY_size)
#define FX2_DRV_MEMORY_size		(FX2_DRV_MEMORY_SIZE)

#define DLAY_MEMORY_start		(FX2_DRV_MEMORY_start+FX2_DRV_MEMORY_size)
#define DLAY_MEMORY_size		(DLAY_MEMORY_SIZE)

#define REVB_MEMORY_start		(DLAY_MEMORY_start+DLAY_MEMORY_size)
#define REVB_MEMORY_size		(REVB_MEMORY_SIZE)

#define FX1_MEMORY_start		(REVB_MEMORY_start+REVB_MEMORY_size)
#define FX1_MEMORY_size			(FX1_MEMORY_SIZE)

#define FX3_MOD_MEMORY_start	(FX1_MEMORY_start+FX1_MEMORY_size)
#define FX3_MOD_MEMORY_size		(FX3_MOD_MEMORY_SIZE)

#define LOOP_MEMORY_start		(FX3_MOD_MEMORY_start+FX3_MOD_MEMORY_size)
#define LOOP_MEMORY_size		(LOOP_MEMORY_SIZE)

#define AMP_MEMORY_start		(LOOP_MEMORY_start+LOOP_MEMORY_size)
#define AMP_MEMORY_size			(AMP_MEMORY_SIZE)

#endif
