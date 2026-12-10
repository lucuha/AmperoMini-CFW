/*
 * 实现效果链前后的滤波、USB 输入预处理和输出限幅。
 * Implements filtering around the effects chain, USB input preprocessing and output limiting.
 */

#include "audio_pre_post_processing.h"
#include "app.h"
#define LIMITER_VALUE 2.5f

static float xCurrL, xPrevL;
static float xCurrR, xPrevR;
static float xFIRAntiAliasingL[40];
static float xFIRAntiAliasingR[40];

static float numInEmphasis[2] = {-0.1670, 0.0069};
static float denInEmphasis[1] = {-0.7153};
static float numOutEmphasis[2] = {3.4045, -2.4378};
static float denOutEmphasis[1] = {-0.0284};
static float xInL[3], yInL[3];
static float xInR[3], yInR[3];
static float xInL1[3], yInL1[3];
static float xInR1[3], yInR1[3];
static float xOutDeL[3], yOutDeL[3];
static float xOutDeR[3], yOutDeR[3];

static float numEnvelope[3] = {2.4812e-7, 0, 0};
static float denEnvelope[2] = {-1.9990, 0.9990};
static float xEnvelope[3], yEnvelope[3];

static float envelopValue;

static float outputLimitL(float xcurr, float xprev) {
  int i = 0;
  int N = 4;
  float xnl[4], ynl[4];
  float diff;
  float firOut;

  diff = (xcurr - xprev) / (N - 1);
  for (i = 0; i < N; i++) {
    xnl[i] = xprev + diff * i;
  }

  for (i = 0; i < N; i++) {
    if (xnl[i] >= LIMITER_VALUE) {
      ynl[i] = LIMITER_VALUE;
    } else if (xnl[i] < -LIMITER_VALUE) {
      ynl[i] = -LIMITER_VALUE;
    } else {
      ynl[i] = xnl[i];
    }
  }

  firOut = 0;

  for (i = 39; i > 3; i--)
    xFIRAntiAliasingL[i] = xFIRAntiAliasingL[i - 4];
  for (i = 3; i >= 0; i--)
    xFIRAntiAliasingL[i] = ynl[3 - i];
  for (i = 39; i >= 0; i--)
    firOut += coeffAntiAliasing4x18k[i] * xFIRAntiAliasingL[i];

  return firOut;
}

static float outputLimitR(float xcurr, float xprev) {
  int i = 0;
  int N = 4;
  float xnl[4], ynl[4];
  float diff;
  float firOut;

  diff = (xcurr - xprev) / (N - 1);
  for (i = 0; i < N; i++) {
    xnl[i] = xprev + diff * i;
  }

  for (i = 0; i < N; i++) {
    if (xnl[i] >= LIMITER_VALUE) {
      ynl[i] = LIMITER_VALUE;
    } else if (xnl[i] < -LIMITER_VALUE) {
      ynl[i] = -LIMITER_VALUE;
    } else {
      ynl[i] = xnl[i];
    }
  }

  firOut = 0;

  for (i = 39; i > 3; i--)
    xFIRAntiAliasingR[i] = xFIRAntiAliasingR[i - 4];
  for (i = 3; i >= 0; i--)
    xFIRAntiAliasingR[i] = ynl[3 - i];
  for (i = 39; i >= 0; i--)
    firOut += coeffAntiAliasing4x18k[i] * xFIRAntiAliasingR[i];

  return firOut;
}

void preProcessInit() {
  envelopValue = 0;

  memset(xInL, 0, sizeof(float) * 3);
  memset(yInL, 0, sizeof(float) * 3);
  memset(xInR, 0, sizeof(float) * 3);
  memset(yInR, 0, sizeof(float) * 3);
  memset(xInL1, 0, sizeof(float) * 3);
  memset(yInL1, 0, sizeof(float) * 3);
  memset(xInR1, 0, sizeof(float) * 3);
  memset(yInR1, 0, sizeof(float) * 3);
  memset(xEnvelope, 0, sizeof(float) * 3);
  memset(yEnvelope, 0, sizeof(float) * 3);
}

void preProcessUsb(float *data, uint16_t frameSize, float input_gain) {
  for (int i = 0; i < frameSize; i += 2) {
    xInL1[0] = data[i];
    firstOrderFilter(numInEmphasis, denInEmphasis, xInL1, yInL1);
    data[i] = -yInL1[0] * 1.85f;

    xInR1[0] = data[i + 1];
    firstOrderFilter(numInEmphasis, denInEmphasis, xInR1, yInR1);
    data[i + 1] = -yInR1[0] * 1.85f;
  }
}

void preProcess(float *data, uint16_t frameSize, float input_gain) {
  for (int i = 0; i < frameSize; i += 2) {
    xInL[0] = data[i];
    firstOrderFilter(numInEmphasis, denInEmphasis, xInL, yInL);
    data[i] = -1 * yInL[0];

#if MP80_GAIN == 1
    data[i + 1] = data[i];
#else    
    data[i] = data[i] * 2;
    data[i + 1] = data[i];
#endif    
  }
}

void postProcessInit() {
  memset(xOutDeL, 0, sizeof(float) * 3);
  memset(yOutDeL, 0, sizeof(float) * 3);
  memset(xOutDeR, 0, sizeof(float) * 3);
  memset(yOutDeR, 0, sizeof(float) * 3);

  memset(xFIRAntiAliasingL, 0, sizeof(float) * 40);
  memset(xFIRAntiAliasingR, 0, sizeof(float) * 40);

  xCurrL = 0;
  xPrevL = 0;
  xCurrR = 0;
  xPrevR = 0;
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
