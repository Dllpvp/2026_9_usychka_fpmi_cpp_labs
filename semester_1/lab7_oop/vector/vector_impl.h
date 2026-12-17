#pragma once

#include <iostream>

class Vector {
public:
    Vector();
    Vector(int size);
    Vector(std::initializer_list<int> init);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    void Swap(Vector& other);

    int& operator[](int index);
    const int& operator[](int index) const;

    int& At(int index);
    const int& At(int index) const;

    int Size() const;
    int Capacity() const;

    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(int new_capacity);

private:
    int* data_;
    int size_;
    int capacity_;
};

std::ostream& operator<<(std::ostream& out, const Vector& v);
