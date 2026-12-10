/*
 * 使用可调制的延迟线和滤波器实现测试用颤音效果。
 * Implements a test vibrato effect with modulated delay lines and filters.
 */

#include "global.h"
#include <string.h>

#define TEST_ALGO_PRE_DELAY_SAMPLES 10
#define TEST_ALGO_MOD_DELAY_SAMPLES 79
#define TEST_ALGO_DELAY_BUFFER_SAMPLES 100

static int j;
static const float modRateMin = 2.2676e-06;
static const float modRateMax = 2.2676e-04;
static float modRate, modRateOld;

static float modDelayBuffer[2][TEST_ALGO_DELAY_BUFFER_SAMPLES];
static int modDelayWriteIndex[2];
static int modDelayReadIndex[2];

static float num1[3], den1[3], xPf1[3], yPf1[3];
static float num2[3], den2[3], x2[3], y2[3];
static float num4[5], den4[5], x4L[5], y4L[5], x4R[5], y4R[5];
static float num5[3], den5[3], x5L[3], y5L[3], x5R[3], y5R[3];
static float num6[4], den6[4], x6L[4], y6L[4], x6R[4], y6R[4];

static float knobDepth, knobDepthOld;
static float knobRate, knobRateOld;
static float knobSync, knobSyncOld;

static float getModRate(int isSync, int knobValue, uint16_t tapTempo) {
  float subdivision_beats;
  float cycles_per_sample;

  if (isSync == 1) {
    if (knobValue == 0) {
      subdivision_beats = 4.f;
    } else if (knobValue == 1) {
      subdivision_beats = 2.f;
    } else if (knobValue == 2) {
      subdivision_beats = 3.f;
    } else if (knobValue == 3) {
      subdivision_beats = 1.3333333f;
    } else if (knobValue == 4) {
      subdivision_beats = 1.f;
    } else if (knobValue == 5) {
      subdivision_beats = 1.5f;
    } else if (knobValue == 6) {
      subdivision_beats = 0.6666667f;
    } else if (knobValue == 7) {
      subdivision_beats = 0.5f;
    } else if (knobValue == 8) {
      subdivision_beats = 0.75f;
    } else if (knobValue == 9) {
      subdivision_beats = 0.3333333f;
    } else if (knobValue == 10) {
      subdivision_beats = 0.25f;
    } else {
      subdivision_beats = 1.f;
    }

    cycles_per_sample = 1.f / (tapTempo * 44.1 * subdivision_beats);
  } else {
    cycles_per_sample = modRateMin + (modRateMax - modRateMin) * (pow1_5[knobValue]);
  }

  return cycles_per_sample;
}

static void modDelayLineInit() {
  modDelayWriteIndex[0] = 0;
  modDelayWriteIndex[1] = 0;
  modDelayReadIndex[0] = 0;
  modDelayReadIndex[1] = 0;

  memset(modDelayBuffer, 0, sizeof(modDelayBuffer));
}

static float modDelayLine(float input, float length, int i) {
  int whole_delay_samples = (int)length;
  float fractional_delay = length - whole_delay_samples;

  modDelayBuffer[i][modDelayWriteIndex[i]++] = input;

  if (modDelayWriteIndex[i] > TEST_ALGO_DELAY_BUFFER_SAMPLES - 1) {
    modDelayWriteIndex[i] = 0;
  }

  modDelayReadIndex[i] = modDelayWriteIndex[i] - whole_delay_samples;

  if (modDelayReadIndex[i] < 0) {
    modDelayReadIndex[i] += TEST_ALGO_DELAY_BUFFER_SAMPLES;
  }

  float delay_sample = modDelayBuffer[i][modDelayReadIndex[i]];

  modDelayReadIndex[i] -= 1;

  if (modDelayReadIndex[i] < 0) {
    modDelayReadIndex[i] += TEST_ALGO_DELAY_BUFFER_SAMPLES;
  }

  float previous_delay_sample = modDelayBuffer[i][modDelayReadIndex[i]];

  return previous_delay_sample * fractional_delay + delay_sample * (1.f - fractional_delay);
}

static void calcPreFilterCoeff() {
  num1[0] = -5.389610674f;
  num1[1] = -0.3199823952f;
  num1[2] = 5.069628279f;
  den1[0] = 1;
  den1[1] = 0.123082616f;
  den1[2] = -0.4831178256f;

  num2[0] = 0.690353963f;
  num2[1] = 1.380707926f;
  num2[2] = 0.690353963f;
  den2[0] = 1;
  den2[1] = 0.8758875846f;
  den2[2] = 0.8855282673f;
}

static void calcPostFilterCoeff() {
  num4[0] = 0.1167111877f;
  num4[1] = 0.2334223754f;
  num4[2] = 0.0f;
  num4[3] = -0.2334223754f;
  num4[4] = -0.1167111877f;
  den4[0] = 1;
  den4[1] = -1.247839415f;
  den4[2] = 0.6399806714f;
  den4[3] = -0.5399928363f;
  den4[4] = 0.1492166414f;

  num5[0] = 0.510313247f;
  num5[1] = 1.020626494f;
  num5[2] = 0.510313247f;
  den5[0] = 1;
  den5[1] = 0.4013300151f;
  den5[2] = 0.6399229729f;

  num6[0] = -0.1931397056f;
  num6[1] = 0.1379380063f;
  num6[2] = 0.1931397056f;
  num6[3] = -0.1379380063f;
  den6[0] = 1;
  den6[1] = -0.9852522132f;
  den6[2] = -0.9091520024f;
  den6[3] = 0.8949368706f;
}

void testAlgorithmInit(uint16_t *knob, uint16_t *tapTempo) {
  knobDepthOld = knob[0] * d255;
  knobRateOld = knob[1];
  knobSyncOld = knob[2];

  j = 0;

  modRateOld = 0;

  modDelayLineInit();

  memset(xPf1, 0, sizeof(float) * 3);
  memset(yPf1, 0, sizeof(float) * 3);
  memset(x2, 0, sizeof(float) * 3);
  memset(y2, 0, sizeof(float) * 3);
  memset(x4L, 0, sizeof(float) * 5);
  memset(y4L, 0, sizeof(float) * 5);
  memset(x4R, 0, sizeof(float) * 5);
  memset(y4R, 0, sizeof(float) * 5);
  memset(x5L, 0, sizeof(float) * 3);
  memset(y5L, 0, sizeof(float) * 3);
  memset(x5R, 0, sizeof(float) * 3);
  memset(y5R, 0, sizeof(float) * 3);
  memset(x6L, 0, sizeof(float) * 4);
  memset(y6L, 0, sizeof(float) * 4);
  memset(x6R, 0, sizeof(float) * 4);
  memset(y6R, 0, sizeof(float) * 4);

  calcPreFilterCoeff();
  calcPostFilterCoeff();
}

void testAlgorithmProcess(float *data, uint16_t frameSize, uint16_t *knob, uchar *bypassType, uchar *moduleSwitch, uint16_t *tapTempo, uint16_t *extParam) {
  int i = 0;
  float inputL, inputR;
  float outputL, outputR, output;
  float T, rate;
  float oscL, oscR;
  float normalizeOscL, normalizeOscR;
  float delayLengthL, delayLengthR;
  float modOutL, modOutR;

  knobDepth = knob[0] * d255;
  knobRate = knob[1];
  knobSync = knob[2];

  modRate = getModRate(knobSync, knobRate, *tapTempo);

  float OneOverSampleFrames = 2.2676e-04;
  float knobDepthDelta = (knobDepth - knobDepthOld) * OneOverSampleFrames;
  float rateDelta = (modRate - modRateOld) * OneOverSampleFrames;

  for (i = 0; i < frameSize; i += 2) {
    if (1) {
      inputL = data[i];
      inputR = data[i + 1];

      knobDepthOld += knobDepthDelta;
      modRateOld += rateDelta;

      T = 1.f / modRateOld;

      oscL = sinf(2 * PI * modRateOld * j);
      oscR = -oscL;

      j++;
      if (j >= T) j = 0;

      normalizeOscL = (oscL + 1) * 0.5;
      normalizeOscR = (oscR + 1) * 0.5;

      delayLengthL = TEST_ALGO_PRE_DELAY_SAMPLES + 10 + (TEST_ALGO_MOD_DELAY_SAMPLES - 10) * normalizeOscL * knobDepthOld;
      delayLengthR = TEST_ALGO_PRE_DELAY_SAMPLES + 10 + (TEST_ALGO_MOD_DELAY_SAMPLES - 10) * normalizeOscR * knobDepthOld;

      xPf1[0] = inputL;
      SecondOrderFilterVA(num1, den1, xPf1, yPf1);
      x2[0] = yPf1[0];
      SecondOrderFilterVA(num2, den2, x2, y2);

      modOutL = modDelayLine(y2[0], delayLengthL, 0);
      modOutR = modDelayLine(y2[0], delayLengthR, 1);

      x4L[0] = modOutL;
      FourthOrderFilterVA(num4, den4, x4L, y4L);
      x4R[0] = modOutR;
      FourthOrderFilterVA(num4, den4, x4R, y4R);

      x5L[0] = y4L[0];
      SecondOrderFilterVA(num5, den5, x5L, y5L);
      x5R[0] = y4R[0];
      SecondOrderFilterVA(num5, den5, x5R, y5R);

      x6L[0] = y5L[0];
      ThirdOrderFilterVA(num6, den6, x6L, y6L);
      x6R[0] = y5R[0];
      ThirdOrderFilterVA(num6, den6, x6R, y6R);

      data[i] = y6L[0];
      data[i + 1] = y6R[0];
    } else {
      data[i] = data[i];
      data[i + 1] = data[i + 1];
    }
  }
}
