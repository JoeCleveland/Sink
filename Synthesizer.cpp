#include "Synthesizer.h"
#include <cmath>

Synthesizer::Synthesizer(double sample_rate) : sample_rate(sample_rate){
    this->voices.reserve(10);

    for(int v = 0; v < 4; v++){
        this->voices.emplace_back(sample_rate);
        this->notes.push_back(0);
        this->velocities.push_back(0);
    }
}

void Synthesizer::noteOn(int new_note, double velocity) {
    bool found_note = false;

    for(int v = 0; v < this->voices.size(); v++) {
        if(this->voices[v].get_state() == 0) {
            this->voices[v].set_note(new_note, velocity);
            this->voices[v].trigger();
            found_note = true;
            break;
        }
    }

    if(!found_note) {
        int closest_idx = 0;
        for(int v = 0; v < this->voices.size(); v++) {
            if(std::abs(new_note - this->voices[v].get_note()) < std::abs(new_note - this->voices[closest_idx].get_note())) {
                closest_idx = v;
            }
        }
        this->voices[closest_idx].set_note(new_note, velocity);
        this->voices[closest_idx].trigger();
    }
}

void Synthesizer::noteOff(int off_note) {
    for(int v = 0; v < this->voices.size(); v++) {
        if(this->voices[v].get_note() == off_note) {
            this->voices[v].release();
        }
    }
}

void Synthesizer::syncDispatch() {
    // int low_idx = 0;
    // int high_idx = 0;

    // for(int v = 0; v < this->voices.size(); v++) {
    //     if(this->voices[v].get_state()) {
    //         if(this->voices[v].get_note() < this->voices[low_idx].get_note())
    //             low_idx = v;
    //         if(this->voices[v].get_note() > this->voices[low_idx].get_note())
    //             high_idx = v;
    //     }
    // }

    // if(low_idx > 0 && high_idx > 0)
    //     this->voices[high_idx].sync_to(this->voices[low_idx]);
    if(this->voices[1].get_note() > this->voices[0].get_note())
        this->voices[1].sync_to(this->voices[0]);
    else
        this->voices[0].sync_to(this->voices[1]);

    if(this->voices[3].get_note() > this->voices[2].get_note())
        this->voices[3].sync_to(this->voices[2]);
    else
        this->voices[2].sync_to(this->voices[3]);
}

void Synthesizer::getBlock(float* buffer, int n_samples, const VoiceParameters& vp) {
    for(int t = 0; t < n_samples; t++) {
        this->syncDispatch();

        buffer[t] = 0;
        for(int v = 0; v < this->voices.size(); v++) {
            this->voices[v].set_parameters(vp);
            buffer[t] += this->voices[v].next_sample() * 0.35;
        }
    }
}