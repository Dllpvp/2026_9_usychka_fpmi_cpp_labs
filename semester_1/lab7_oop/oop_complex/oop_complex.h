#pragma once

#include <iostream>

// Cтандартное число z = Re + Im*i
class Complex {
public:

    Complex(double re = 0.0, double im = 0.0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    double& Real();
    double Real() const;
    double& Imag();
    double Imag() const;
    double Abs() const;

    void Real(double re) { re_ = re; }
    void Imag(double im) { im_ = im; }

    Complex operator+() const;
    Complex operator-() const;
    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

private:
    double re_;
    double im_;
};

bool operator==(const Complex& a, const Complex& b);
bool operator!=(const Complex& a, const Complex& b);

Complex operator+(Complex a, const Complex& b);
Complex operator-(Complex a, const Complex& b);
Complex operator*(Complex a, const Complex& b);
Complex operator/(Complex a, const Complex& b);

std::ostream& operator << (std::ostream& out, const Complex& z);
std::istream& operator >> (std::istream& in, Complex& z);
