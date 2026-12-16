#include "oop_complex.h"

#include <cmath>

Complex::Complex(double re, double im) : re_(re), im_(im) {}

Complex::Complex(const Complex& other) : re_(other.re_), im_(other.im_) {}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        re_ = other.re_;
        im_ = other.im_;
    }
    return *this;
}

double& Complex::Real() { return re_; }
double Complex::Real() const { return re_; }
double& Complex::Imag() { return im_; }
double Complex::Imag() const { return im_; }


double Complex::Abs() const { return sqrt(re_*re_ + im_*im_); }

Complex Complex::operator+() const { return *this; }
Complex Complex::operator-() const { return Complex(-re_, -im_); }

Complex& Complex::operator+=(const Complex& other) {
    re_ += other.re_;
    im_ += other.im_;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    re_ -= other.re_;
    im_ -= other.im_;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {

    double re = re_ * other.re_ - im_ * other.im_;
    double im = re_ * other.im_ + im_ * other.re_;

    re_ = re;
    im_ = im;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {

    double d = other.re_ * other.re_ + other.im_ * other.im_;
    double re = (re_ * other.re_ + im_ * other.im_) / d;
    double im = (im_ * other.re_ - re_ * other.im_) / d;
    re_ = re;
    im_ = im;
    return *this;
}

bool operator==(const Complex& a, const Complex& b) {
    return a.Real() == b.Real() && a.Imag() == b.Imag();
}

bool operator!=(const Complex& a, const Complex& b) {
    return !(a == b);
}

Complex operator+(Complex a, const Complex& b) { a += b; return a; }
Complex operator-(Complex a, const Complex& b) { a -= b; return a; }
Complex operator*(Complex a, const Complex& b) { a *= b; return a; }
Complex operator/(Complex a, const Complex& b) { a /= b; return a; }

std::ostream& operator<<(std::ostream& out, const Complex& z) {
    return out << '(' << z.Real() << ',' << z.Imag() << ')';
}




std::istream& operator>>(std::istream& in, Complex& z) {
    double re = 0.0;
    double im = 0.0;
    char open = 0, sep = 0, close = 0;

    in >> open >> re >> sep >> im >> close;

    if (open == '(' && sep == ',' && close == ')') {
        z = Complex(re, im);
    }

    return in;
}

