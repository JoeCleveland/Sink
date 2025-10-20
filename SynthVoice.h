#pragma once

#include "OversampledOscillator.h"
#include "Filter.h"
#include "Envelope.h"
#include "Parameters.h"

class SynthVoice {
public:
    SynthVoice(double sample_rate);

    double next_sample();
    void trigger();
    void release();
    void set_note(int note, double vel);
    int get_note();
    int get_state();

    void sync_to(SynthVoice& parent);
    void set_parameters(const VoiceParameters& vp);

private:
    OversampledOscillator osc;
    Filter filter;
    Envelope amp_env;

    double sample_rate;
    
    int note = 0;
    double velocity = 0.0;

    double vib_phase = 0;
};