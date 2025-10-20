#include "PolynomialOscillator.h"

PolynomialOscillator::PolynomialOscillator(double sample_rate) : sample_rate(sample_rate) {
}

double PolynomialOscillator::poly_blep() {
    double t = this->phase;
    double dt = (this->f0 / this->sample_rate) * this->alias_factor();

    if(t < dt) {
        t /= dt;
        return (t+t - t*t - 1.0) * last_reset;
    } else if (t > reset_point - dt) {
        t = (t - reset_point) / dt;
        return (t+t + t*t + 1.0) * reset_point;
    } else {
        return 0.0;
    }
}

double PolynomialOscillator::next_sample() {
    double dt = this->f0 / this->sample_rate;
    this->phase += dt;

    if(this->reset_receive) {
        this->reset_point = this->phase + dt * this->alias_factor();
        this->reset_receive = false;
        // this->phase = 0;
    }

    double saw = 2.0 * this->phase - 1.0;
    double blep = this->poly_blep();

    while (this->phase > this->reset_point) {
        this->phase -= this->reset_point;
        this->reset_send = true;

        this->last_reset = this->reset_point;
        this->reset_point = 1.0;
    }

    return saw - blep;
}

void PolynomialOscillator::get_block(float* buffer, int n_samples) {
    for(int t = 0; t < n_samples; t++) {
        buffer[t] = this->next_sample();
    }
}

void PolynomialOscillator::set_freq(double freq) {
    this->f0 = freq;
}

void PolynomialOscillator::sync_to(PolynomialOscillator& parent) {
    if(parent.reset_send) {
        this->reset_receive = true;
        parent.reset_send = false;
    }
}

double PolynomialOscillator::alias_factor() {
    return 1.0;
}