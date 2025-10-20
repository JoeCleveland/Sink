#pragma once
#include "OversampledOscillator.h"
#include "Filter.h"
#include "Envelope.h"
#include "SynthVoice.h"
#include "Parameters.h"
#include <vector>
#include <iostream>

class Synthesizer {
public:
    Synthesizer() {};
    Synthesizer(double sample_rate);
    void noteOn(int note, double velocity);
    void noteOff(int note);
    void getBlock(float* buffer, int n_samples, const VoiceParameters& vp);

private:
    void syncDispatch();

    double sample_rate;
    std::vector<int> notes;
    std::vector<double> velocities;

    std::vector<SynthVoice> voices;
};