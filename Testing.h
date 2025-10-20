#pragma once

#include <iostream>
#include <vector>
#include "OversampledOscillator.h"
#include "RingBuffer.h"
#include "Synthesizer.h"

class Testing {
public:
    Testing() {

    }

    void run_tests() {
        // this->test_ringbuffer();
        // this->test_osc_construct();
        // this->test_osc_run();
    }

    void test_osc_construct() {
        std::cout << "TESTING OSCILLATOR CONSTRUCTION..." << std::endl;
        // std::vector<OversampledOscillator> oscillators;

        // oscillators.emplace_back(44100.0);
        Synthesizer synth;
        synth = Synthesizer(44100.0);
        std::cout << "end of scope" << std::endl;
    }

    void test_osc_run() {
        OversampledOscillator osc = OversampledOscillator(44100.0);
        osc.set_freq(880.0);
        for(int i = 0; i < 5; i++)
            osc.next_sample();

    }

    void test_ringbuffer() {
        std::cout << "TESTING RINGBUFFER..." << std::endl;
        RingBuffer<int> buffer = RingBuffer<int>(4, 0);

        std::cout << buffer.to_string() << std::endl;
        std::cout << buffer.read(0) << std::endl;
        std::cout << buffer.read(-1) << std::endl;
        std::cout << buffer.read(-2) << std::endl;
        std::cout << buffer.read(-3) << std::endl;

        buffer.push(1);

        std::cout << buffer.to_string() << std::endl;
        std::cout << buffer.read(0) << std::endl;
        std::cout << buffer.read(-1) << std::endl;
        std::cout << buffer.read(-2) << std::endl;
        std::cout << buffer.read(-3) << std::endl;

        buffer.push(2);

        std::cout << buffer.to_string() << std::endl;
        std::cout << buffer.read(0) << std::endl;
        std::cout << buffer.read(-1) << std::endl;
        std::cout << buffer.read(-2) << std::endl;
        std::cout << buffer.read(-3) << std::endl;

        buffer.push(3);

        std::cout << buffer.to_string() << std::endl;
        std::cout << buffer.read(0) << std::endl;
        std::cout << buffer.read(-1) << std::endl;
        std::cout << buffer.read(-2) << std::endl;
        std::cout << buffer.read(-3) << std::endl;

        buffer.push(4);

        std::cout << buffer.to_string() << std::endl;
        std::cout << buffer.read(0) << std::endl;
        std::cout << buffer.read(-1) << std::endl;
        std::cout << buffer.read(-2) << std::endl;
        std::cout << buffer.read(-3) << std::endl;

        buffer.push(5);

    }
};