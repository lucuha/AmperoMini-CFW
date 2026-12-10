/*
 * 计算低通滤波系数并平滑 ADC 采样值。
 * Computes low-pass filter coefficients and smooths ADC samples.
 */

#include "adc_filter.h"

static float numPf1[4][3], denPf1[4][3], xPf1[4][3], yPf1[4][3];
static float numPf2[4][3], denPf2[4][3], xPf2[4][3], yPf2[4][3];

static void calcLowpassFilterCoeff1(float Freq) 
{
	float cutoff_hz, sample_rate_hz, quality_factor;
	float omega_rad_per_sample, alpha;

	for(int i=0;i<4;i++)
	{
		sample_rate_hz = 10000;
		cutoff_hz = Freq;
		quality_factor = 0.707;

		omega_rad_per_sample = 2 * PI * (cutoff_hz / sample_rate_hz);
		alpha = sinf(omega_rad_per_sample) / (2 * quality_factor);

		numPf1[i][0] = (1 - cosf(omega_rad_per_sample)) / 2;
		numPf1[i][1] = 1 - cosf(omega_rad_per_sample);
		numPf1[i][2] = numPf1[i][0];
		denPf1[i][0] = 1 + alpha;
		denPf1[i][1] = -2 * cosf(omega_rad_per_sample);
		denPf1[i][2] = 1 - alpha;
	}

	for(int i=0;i<4;i++)
	{
		sample_rate_hz = 10000;
		cutoff_hz = 2;
		quality_factor = 0.707;

		omega_rad_per_sample = 2 * PI * (cutoff_hz / sample_rate_hz);
		alpha = sinf(omega_rad_per_sample) / (2 * quality_factor);

		numPf2[i][0] = (1 - cosf(omega_rad_per_sample)) / 2;
		numPf2[i][1] = 1 - cosf(omega_rad_per_sample);
		numPf2[i][2] = numPf2[i][0];
		denPf2[i][0] = 1 + alpha;
		denPf2[i][1] = -2 * cosf(omega_rad_per_sample);
		denPf2[i][2] = 1 - alpha;
	}
}

static void SecondOrderFilterVA1(float *num, float *den, float *X, float *Y) {
  Y[0] = X[0] * num[0] + X[1] * num[1] + X[2] * num[2] - Y[1] * den[1] - Y[2] * den[2];
  Y[0] = Y[0] / den[0];
  X[2] = X[1];
  X[1] = X[0];
  Y[2] = Y[1];
  Y[1] = Y[0];
}

void ADCalgorithmInit_16(float Freq) 
{
	for(int i=0;i<(sizeof(float) * 3 * 4);i++)
	{
		((uint8_t *)xPf1)[i] = 0;
		((uint8_t *)yPf1)[i] = 0;
	}

	for(int i=0;i<(sizeof(float) * 3 * 4);i++)
	{
		((uint8_t *)xPf2)[i] = 0;
		((uint8_t *)yPf2)[i] = 0;
	}

	calcLowpassFilterCoeff1(Freq);
}

uint16_t ADCalgorithmProcess_16(uint16_t ADC_Val, uint16_t cun)
{
	xPf1[cun][0] = (float)ADC_Val;
	SecondOrderFilterVA1(numPf1[cun], denPf1[cun], xPf1[cun], yPf1[cun]);

	xPf2[cun][0] = yPf1[cun][0];
	SecondOrderFilterVA1(numPf2[cun], denPf2[cun], xPf2[cun], yPf2[cun]);

	return (uint16_t)((yPf2[cun][0]<0)?0:yPf2[cun][0]);
}
