#include "SynthVoice.h"

SynthVoice::SynthVoice(double sample_rate) : sample_rate(sample_rate), osc(sample_rate), amp_env(sample_rate) {
    this->filter = Filter();
}

double SynthVoice::next_sample() {
    this->vib_phase = std::fmod(this->vib_phase + 0.2/this->sample_rate, 1);
    double lfo_value = std::sin(2 * M_PI * this->vib_phase) * 1.75;
    this->osc.set_freq_offset(lfo_value);
    // this->osc.set_wavefold(lfo_value * 3);

    double osc_value =  this->osc.next_sample() * this->amp_env.next_sample();
    return this->filter.get_sample(osc_value);
}

void SynthVoice::set_note(int note, double vel) {
    this->note = note;
    this->velocity = vel;
}

int SynthVoice::get_note() {
    return this->note;
}

void SynthVoice::trigger() {
    float freq = 440 * std::powf(2, (this->note - 69)/12.0);
    this->osc.set_freq(freq);

    this->amp_env.trigger();
}

void SynthVoice::release() {
    this->amp_env.release();
}

int SynthVoice::get_state() {
    return this->amp_env.get_state();
}

void SynthVoice::sync_to(SynthVoice& parent) {
    if(parent.osc.get_sync_reset())
        this->osc.reset_phase();
}

void SynthVoice::set_parameters(const VoiceParameters& vp) {
    this->filter.set_params(vp.filter_cutoff, vp.filter_resonance, vp.filter_character, vp.filter_overdrive);
    this->osc.set_params(vp.osc_waveform);
}