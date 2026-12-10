/*
 * 实现 MCU 音频算法前后的滤波及输出限幅。
 * Implements filtering before and after MCU audio processing and limits the output level.
 */

#include "audio_pre_post_processing.h"

#define LIMITER_VALUE 2.7548789f

const float coeffAntiAliasing4x18k[40] = {
    -0.0001, -0.0010, -0.0018, -0.0023, -0.0017, 0.0006, 0.0046, 0.0086, 0.0101, 0.0064, -0.0036,
    -0.0176, -0.0298, -0.0323, -0.0181, 0.0159, 0.0662, 0.1229, 0.1721, 0.2008, 0.2008, 0.1721,
    0.1229, 0.0662, 0.0159, -0.0181, -0.0323, -0.0298, -0.0176, -0.0036, 0.0064, 0.0101, 0.0086,
    0.0046, 0.0006, -0.0017, -0.0023, -0.0018, -0.0010, -0.0001};

static float xFIRAntiAliasingL[40];
static float xFIRAntiAliasingR[40];

static float numInEmphasis[2] = {-0.1670, 0.0069};
static float denInEmphasis[1] = {-0.7153};
static float numOutEmphasis[2] = {3.4045, -2.4378};
static float denOutEmphasis[1] = {-0.0284};
static float xInL[3], yInL[3];
static float xInR[3], yInR[3];
static float xOutDeL[3], yOutDeL[3];
static float xOutDeR[3], yOutDeR[3];

static float xEnvelope[3], yEnvelope[3];

inline static void firstOrderFilter(float *num, float *den, float *X, float *Y) {
  Y[0] = X[0] * num[0] + X[1] * num[1] - Y[1] * den[0];
  X[1] = X[0];
  Y[1] = Y[0];
}

void preProcessInit() {
  memset(xInL, 0, sizeof(float) * 3);
  memset(yInL, 0, sizeof(float) * 3);
  memset(xInR, 0, sizeof(float) * 3);
  memset(yInR, 0, sizeof(float) * 3);
  memset(xEnvelope, 0, sizeof(float) * 3);
  memset(yEnvelope, 0, sizeof(float) * 3);
}

void preProcess(float *data, uint16_t frameSize) {
  for (int i = 0; i < frameSize; i += 2) {
    xInL[0] = data[i];
    firstOrderFilter(numInEmphasis, denInEmphasis, xInL, yInL);
    data[i] = yInL[0];

    xInR[0] = data[i + 1];
    firstOrderFilter(numInEmphasis, denInEmphasis, xInR, yInR);
    data[i + 1] = yInR[0];
  }
}

void postProcessInit() {
  memset(xOutDeL, 0, sizeof(float) * 3);
  memset(yOutDeL, 0, sizeof(float) * 3);
  memset(xOutDeR, 0, sizeof(float) * 3);
  memset(yOutDeR, 0, sizeof(float) * 3);

  memset(xFIRAntiAliasingL, 0, sizeof(float) * 40);
  memset(xFIRAntiAliasingR, 0, sizeof(float) * 40);
}

void postProcess(float *data, uint16_t frameSize) {
  for (int i = 0; i < frameSize; i += 2) { 
    xOutDeL[0] = data[i];
    firstOrderFilter(numOutEmphasis, denOutEmphasis, xOutDeL, yOutDeL);
    data[i] = yOutDeL[0];

    xOutDeR[0] = data[i + 1];
    firstOrderFilter(numOutEmphasis, denOutEmphasis, xOutDeR, yOutDeR);
    data[i + 1] = yOutDeR[0];

    if (data[i] > LIMITER_VALUE) {
      data[i] = LIMITER_VALUE;
    } else if (data[i] < -LIMITER_VALUE) {
      data[i] = -LIMITER_VALUE;
    } else {
      data[i] = data[i];
    }

    if (data[i + 1] > LIMITER_VALUE) {
      data[i + 1] = LIMITER_VALUE;
    } else if (data[i + 1] < -LIMITER_VALUE) {
      data[i + 1] = -LIMITER_VALUE;
    } else {
      data[i + 1] = data[i + 1];
    }
  }
}
