#include "heart_rate.h"
#include "arm_math.h"
#include <math.h>

#define FFT_SIZE   512
#define FS         80.0f   // sampling rate per LED (Hz)

// Internal buffers
static arm_rfft_fast_instance_f32 fft;
static float32_t x[FFT_SIZE];
static float32_t fft_out[FFT_SIZE];
static float32_t mag[FFT_SIZE/2];

void HeartRate_Init(void)
{
    arm_rfft_fast_init_f32(&fft, FFT_SIZE);
}

float HeartRate_Compute(uint16_t *buf, int n)
{
    if (n != FFT_SIZE) {
        // safety: make sure N_SAMPLES == FFT_SIZE
        return 0.0f;
    }

    // 1) Convert to float & remove DC
    float32_t mean = 0.0f;
    for (int i = 0; i < n; i++) {
        mean += (float32_t)buf[i];
    }
    mean /= n;

    for (int i = 0; i < n; i++) {
        x[i] = (float32_t)buf[i] - mean;
    }

    // 2) Hamming window
    for (int i = 0; i < n; i++) {
        float w = 0.54f - 0.46f * arm_cos_f32(2.0f * PI * i / (n - 1));
        x[i] *= w;
    }

    // 3) FFT
    arm_rfft_fast_f32(&fft, x, fft_out, 0);

    // 4) Magnitude spectrum
    for (int i = 0; i < n/2; i++) {
        float re = fft_out[2*i];
        float im = fft_out[2*i + 1];
        mag[i] = sqrtf(re*re + im*im);
    }

    // 5) Search only in a realistic HR band (0.8–3 Hz → 48–180 BPM)
    float f_min = 0.8f;   // Hz
    float f_max = 3.0f;   // Hz

    int k_min = (int)ceilf(f_min * n / FS);
    int k_max = (int)floorf(f_max * n / FS);

    if (k_min < 1)          k_min = 1;
    if (k_max > n/2 - 1)    k_max = n/2 - 1;

    int peak = k_min;
    float maxv = mag[k_min];

    for (int k = k_min + 1; k <= k_max; k++) {
        if (mag[k] > maxv) {
            maxv = mag[k];
            peak = k;
        }
    }

    // 6) Convert bin index to BPM
    float freq = (float)peak * (FS / (float)n);  // Hz
    float bpm  = freq * 60.0f;

    return bpm;
}
