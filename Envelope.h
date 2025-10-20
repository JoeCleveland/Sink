#pragma once

class Envelope {
public:
    Envelope(double sample_rate);

    double next_sample();
    void trigger();
    void release();
    void reset();
    int get_state();

private:
    double value = 0;
    int state = 0;

    double rate = 0.002;
    double sample_rate;
};