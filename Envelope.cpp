#include "Envelope.h"
#include <cmath>

Envelope::Envelope(double sample_rate) : sample_rate(sample_rate) {

}

void Envelope::trigger() {
    this->state = 1;
}

void Envelope::reset() {
    this->value = 0;
    this->state = 0;
}

void Envelope::release() {
    this->state = 0;
}

int Envelope::get_state() {
    return this->state;
}

double Envelope::next_sample() {
    double inc = std::pow(2, 1 / this->sample_rate) * this->rate;
    if(this->state == 1 && this->value < 1.0)
        this->value += inc;
    if(this->state == 0 && this->value > 0.0)
        this->value -= inc;
    return this->value;
}