#pragma once

#include <cmath>
#include <iostream>

class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0.0, double im = 0.0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other); 
    
    bool operator==(const Complex& other) const; 
    bool operator!=(const Complex& other) const; 

    Complex operator+() const; 
    Complex operator-() const;

    Complex& operator+=(const Complex& other);  
    Complex& operator-=(const Complex& other);  
    Complex& operator*=(const Complex& other);  
    Complex& operator/=(const Complex & other); 


    void Real(double value);
    void Imag(double value);
    double Real() const;
    double Imag() const;

    double Abs() const;

    ~Complex() = default;
};

std::ostream& operator<<(std::ostream& out, const Complex& z);
std::istream& operator>>(std::istream& in, Complex& z);

Complex operator+(const Complex& first, const Complex& second);
Complex operator-(const Complex& first, const Complex& second);
Complex operator*(const Complex& first, const Complex& second);
Complex operator/(const Complex& first, const Complex& second);
