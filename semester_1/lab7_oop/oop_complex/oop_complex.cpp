#include "oop_complex.h"


Complex::Complex(double re, double im) : re_(re), im_(im) {}

Complex::Complex(const Complex& other) : re_(other.re_), im_(other.im_) {}

Complex& Complex::operator=(const Complex& other) {
    re_ = other.re_;
    im_ = other.im_;
    return *this;
}

bool Complex::operator==(const Complex& other) const {
    if (re_ == other.re_ && im_ == other.im_) {
        return true;
    } else {
        return false;
    }
}

bool Complex::operator!=(const Complex& other) const {
    if (re_ == other.re_ && im_ == other.im_) {
        return false;
    } else {
        return true;
    }
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-re_, -im_);
}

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
    double new_re = re_ * other.re_ - im_ * other.im_;
    double new_im = re_ * other.im_ + im_ * other.re_;
    re_ = new_re;
    im_ = new_im;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denom = other.re_ * other.re_ + other.im_ * other.im_;
    double new_re = (re_ * other.re_ + im_ * other.im_) / denom;
    double new_im = (im_ * other.re_ - re_ * other.im_) / denom;
    re_ = new_re;
    im_ = new_im;
    return *this;
}

void Complex::Real(double value) {
    re_ = value;
}
void Complex::Imag(double value) {
    im_ = value;
}

double Complex::Real() const {
    return re_;
}
double Complex::Imag() const {
    return im_;
}

double Complex::Abs() const {
    return std::sqrt(re_ * re_ + im_ * im_); 
}

std::ostream& operator<<(std::ostream& out, const Complex& z) {
    out << z.Real() << " + " << z.Imag() << "i";
    return out;
}
std::istream& operator>>(std::istream& in, Complex& z) {
    double a, b;
    in >> a >> b;
    z.Real(a);
    z.Imag(b);
    return in;
}


Complex operator+(const Complex& first, const Complex& second) {
    Complex result = first;
    result += second;
    return result;
}

Complex operator-(const Complex& first, const Complex& second) {
    Complex result = first;
    result -= second;
    return result;
}
Complex operator*(const Complex& first, const Complex& second) {
    Complex result = first;
    result *= second;
    return result;
}
Complex operator/(const Complex& first, const Complex& second) {
    Complex result = first;
    result /= second;
    return result;
}
