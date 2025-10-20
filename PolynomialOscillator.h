#pragma once

class PolynomialOscillator {
public:
    PolynomialOscillator() {}
    PolynomialOscillator(double sample_rate);

    double next_sample();
    void get_block(float* buffer, int n_samples);
    void set_freq(double freq);
    void sync_to(PolynomialOscillator& parent);

protected:
    double get_phase();
    bool reset_send = false;
    bool reset_receive = false;
    double reset_point = 1.0;
    double last_reset = 1.0;

private:
    double sample_rate;
    double phase = 0;
    double f0 = 0;

    double poly_blep();
    double alias_factor();
};