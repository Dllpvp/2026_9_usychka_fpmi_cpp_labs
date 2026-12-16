#include "vector_impl.h"
#include <stdexcept>
#include <initializer_list>

Vector::Vector() : data_(nullptr), size_(0), capacity_(0) {}

Vector::Vector(int size) : size_(size), capacity_(size) {
    data_ = new int[size];
    for (int i = 0; i < size; ++i) {
        data_[i] = 0;
    }
}

Vector::Vector(std::initializer_list<int> init) : size_(init.size()), capacity_(init.size()) {
    data_ = new int[size_];
    int i = 0;
    for (int val : init) {
        data_[i++] = val;
    }
}

Vector::Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_) {
    data_ = new int[capacity_];
    for (int i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        data_ = new int[capacity_];
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
    return *this;
}

Vector::~Vector() {
    delete[] data_;
}

void Vector::Swap(Vector& other) {
    int* tmp_data = data_;
    int tmp_size = size_;
    int tmp_cap = capacity_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = tmp_data;
    other.size_ = tmp_size;
    other.capacity_ = tmp_cap;
}

int& Vector::operator[](int index) {
    return data_[index];
}

const int& Vector::operator[](int index) const {
    return data_[index];
}

int& Vector::At(int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("NotStandardVECTOR::index out of range");
    }
    return data_[index];
}

const int& Vector::At(int index) const {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("NotStandardVECTOR::index out of range");
    }
    return data_[index];
}

int Vector::Size() const {
    return size_;
}

int Vector::Capacity() const {
    return capacity_;
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        int new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
        int* new_data = new int[new_cap];
        for (int i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;
    }
    data_[size_] = value;
    ++size_;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

void Vector::Clear() {
    size_ = 0;
}

void Vector::Reserve(int new_capacity) {
    if (new_capacity > capacity_) {
        int* new_data = new int[new_capacity];
        for (int i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
}

std::ostream& operator<<(std::ostream& out, const Vector& v) {
    out << "[";
    for (int i = 0; i < v.Size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << v[i];
    }
    out << "]";
    return out;
}
