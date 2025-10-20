#pragma once

class Filter {
public:
    Filter();
    void get_block(float* buffer, int n_samples);
    double get_sample(double x);
    void set_params(double cutoff, double resonance, double character, double overdrive);

    double cutoff = 0;
    double resonance = 0;
    double character = 0;
    double overdrive = 0;

private:
    double h_1, h_2;
    double x_1, x_2;

    double b_0, b_1, b_2, a_1, a_2;
};