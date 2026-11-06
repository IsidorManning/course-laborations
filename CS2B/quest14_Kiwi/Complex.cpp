// Student ID: 20556164

#include <iostream>
#include "Complex.h"

std::string Complex::to_string() const {
  char buf[50]; // Adjust the buffer size. 50 is the maximum here
  sprintf(buf, "(%.11g,%.11g)", _real, _imag);
  return std::string(buf);
}

Complex Complex::reciprocal() const {
  Complex new_complex;

  double denominator = norm_squared();
  if (denominator > -FLOOR && denominator < FLOOR) 
    throw Div_By_Zero_Exception();

  else {
    double real_part = _real / denominator;
    double imag_part = -_imag / denominator;
    new_complex.set_real(real_part);
    new_complex.set_imag(imag_part);

    return new_complex;
  }
  return *this;
}

Complex& Complex::operator=(const Complex& rhs) {
  _real = rhs._real;
  _imag = rhs._imag;
  return *this;
}

Complex Complex::operator+(const Complex& that) const {
  Complex new_complex;
  new_complex.set_real(_real + that._real);
  new_complex.set_imag(_imag + that._imag);
  return new_complex;
}

Complex Complex::operator-(const Complex& that) const {
  Complex new_complex;
  new_complex.set_real(_real - that._real);
  new_complex.set_imag(_imag - that._imag);
  return new_complex;
}

Complex Complex::operator*(const Complex& that) const {
  Complex new_complex;
  double real_part = _real * that._real - _imag * that._imag;
  double imag_part = _real * that._imag + _imag * that._real;
  new_complex.set_real(real_part);
  new_complex.set_imag(imag_part);
  return new_complex;
}

Complex Complex::operator/(const Complex& that) const {
  Complex new_complex;
  Complex recip_complex = that.reciprocal();
  return *this * recip_complex;
}

bool Complex::operator==(const Complex& that) const {
  return (_real == that.get_real() && _imag == that.get_imag());
}

bool Complex::operator<(const Complex& that) const {
  return (norm() < that.norm());
}

std::ostream &operator<<(std::ostream &os, const Complex &x) {
  os << x.to_string();
  return os; 
}
