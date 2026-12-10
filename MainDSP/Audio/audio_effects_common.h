/*
 * 声明效果算法共用的数值运算、缓冲区和信号处理接口。
 * Declares numerical, buffering and signal processing interfaces shared by effects.
 */

#ifndef DAFXGLOBAL_H
#define DAFXGLOBAL_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CJJLIB_VERSION 1.1f

#define USE_COTEX_CMSIS

#ifdef USE_COTEX_CMSIS
#include "arm_math.h"
#endif
#ifdef USE_SHARC_LIB
#include "vector.h"
#endif

#ifdef USE_SHARC_LIB
#define MAX_PROC_LEN 64
#else
#ifdef USE_COTEX_CMSIS
#define MAX_PROC_LEN 64
#else
#define MAX_PROC_LEN 1024
#endif
#endif

typedef float float32_t;

typedef char INT8;
typedef unsigned char UINT8;
typedef signed short INT16;
typedef unsigned short UINT16;
typedef signed int INT32;
typedef unsigned int UINT32;
typedef const int CINT32;
typedef float FLOAT32;

#define SYS_SAMPLE_RATE 44100

#define PCM_CHANNEL_STEREO 0
#define PCM_CHANNEL_MONO 1
#define PCM_CHANNEL_LEFT 2
#define PCM_CHANNEL_RIGHT 3

#define PCM_FORMAT_16BIT 0
#define PCM_FORMAT_32BIT 1
#define PCM_FORMAT_FLOAT 2

#define ENERGY_GAIN 1

#define SafeFree(buffer)         \
  if (buffer != NULL) {          \
    AS_FREE((int8_t *)(buffer)); \
    buffer = NULL;               \
  }
#define INT16DISTRICT(b, a) \
  if ((a) > 32767)          \
    b = 32767;              \
  else if ((a) < -32768)    \
    b = -32768;             \
  else                      \
    b = (int16_t)(a);
#define DISTRICT(a, MINM, MAXM) \
  if (a > (MAXM))               \
    a = (MAXM);                 \
  else if (a < (MINM))          \
    a = (MINM);
#define SA_F2I(a) (int32_t)(a + 0.5f)

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#endif

#define MIN64(a, b)      \
  offset = (int32_t)(b); \
  a = ((a) > (offset) ? (offset) : (a))

#define ZERO_PROTECT(a) \
  if (a == 0) a = 1;

#define REDZONE_CODE 0x5a

#define INT32SIZE 4
#define INT16SIZE 2
#define FLOATSIZE 4

#define DB_TABLE_LEN 80
#define MAX_GAIN_DB 48

extern float SA_GetCJJLibVersion(void);

extern int32_t const Gain_Table[DB_TABLE_LEN + 1];
extern int32_t const Sqrt_Gain_Table[DB_TABLE_LEN + 1];

extern int32_t SA_DBGain(int32_t x, int32_t db);
extern int32_t SA_DBGain_Float(int32_t x, float db);

extern int32_t CjjNorm(int32_t a, int32_t b);

extern int32_t LookUpTable(int32_t const *table, int32_t tableXScale,
                           int32_t x);
extern int32_t LookUpTable16(int16_t const *table, int32_t tableXScale,
                             int32_t x);

extern int32_t SA_getRandomNum(int32_t maxData);

extern void SA_GetRandomBuffer(void *buffer, int32_t bufferByteSize,
                               int32_t format32bitOrNot, int32_t repeatOrNot,
                               int32_t maxData);

extern int32_t Beat2Time(int32_t tempo, int32_t beat);

extern int32_t SA_Divide_Round(int32_t a, int32_t b);

extern int32_t SA_Divide_ShiftRight(int32_t a, int32_t b);

extern void SA_QuickSort(int32_t *input, int32_t *output, int32_t dataNum);

#define ENERGY_DELAY_LEN (1 << ENERGY_DELAY_LEN_BIT)
#define ENERGY_DELAY_LEN_BIT 8

typedef struct tagKEnergyVariable {
  int32_t *delayline;
  int32_t *pt;
  int32_t data;
  int32_t timer;
  int32_t maxdata;
  int32_t curenergy;
  int32_t frameLen;
} KEnergyVariable;

extern void EnergyInit(int32_t *delayline, KEnergyVariable *var);
extern void DelayEnergy(float *input, float *output, int32_t length,
                        KEnergyVariable *var);
extern void DelayNormEnergy(int32_t *input, int32_t *output, int32_t length,
                            KEnergyVariable *var);

extern void EnergyMax(int32_t *input, int32_t *output, int32_t monolength,
                      int32_t channel, KEnergyVariable *var);
extern void EnergySetFrameLen(int32_t frameLen, KEnergyVariable *var);

extern void DryWetCalc(int32_t *dry, int32_t *wet, int32_t dry_wet);

#define ZEROPASS_DELAY_LEN (1 << ZEROPASS_DELAY_LEN_BIT)
#define ZEROPASS_DELAY_LEN_BIT 8

typedef struct tagZeropassVariable {
  int32_t *delayline;
  int32_t *pt;
  INT32 data;
  INT32 timer;
  INT32 maxdata;
  INT32 curenergy;
  INT32 frameLen;
  INT32 preInput;
} ZeropassVariable;

extern void ZeropassInit(int32_t *delayline, ZeropassVariable *var);
extern void DelayZeropass(float *input, float *output, int32_t length,
                          ZeropassVariable *var);
extern void *SA_Malloc(int size);

extern void SA_Free(void *buf);

#if 0
			extern float Q_sqrt(float number);
#endif
typedef struct tagKFifo {
  int32_t sampleNum;
  int32_t byteLen;
  int32_t FifoFormatBit;
  int32_t FifoDataBit;
  int8_t *FifoEnd;
  int8_t *FifoBuffer;
  int8_t *FifoRdPt;
  int8_t *FifoWrPt;
} KFifo;

extern void FF_Init(KFifo *m_Fifo, int32_t sampleNum, int32_t bitFormat,
                    int8_t *buffer);
extern void FF_Clear(KFifo *var);
extern void FF_Reset(KFifo *var);

extern int32_t FF_GetReadSampleNum(KFifo *var);
extern void FF_AlighRdPt(KFifo *var);

extern void FF_ReadFifo(int8_t *output, int32_t sampleNum, KFifo *var);
extern void FF_ReadFifoWithoutMove(int8_t *output, int32_t sampleOffset,
                                   int32_t sampleNum, KFifo *var);
extern void FF_ReadFifoAndClear(int8_t *output, int32_t sampleNum, KFifo *var);
extern int32_t FF_ReadOneSample(int32_t sampleOffset, KFifo *var);
extern float FF_ReadOneSampleF(int32_t sampleOffset, KFifo *var);
extern int32_t FF_ReadOneSampleAndGo(KFifo *var);
extern int8_t *FF_GetRdPt(KFifo *var);
extern void FF_MoveRdPt(KFifo *var, int32_t sampleNum);

extern void FF_MoveWrPt(KFifo *var, int32_t sampleNum);
extern int8_t *FF_GetWrPt(KFifo *var);
extern void FF_SetRdDelay(int32_t sampleDelay, KFifo *var);
extern void FF_WriteFifo(int8_t *input, int32_t sampleNum, KFifo *m_Fifo);
extern void FF_WriteOneSample(int32_t input, KFifo *var);
extern void FF_OverlapFifo(int8_t *output, int32_t sampleNum,
                           int32_t sampleOffset, KFifo *var);

extern int32_t SA_Cent2Rate(int32_t cent);
#ifdef __cplusplus
}
#endif

#endif
