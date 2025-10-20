#pragma once

#include "RingBuffer.h"
#include "Envelope.h"

#define OVERSAMP 16

class OversampledOscillator {
public:
    OversampledOscillator(double sample_rate);

    double next_sample();
    void get_block(float* buffer, int n_samples);
    void set_freq(double freq);
    void set_freq_offset(double f_offset);
    void set_wavefold(double amnt);

    void set_params(double waveshape);

    void reset_phase();
    bool get_sync_reset();

private:
    bool send_reset = false;

    void next_sample_block();
    double downsample_filter();

    double sample_rate;
    double phase = 0;
    double f0 = 0;
    double f_offset = 0;
    double wavefold = 0;

    double waveshape = 0;

    double sample_block[OVERSAMP];

    //Anti-aliasing filter:
    RingBuffer<double> filter_x_hist = RingBuffer<double>(4, 0.0);
    RingBuffer<double> filter_y_hist = RingBuffer<double>(4, 0.0);
    // double num_coeffs[4] = {0.00530041, 0.01590123, 0.01590123, 0.00530041};
    // double denom_coeffs[4] = {1.0, -2.21916862, 1.71511783, -0.45354593};
    double num_coeffs[4] = {0.00078484, 0.00235453, 0.00235453, 0.00078484};
    double denom_coeffs[4] = {1., -2.60791328,  2.28899391, -0.67480189};

    Envelope pitch_envelope;
    double f0_target;
    double f0_start;



};