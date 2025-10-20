#include "Filter.h"
#include <cmath>

Filter::Filter() {
    h_1 = h_2 = x_1 = x_2 = 0;
}

void Filter::get_block(float* buffer, int n_samples) {
    for(int n = 0; n < n_samples; n++) {
        buffer[n] = this->get_sample(buffer[n]);
    }
}

double Filter::get_sample(double x) {
    double h = x - a_1 * h_1 - a_2 * h_2;
    double y = b_0 * h + b_1 * h_1 + b_2 * std::tanh(h_2 * (1 + (10 * overdrive)));

    this->h_2 = this->h_1;
    this->h_1 = h;

    return y;
}

void Filter::set_params(double cutoff, double resonance, double character, double overdrive) {
    this->cutoff = cutoff;
    this->resonance = resonance;
    this->character = character;
    this->overdrive = overdrive;

    double K = 0.001 + std::pow(1.6 * this->cutoff, 8);
    double Q = 0.7 + (2 * this->resonance);
    double H = 1 + (5 * this->character);

    this->b_0 = (H * K*K*Q) / (K*K*Q + K + Q); 
    this->b_1 = (2*K*K*Q) / (K*K*Q + K + Q); 
    this->b_2 = b_0;

    this->a_1 = (2*Q * (K*K - 1)) / (K*K*Q + K + Q); 
    this->a_2 = (K*K*Q - K + Q) / (K*K*Q + K + Q);
}

