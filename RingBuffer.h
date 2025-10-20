#pragma once

#include <string>
#include <sstream>
#include <iostream>

template <typename T> class RingBuffer {
public:
    RingBuffer(unsigned int size, T default_value);
    RingBuffer(const RingBuffer<T>& old);
    ~RingBuffer();
    void push(T item);
    T read(int read_index);
    std::string to_string();

private:
    unsigned int size;
    unsigned int index = 0;
    T* array;
};