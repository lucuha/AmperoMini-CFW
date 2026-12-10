/*
 * 计算全局均衡器系数，并对音频帧应用均衡与输出增益。
 * Computes global equalizer coefficients and applies equalization and output gain to audio frames.
 */

#include "global.h"
#include <string.h>

static float numPeak[3], denPeak[3], xPeak[2][3], yPeak[2][3];
/* 按 a0 归一化的峰值滤波系数，供 secondOrderFilter 使用（den 为 {a1, a2}）。
 * Peak filter coefficients normalized by a0 for secondOrderFilter (den is {a1, a2}). */
static float numPeakNorm[3], denPeakNorm[2];
static float numTilt[3], denTilt[2], xTilt[2][3], yTilt[2][3];

static float knobLowShelfFreq, knobLowShelfFreqOld;
static float knobLowShelfDbGain, knobLowShelfDbGainOld;
static float knobFreq, knobFreqOld;
static float knobQ, knobQOld;
static float knobDbGain, knobDbGainOld;
static float knobHiShelfFreq, knobHiShelfFreqOld;
static float knobHiShelfDbGain, knobHiShelfDbGainOld;
static float knobVolume, knobVolumeOld;

static void peaking(float f0, float Q, float dbGain, float *num, float *den) {
  if (Q < 0.1) Q = 0.1;

  float w0 = 2 * PI * (f0 / FS);
  float a = sinf(w0) / (2 * Q);
  float A = powf(10, dbGain / 40.f);

  num[0] = 1 + a * A;
  num[1] = -2 * cosf(w0);
  num[2] = 1 - a * A;
  den[0] = 1 + (a / A);
  den[1] = num[1];
  den[2] = 1 - (a / A);
}

static void UpdatePeakFilter(void) {
  float inv_a0;

  peaking(knobFreqOld, knobQOld, knobDbGainOld, numPeak, denPeak);
  inv_a0 = 1.0f / denPeak[0];
  numPeakNorm[0] = numPeak[0] * inv_a0;
  numPeakNorm[1] = numPeak[1] * inv_a0;
  numPeakNorm[2] = numPeak[2] * inv_a0;
  denPeakNorm[0] = denPeak[1] * inv_a0;
  denPeakNorm[1] = denPeak[2] * inv_a0;
}

static void tiltEQ(float bassFc, float bassDbGain, float trebleFc,
                   float trebleDbGain, float *num, float *den) {
  float Boost_T = powf(10, trebleDbGain / 20.f);
  float Boost_B = powf(10, bassDbGain / 20.f);
  float Freq_T = trebleFc;
  float Freq_B = bassFc;

  float A_T = tanf(PI * Freq_T / FS);
  float A_B = tanf(PI * Freq_B / FS);
  float Knum_T = 2 / (1 + (1 / Boost_T));
  float Kden_T = 2 / (1 + Boost_T);
  float Knum_B = 2 / (1 + (1 / Boost_B));
  float Kden_B = 2 / (1 + Boost_B);

  float a10 = A_T + Kden_T;
  float b10 = A_T + Knum_T;
  float a11 = A_T - Kden_T;
  float b11 = A_T - Knum_T;
  float a20 = (A_B * Kden_B) + 1;
  float b20 = (A_B * Knum_B) - 1;
  float a21 = (A_B * Kden_B) - 1;
  float b21 = (A_B * Knum_B) + 1;
  float a0 = a10 * a20;

  num[0] = (b10 * b20) / a0;
  num[1] = ((b10 * b21) + (b11 * b20)) / a0;
  num[2] = (b11 * b21) / a0;
  den[0] = ((a10 * a21) + (a11 * a20)) / a0;
  den[1] = a11 * a21 / a0;
}

void GlobalEQInit(uint16_t *knob, uint16_t *tapTempo) {
  knobLowShelfFreqOld = (float)knob[0];
  knobLowShelfDbGainOld = (float)knob[1] - 12;
  knobFreqOld = (float)knob[2];
  knobQOld = (float)knob[3] * 0.1;
  knobDbGainOld = (float)knob[4] - 12;
  knobHiShelfFreqOld = (float)knob[5];
  knobHiShelfDbGainOld = (float)knob[6] - 12;
  knobVolumeOld = (float)knob[7] * 0.01;

  memset(xPeak, 0, sizeof(xPeak));
  memset(yPeak, 0, sizeof(yPeak));
  memset(xTilt, 0, sizeof(xTilt));
  memset(yTilt, 0, sizeof(yTilt));

  UpdatePeakFilter();
  tiltEQ(knobLowShelfFreqOld, knobLowShelfDbGainOld, knobHiShelfFreqOld, knobHiShelfDbGainOld, numTilt, denTilt);
}

void GlobalEQProcess(float *data, uint16_t frameSize, uint16_t *knob, uchar *bypassType, uchar *moduleSwitch, uint16_t *tapTempo, uint16_t *extParam) {
  int i = 0;
  float inputL, inputR;
  float output;

  knobLowShelfFreq = (float)knob[0];
  knobLowShelfDbGain = (float)knob[1] - 12;
  knobFreq = (float)knob[2];
  knobQ = (float)knob[3] * 0.1;
  knobDbGain = (float)knob[4] - 12;
  knobHiShelfFreq = (float)knob[5];
  knobHiShelfDbGain = (float)knob[6] - 12;
  knobVolume = (float)knob[7] * 0.01;

  knobVolumeOld = knobRotateDelta(knobVolumeOld, knobVolume, 0.005);

  if (!*moduleSwitch) {
    return;
  }

  /* 旋钮在一帧内不变，系数只需每帧检查一次。 / Knobs do not change within a frame, so check coefficients once per frame. */
  if (knobFreqOld != knobFreq || knobQOld != knobQ || knobDbGainOld != knobDbGain) {
    knobFreqOld = knobFreq;
    knobQOld = knobQ;
    knobDbGainOld = knobDbGain;
    UpdatePeakFilter();
  }

  if (knobLowShelfFreqOld != knobLowShelfFreq || knobLowShelfDbGainOld != knobLowShelfDbGain || knobHiShelfFreqOld != knobHiShelfFreq || knobHiShelfDbGainOld != knobHiShelfDbGain) {
    knobLowShelfFreqOld = knobLowShelfFreq;
    knobLowShelfDbGainOld = knobLowShelfDbGain;
    knobHiShelfFreqOld = knobHiShelfFreq;
    knobHiShelfDbGainOld = knobHiShelfDbGain;
    tiltEQ(knobLowShelfFreqOld, knobLowShelfDbGainOld, knobHiShelfFreqOld, knobHiShelfDbGainOld, numTilt, denTilt);
  }

  for (i = 0; i < frameSize; i += 2) {
    inputL = data[i];
    inputR = data[i + 1];

    xPeak[0][0] = inputL;
    secondOrderFilter(numPeakNorm, denPeakNorm, xPeak[0], yPeak[0]);
    xTilt[0][0] = yPeak[0][0];
    secondOrderFilter(numTilt, denTilt, xTilt[0], yTilt[0]);

    xPeak[1][0] = inputR;
    secondOrderFilter(numPeakNorm, denPeakNorm, xPeak[1], yPeak[1]);
    xTilt[1][0] = yPeak[1][0];
    secondOrderFilter(numTilt, denTilt, xTilt[1], yTilt[1]);

    data[i] = yTilt[0][0] * 2 * knobVolumeOld;
    data[i + 1] = yTilt[1][0] * 2 * knobVolumeOld;
  }
}
