#include "OversampledOscillator.h"

OversampledOscillator::OversampledOscillator(double sample_rate) : sample_rate(sample_rate), pitch_envelope(sample_rate) {
}

void OversampledOscillator::set_freq(double freq) {
    this->f0_start = this->f0;
    this->f0_target = freq;
    this->pitch_envelope.reset();
    this->pitch_envelope.trigger();
}

void OversampledOscillator::set_freq_offset(double offset) {
    this->f_offset = offset;
}

void OversampledOscillator::set_wavefold(double amnt) {
    this->wavefold = amnt;
}

void OversampledOscillator::set_params(double waveshape) {
    this->waveshape = waveshape;
}

void OversampledOscillator::get_block(float* buffer, int n_samples) {
    for(int t = 0; t < n_samples; t++) {
        buffer[t] = this->next_sample();
    }
}

double OversampledOscillator::next_sample() {
    double env_value = this->pitch_envelope.next_sample();
    this->f0 = env_value * this->f0_target + (1 - env_value) * this->f0_start;
    this->next_sample_block();
    // return this->sample_block[0];
    return (this->downsample_filter() + 0.15);
}

void OversampledOscillator::next_sample_block() {
    double dt = (this->f0 + this->f_offset) / (this->sample_rate * OVERSAMP);

    for(int t = 0; t < OVERSAMP; t++) {
        this->phase += dt;
        while (this->phase > 1.0) {
            this->phase -= 1.0;
            this->send_reset = true;
        }

        double saw = 2.0*this->phase - 1.0;
        double square = -std::tanh(std::sin(2 * M_PI * this->phase) * 100);
        double wave = this->waveshape * saw + (1 - this->waveshape) * square;

        this->sample_block[t] = std::sin((1 + this->wavefold) * wave);
    }
}

double OversampledOscillator::downsample_filter() {
    double first_sample = 0.0;
    for(int t = 0; t < OVERSAMP; t++) {
        double x = this->sample_block[t];

        double filter_out = x * this->num_coeffs[0] +
                            this->filter_x_hist.read(-1) * this->num_coeffs[1] +
                            this->filter_x_hist.read(-2) * this->num_coeffs[2] +
                            this->filter_x_hist.read(-3) * this->num_coeffs[3] -
                            this->filter_y_hist.read(-1) * this->denom_coeffs[1] - 
                            this->filter_y_hist.read(-2) * this->denom_coeffs[2] - 
                            this->filter_y_hist.read(-3) * this->denom_coeffs[3];

        // std::cout << "X HIST " << this->filter_x_hist.to_string() << std::endl;
        // std::cout << "Y HIST " << this->filter_y_hist.to_string() << std::endl;

        // for(int z_n = 0; z_n < 4; z_n++) {
        //     filter_out += this->filter_x_hist.read(-z_n - 1) * num_coeffs[z_n];
        //     if (z_n > 0)
        //         filter_out -= this->filter_y_hist.read(-z_n) * denom_coeffs[z_n];
        // }

        this->filter_x_hist.push(this->sample_block[t]);
        this->filter_y_hist.push(filter_out);

        if(t == 0)
            first_sample = filter_out;
    }
    return first_sample;
}

void OversampledOscillator::reset_phase() {
    this->phase = 0;
}

bool OversampledOscillator::get_sync_reset() {
    if(this->send_reset) {
        this->send_reset = false;
        return true;
    } else {
        return false;
    }
}