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
typedef struct {
  float x, y;
} InputHistory;
static InputHistory guitarHistory, drumHistory;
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

  guitarHistory = (InputHistory){0};
  drumHistory = (InputHistory){0};
  memset(xEnvelope, 0, sizeof(float) * 3);
  memset(yEnvelope, 0, sizeof(float) * 3);
}

static inline float inputEmphasis(int32_t pcm, InputHistory *h) {
  const float x = (float)pcm * RCPUNIT;
  const float y = x * numInEmphasis[0] + h->x * numInEmphasis[1] - h->y * denInEmphasis[0];
  h->x = x;
  h->y = y;
  return -y;
}

/* One stereo block. The guitar input is mono; both output meters have
 * always used the left drum sample. The audible stereo drum mix in the
 * codec ISR is separate. Bypass requests only the dry USB copy and must
 * not advance the drum filter or change the meters. */
void preProcessPcm(int32_t *input, int32_t *usbDry, const int32_t *drum) {
  InputHistory guitar = guitarHistory, meter = drumHistory;
  for (int frame = 0; frame < AUDIO_HALF_FRAME_LEN; ++frame) {
    const int i = 2 * frame;
    float sample = inputEmphasis(input[i], &guitar);
#if MP80_GAIN != 1
    sample *= 2;
#endif
    /* Preserve the original integer quantization before the looper and FX. */
    const int32_t pcm = (int32_t)(sample * UNIT);
    usbDry[i] = usbDry[i + 1] = pcm;
    if (drum) {
      const float level = inputEmphasis(drum[i], &meter) * 1.85f;
      gain_detector[0][frame] = sample;
      gain_detector[1][frame] = gain_detector[2][frame] = level;
      input[i] = input[i + 1] = pcm;
    }
  }
  guitarHistory = guitar;
  drumHistory = meter;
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
  if (!frameSize)
    return;
  float xl=xOutDeL[1], yl=yOutDeL[1], xr=xOutDeR[1], yr=yOutDeR[1];
  for (int i=0; i<frameSize; i+=2) {
    const float in_l=data[i], in_r=data[i+1];
    yl=in_l*numOutEmphasis[0]+xl*numOutEmphasis[1]-yl*denOutEmphasis[0];
    yr=in_r*numOutEmphasis[0]+xr*numOutEmphasis[1]-yr*denOutEmphasis[0];
    xl=in_l;
    xr=in_r;
    /* The feedback sees the unclipped values, as before. */
    data[i]=yl>LIMITER_VALUE ? LIMITER_VALUE : yl<-LIMITER_VALUE ? -LIMITER_VALUE : yl;
    data[i+1]=yr>LIMITER_VALUE ? LIMITER_VALUE : yr<-LIMITER_VALUE ? -LIMITER_VALUE : yr;
  }
  xOutDeL[0]=xOutDeL[1]=xl;
  xOutDeR[0]=xOutDeR[1]=xr;
  yOutDeL[0]=yOutDeL[1]=yl;
  yOutDeR[0]=yOutDeR[1]=yr;
}
