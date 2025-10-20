#include "RingBuffer.h"

template <typename T>
RingBuffer<T>::RingBuffer(unsigned int size, T default_value) : size(size) {
    this->array = new T[size];
    for(int i = 0; i < size; i++) {
        this->array[i] = default_value;
    }
    std::cout << "Building ringbuffer " << &array << std::endl;
}

template <typename T>
RingBuffer<T>::RingBuffer(const RingBuffer<T>& old) {
    if(this->array != nullptr)
        delete[] this->array;

    this->array = new T[size];
    for(int i = 0; i < size; i++) {
        this->array[i] = old.array[i];
    }
}

template <typename T>
RingBuffer<T>::~RingBuffer() {
    delete[] this->array;
    this->array = nullptr;
}

template <typename T>
void RingBuffer<T>::push(T item) {
    this->array[this->index] = item;
    this->index = (this->index + 1) % this->size;
}

template <typename T>
T RingBuffer<T>::read(int read_index) {
    if(read_index < 0) {
        read_index = read_index % this->size;
        read_index = this->size + read_index;
    }
    int true_index = (read_index + this->index) % this->size;
    return this->array[true_index];
}

template <typename T>
std::string RingBuffer<T>::to_string() {
    std::ostringstream ss;
    ss << "[" << this->size << "] :: ";

    for(int i = 0; i < this->size; i++) {
        if(i == this->index) 
            ss << "{" << this->array[i] << "} ";
        else
            ss << this->array[i] << " ";
    }
    ss << "\n";
    return ss.str();
}

template class RingBuffer<double>;
template class RingBuffer<float>;
template class RingBuffer<int>;