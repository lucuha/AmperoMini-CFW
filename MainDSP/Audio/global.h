/*
 * 声明 DSP 效果算法共用的曲线表、滤波器系数和延迟线接口。
 * Declares the control curves, filter coefficients and delay-line interfaces shared by DSP effects.
 */

#ifndef GLOBAL_H_
#define GLOBAL_H_

#include "config.h"
#include "math.h"

#define AUDIO_BUFF		(1)
#define FS						(44100)
#define PI						(3.1415926535f)
#define unit					(3045000.f)
#define UNIT					(3045000.f)
#define half					(1522500.f)
#define HALF					(1522500.f)
#define TOP_LIMI			(1.25f)
#define POW_2_12			(4096)
#define POW_2_23			(8388608)
#define upLim				(1.7f)
#define lowLim				(-1.7f)
#define UPLIM				(1.7f)
#define LOWLIM				(-1.7f)

typedef enum _BOOL { FALSE = 0, TRUE } BOOL;

typedef enum _LED_COLOUR
{
	NULL_COLOUR=0 		,
	BLUE 		,
	GREEN 		,
	QING 		,
	RED 		,
	PURPLE 	,
	YELLOW 	,
	WHITE 		,
	COLORNUM ,
}LED_COLOUR;

extern const float pow0_1[256];
extern const float pow1_5[256];
extern const float pow2[256];
extern const float pow2_5[256];
extern const float pow3[256];
extern const float pow4[256];
extern const float pow5[256];
extern const float pow6[256];

extern const float numAntiAliasing2x15k[6];
extern const float denAntiAliasing2x15k[6];
extern const float numAntiAliasing2x18k[6];
extern const float denAntiAliasing2x18k[6];
extern const float numAntiAliasing4x15k[6];
extern const float denAntiAliasing4x15k[6];
extern const float numAntiAliasing4x18k[6];
extern const float denAntiAliasing4x18k[6];

extern const float coeffAntiAliasing2x15k[40];
extern const float coeffAntiAliasing2x18k[40];
extern const float coeffAntiAliasing4x15k[40];
extern const float coeffAntiAliasing4x18k[40];

extern const float d255;

extern const float numNl1[2];
extern const float denNl1[1];
extern const float numNl2[3];
extern const float denNl2[2];
extern const float numNl3[4];
extern const float denNl3[3];

extern const float numInDe[3];
extern const float denInDe[2];
extern const float numOutDe[3];
extern const float denOutDe[2];

extern const float gNl15k8X;
extern const float gNl12k8X;
extern const float gNl15k16X;
extern const float gNl12k16X;
extern const float denNl15k8X[2];
extern const float denNl12k8X[2];
extern const float denNl15k16X[2];
extern const float denNl12k16X[2];
extern const float numHpf0[3];
extern const float denHpf0[2];
extern const float denHpf1[2];
extern const float denHpf2[2];

extern float xOut1[3];
extern float yOut1[3];
extern float xOut2[3];
extern float yOut2[3];

extern const float A25[256];
extern const float B25[256];
extern const float C25[256];

extern const float numInt14K[8][5];
extern const float numInt15K[8][5];

extern const float numInt18K[8][5];

extern const float numDec14K[20];
extern const float numDec15K[20];
extern const float numDec18K[20];

extern const float volumeline[256];

static inline float fastexp(float x);
static inline float knobRotate (float prev, float cur);

static inline void firstOrderFilter(float *num, float *den, float *X, float *Y);
static inline void secondOrderFilter(float *num, float *den, float *X, float *Y);
static inline void thirdOrderFilter(float *num, float *den, float *X, float *Y);
static inline void fourthOrderFilter(float *num, float *den, float *X, float *Y);
static inline void fiveOrderFilter(float *num, float *den, float *X, float *Y);
static inline void firstOrderFilterD(double *num, double *den, double *X, double *Y);
static inline void secondOrderFilterD(double *num, double *den, double *X, double *Y);
static inline void thirdOrderFilterD(double *num, double *den, double *X, double *Y);
static inline void fourthOrderFilterD(double *num, double *den, double *X, double *Y);
static inline void fiveOrderFilterD(double *num, double *den, double *X, double *Y);
static inline void FirstOrderFilterVA(float *num, float *den, float *X, float *Y);
static inline void SecondOrderFilterVA(float *num, float *den, float *X, float *Y);
static inline void ThirdOrderFilterVA(float *num, float *den, float *X, float *Y);
static inline void FourthOrderFilterVA(float *num, float *den, float *X, float *Y);
static inline void FiveOrderFilterVA(float *num, float *den, float *X, float *Y);
static inline void FirstOrderFilterVAD(double *num, double *den, double *X, double *Y);
static inline void SecondOrderFilterVAD(double *num, double *den, double *X, double *Y);
static inline void ThirdOrderFilterVAD(double *num, double *den, double *X, double *Y);
static inline void FourthOrderFilterVAD(double *num, double *den, double *X, double *Y);
static inline void FiveOrderFilterVAD(double *num, double *den, double *X, double *Y);
static inline void secondOrderFilterF1(float *num, float *den, float *X, float *Y);
static inline void secondOrderFilterF2(float *num, float *den, float *X, float *Y);
static inline void secondOrderFilterF3(float *num, float *den, float *X, float *Y);
static inline void butterSecondLP(float G,float *den, float *X, float *Y);
static inline void butterSecondHP(float G,float *den, float *X, float *Y);
static inline void threeOrderFilterF1(float *num, float *den, float *X, float *Y);
static inline float _HT_IIRDF2_2(float x, float b[], float a[], float v[]);
static inline float mixtrail(float dry, float wet, float mix, char trail,
                             int moduleSwitch);
static inline int outLimit(float fXin);
static inline float limit(float x);
static inline float outlimiter(float xcurr, float xprev);
static inline float limiter(float *xbuff,float *ybuff);
static inline void buffOpsInt(float x, float *xbuff);
static inline void buffOpsDec(float *ynl, float *ybuff);
static inline void firInt(float *xbuff, float *xnl);
static inline void firInt14K(float *xbuff, float *xnl);
static inline void firInt15K(float *xbuff, float *xnl);
static inline float firDec(float *ybuff);
static inline float firDec14K(float *ybuff);
static inline float firDec15K(float *ybuff);

static inline void my_memset(float *data, float c, uint32_t n);

float delayLine(float xIn, float* delayBuf, int delayLen, int* wrPtr);
float delayLineVar(float xIn, float* delayBuf, float* delayLen, float* delayLenOld, float knobSize, float* knobSizeOld, int minLen, int maxLen, int* wrPtr);
float allpassFilter(float xIn, float* apBuf, int apLen, int* wrPtr, float gain);
float allpassFilterVar(float xIn, float* apBuf, float* apLen, float* apLenOld,  float knobSize, float* knobSizeOld, int minLen, int maxLen,  int* wrPtr, float gain);
float combFilter(float xIn, float* combBuf, int cbLen, int* wrPtr, float gain);
float combLpFilter(float xIn, float* combBuf, int cbLen, int* wrPtr, float gain, float* num, float* den, float* X, float* Y);
float combFilterVar(float xIn, float* combBuf, float* cbLen, float* cbLenOld, float knobSize, float* knobSizeOld, int minLen, int maxLen, int* wrPtr, float gain);
float combLpFilterVar(float xIn, float* combBuf, float* cbLen, float* cbLenOld, float knobSize, float* knobSizeOld, int minLen, int maxLen, int* wrPtr, float gain, float* num, float* den, float* X, float* Y);

inline static float fastexp(float x) {
  x = 1 + x / 1024;

  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;

  return x;
}

inline static float knobRotateDelta(float prev, float cur, float delta) {
  if (prev != cur) {
    if (cur > prev) {
      prev = prev + delta;
      if (prev >= cur) {
        prev = cur;
      }
    } else {
      prev = prev - delta;
      if (prev <= cur) {
        prev = cur;
      }
    }
  } else {
    prev = cur;
  }

  return prev;
}

inline static float knobRotate (float prev, float cur)
{
#if 0
	if (prev > cur + 0.0005f) {
		cur = prev - 0.0005f;
	}
	else if (prev < cur - 0.0005f) {
		cur = prev + 0.0005f;
	}
	if (cur < 0.0005f) {
		cur = 0.0f;
	}
	return cur;
#endif
	if(prev != cur)
	{
		if(cur > prev)
		{
			prev = prev + 0.0005f;
			if(prev >= cur) {
				prev = cur;
			}
		}
		else
		{
			prev = prev - 0.0005f;
			if(prev <= cur) {
				prev = cur;
			}
		}
	}
	else{ prev = cur; }

	return prev;
}

inline static void firstOrderFilter(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] - Y[1] * den[0];
	X[1] = X[0];
	Y[1] = Y[0];
}

inline static void secondOrderFilter(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void thirdOrderFilter(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3]
		       - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void fourthOrderFilter(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]
		       - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2] - Y[4] * den[3];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void fiveOrderFilter(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4] + X[5] * num[5]
		       - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2] - Y[4] * den[3] - Y[5] * den[4];
	X[5] = X[4];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[5] = Y[4];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void firstOrderFilterD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] - Y[1] * den[0];
	X[1] = X[0];
	Y[1] = Y[0];
}

inline static void secondOrderFilterD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void thirdOrderFilterD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3]
			   - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void fourthOrderFilterD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]
			   - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2] - Y[4] * den[3];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void fiveOrderFilterD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4] + X[5] * num[5]
			   - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2] - Y[4] * den[3] - Y[5] * den[4];
	X[5] = X[4];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[5] = Y[4];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FirstOrderFilterVA(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] - Y[1] * den[1] ;
	Y[0] = Y[0] / den[0];
	X[1] = X[0];
	Y[1] = Y[0];
}

inline static void SecondOrderFilterVA(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] - Y[1] * den[1] - Y[2] * den[2];
	Y[0] = Y[0] / den[0];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void ThirdOrderFilterVA(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3]
		- Y[1] * den[1] - Y[2] * den[2] - Y[3] * den[3];
	Y[0] = Y[0] / den[0];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FourthOrderFilterVA(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]
		       - Y[1] * den[1] - Y[2] * den[2] - Y[3] * den[3] - Y[4] * den[4];
	Y[0] = Y[0] / den[0];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FiveOrderFilterVA(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]+ X[5] * num[5]
	           - Y[1] * den[1]  - Y[2] * den[2] - Y[3] * den[3]  - Y[4] * den[4] - Y[5] * den[5];
	Y[0] = Y[0] / den[0];
	X[5] = X[4];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[5] = Y[4];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FirstOrderFilterVAD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] - Y[1] * den[1] ;
	Y[0] = Y[0] / den[0];
	X[1] = X[0];
	Y[1] = Y[0];
}

inline static void SecondOrderFilterVAD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] - Y[1] * den[1] - Y[2] * den[2];
	Y[0] = Y[0] / den[0];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void ThirdOrderFilterVAD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3]
		- Y[1] * den[1] - Y[2] * den[2] - Y[3] * den[3];
	Y[0] = Y[0] / den[0];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FourthOrderFilterVAD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]
			   - Y[1] * den[1] - Y[2] * den[2] - Y[3] * den[3] - Y[4] * den[4];
	Y[0] = Y[0] / den[0];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void FiveOrderFilterVAD(double *num, double *den, double *X, double *Y)
{
	Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] + X[3] * num[3] + X[4] * num[4]+ X[5] * num[5]
	          - Y[1] * den[1]  - Y[2] * den[2] - Y[3] * den[3]  - Y[4] * den[4] - Y[5] * den[5];
	Y[0] = Y[0] / den[0];
	X[5] = X[4];
	X[4] = X[3];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[5] = Y[4];
	Y[4] = Y[3];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void secondOrderFilterF1(float *num, float *den, float *X, float *Y)
{
	Y[0] = (X[0] + X[2])* num[0] + X[1] * num[1] - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void secondOrderFilterF2(float *num, float *den, float *X, float *Y)
{
	Y[0] = X[0]  + X[1]* num[0] + X[2]* num[1] - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void secondOrderFilterF3(float *num, float *den, float *X, float *Y)
{
	Y[0] = (X[0] - X[2])* num[0] - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void butterSecondLP(float G,float *den, float *X, float *Y)
{
	Y[0] = (X[0]  + X[1] +X[1] + X[2])*G - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void butterSecondHP(float G,float *den, float *X, float *Y)
{
	Y[0] = (X[0]  - X[1] - X[1] + X[2])*G - Y[1] * den[0] - Y[2] * den[1];
	X[2] = X[1];
	X[1] = X[0];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

inline static void threeOrderFilterF1(float *num, float *den, float *X, float *Y)
{
	Y[0] = (X[0]+X[3]) * num[0] + (X[1]+X[2])  * num[1] - Y[1] * den[0] - Y[2] * den[1] - Y[3] * den[2];
	X[3] = X[2];
	X[2] = X[1];
	X[1] = X[0];
	Y[3] = Y[2];
	Y[2] = Y[1];
	Y[1] = Y[0];
}

static inline float _HT_IIRDF2_2(float x, float b[], float a[], float v[]) {
  v[0] = x - a[1] * v[2] - a[0] * v[1];
  float y = b[2] * v[2] + b[1] * v[1] + b[0] * v[0];
  v[2] = v[1];
  v[1] = v[0];
  return y;
}
static inline float mixtrail(float dry, float wet, float mix, char trail,
                             int moduleSwitch) {
  float output;

  if (mix < 0.5f) {
    output = dry + wet * (mix * mix * 4);
  } else {
    if (moduleSwitch == 0 && trail == 1) {
      output = dry + wet;
    } else {
      output = dry * ((1 - mix) * (1 - mix) * 4) + wet;
    }
  }

  return output;
}
inline static int outLimit(float fXin)
{
	int iXout;
	iXout = (int)fXin;
	if (iXout >= POW_2_23 - 1) {
		iXout = POW_2_23 - 1;
	}
	else if (iXout < -POW_2_23) {
		iXout = -POW_2_23;
	}
	return iXout;
}

inline static float limit(float x)
{
	if(x < -1.7f){
		x = -1.7f;
	}
	else if(x > 1.7f){
		x = 1.7f;
	}
	return x;
}

inline static void buffOpsInt(float x, float *xbuff)
{
	int i;
	for(i = 4; i >0; i --){
		xbuff[i] = xbuff[i-1];
	}
	xbuff[0] = x;
}

inline static void buffOpsDec(float *ynl, float *ybuff)
{
	int i;
	for(i = 39; i >7; i --){
		ybuff[i] = ybuff[i-8];
	}
	for(i = 7; i >=0; i --){
		ybuff[i] = ynl[7-i];
	}
}

inline static float outlimiter(float xcurr, float xprev)
{
	float xnl[8],ynl,diff;
	int i;
	int N = 8;
	diff = (xcurr - xprev) * 0.125f;
	for (i = 0;i < N; i++){
		xnl[i] = xprev + diff * (float)(i+1);
	}
	for (i = 0;i < N; i++)
	{
		if (xnl[i] >= 1.7f) {
			ynl = 1.7f;
		}
		else if (xnl[i] < -1.7f) {
			ynl = -1.7f;
		}
		else {
			ynl = xnl[i];
		}

		xOut1[0] = ynl;
		butterSecondLP(gNl12k8X,(float *)denNl12k8X, xOut1, yOut1);
		xOut2[0] = yOut1[0];
		butterSecondLP(gNl12k8X,(float *)denNl12k8X, xOut2, yOut2);
	}
	return yOut2[0];
}

inline static float limiter(float *xbuff,float *ybuff)
{
	float y;
	float xlim[8], ylim[8];
	firInt(xbuff, xlim);
	int i,N =8;
	for (i=0;i<N;i++)
	{
		if (xlim[i] > upLim){
			ylim[i] = upLim;
		}
		else if(xlim[i] < lowLim){
			ylim[i] = lowLim;
		}
		else{
			ylim[i] = xlim[i];
		}
	}
	buffOpsDec(ylim,ybuff);
	y = firDec(ybuff);
	return y;
}

inline static void firInt(float *xbuff, float *xnl)
{
	int N = 8;
	int i = 0;
	for (i = 0; i < N; i ++) {
			xnl[i] =  (xbuff[0] * numInt18K[i][0] + xbuff[1] * numInt18K[i][1]  + xbuff[2] * numInt18K[i][2] + xbuff[3] * numInt18K[i][3] + xbuff[4] * numInt18K[i][4]) *N;
	}
}

inline static void firInt14K(float *xbuff, float *xnl)
{
	int N = 8;
	int i = 0;
	for (i = 0; i < N; i ++) {
		xnl[i] =  (xbuff[0] * numInt14K[i][0] + xbuff[1] * numInt14K[i][1]  + xbuff[2] * numInt14K[i][2] + xbuff[3] * numInt14K[i][3] + xbuff[4] * numInt14K[i][4]) *N;
	}
}

inline static void firInt15K(float *xbuff, float *xnl)
{
	int N = 8;
	int i = 0;
	for (i = 0; i < N; i ++) {
		xnl[i] =  (xbuff[0] * numInt15K[i][0] + xbuff[1] * numInt15K[i][1]  + xbuff[2] * numInt15K[i][2] + xbuff[3] * numInt15K[i][3] + xbuff[4] * numInt15K[i][4]) *N;
	}
}

inline static float firDec(float *ybuff)
{
	int N = 20;
	int i = 0;
	float sum = 0.0f;
	for (i = 0; i <N; i ++) {
		sum = sum + (ybuff[i] + ybuff[39-i]) * numDec18K[i];
	}
	return sum;
}

inline static float firDec14K(float *ybuff)
{
	int N = 20;
	int i = 0;
	float sum = 0.0f;
	for (i = 0; i <N; i ++) {
		sum = sum + (ybuff[i] + ybuff[39-i]) * numDec14K[i];
	}
	return sum;
}

inline static float firDec15K(float *ybuff)
{
	int N = 20;
	int i = 0;
	float sum = 0.0f;
	for (i = 0; i <N; i ++) {
		sum = sum + (ybuff[i] + ybuff[39-i]) * numDec15K[i];
	}
	return sum;
}

inline static void my_memset(float *data, float c, uint32_t n)
{
    int i;

    for(i = 0 ; i < n ; i++)
    {
        data[i] = c;   
    }   
}

#endif
