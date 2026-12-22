// Copyright 2026 smvax

#define _USE_MATH_DEFINES

#include "../lib_calculator/lexem.h"
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

static constexpr double error_accuracy = DBL_EPSILON * 16;

Lexem::Lexem(std::string _name, TypeLexem _type,
    double _value, int _priority,
    double (*_function)(double), size_t _position)
    : name(std::move(_name)),
      type(_type),
      value(_value),
      priority(_priority),
      function(_function),
      position(_position) {}

static double reduce_angle(double x) {  // visible only here
  double two_pi = 2 * M_PI;
  int64_t turns = static_cast<int64_t>(x / two_pi);
  double reduced = x - static_cast<double>(turns) * two_pi;
  if (reduced > M_PI) {
    reduced -= two_pi;
  } else if (reduced < -M_PI) {
    reduced += two_pi;
  }
  return reduced;
}
double my_sin(double x) {
  x = reduce_angle(x);
  double term = x;
  double sum = term;
  int n = 1;
  while (my_abs(term) > DBL_EPSILON) {
    term = -term * x * x / static_cast<double>((2 * n) * (2 * n + 1));
    sum += term;
    ++n;
  }
  return sum;
}
double my_cos(double x) {
  x = reduce_angle(x);
  double term = 1;
  double sum = term;
  int n = 1;
  while (my_abs(term) > DBL_EPSILON) {
    term = -term * x * x / static_cast<double>((2 * n - 1) * (2 * n));
    sum += term;
    ++n;
  }
  return sum;
}
double my_tg(double x) {
  double cos_val = my_cos(x);
  if (my_abs(cos_val) <= error_accuracy) {
    throw std::invalid_argument(
        "ERROR: tg(x) undefined, cos(x) is 0!");
  }
  return my_sin(x) / cos_val;
}
double my_ctg(double x) {
  double sin_val = my_sin(x);
  if (my_abs(sin_val) <= error_accuracy) {
    throw std::invalid_argument(
        "ERROR: ctg(x) undefined, sin(x) is 0!");
  }
  return my_cos(x) / sin_val;
}
double my_exp(double x) {
  if (x < 0) {
    return 1.0 / my_exp(-x);
  }
  double term = 1;
  double sum = term;
  int n = 1;
  while (my_abs(term) > DBL_EPSILON) {
    term = term * x / static_cast<double>(n);
    sum += term;
    ++n;
  }
  return sum;
}
double my_ln(double x) {
  if (x <= 0) {
    throw std::invalid_argument(
        "ERROR: ln(x) is undefined for x <= 0!");
  }
  // x = m * e^p (0.5 <= m <= 2); y = (m - 1) / (m + 1) (|y| <= 1/3):
  // ln(x) = ln((1 + y) / (1 - y)) + p = 2 * (y + y^3/3 + y^5/5 + ...) + p
  int power_of_e = 0;
  while (x > 2) {
    x /= M_E;
    ++power_of_e;
  }
  while (x < 0.5) {
    x *= M_E;
    --power_of_e;
  }
  double y = (x - 1) / (x + 1);
  double y2 = y * y;
  double term = y;
  double sum = term;
  int k = 3;
  while (my_abs(term) > DBL_EPSILON) {
    term *= y2;
    sum += term / static_cast<double>(k);
    k += 2;
  }
  return 2.0 * sum + static_cast<double>(power_of_e);
}
double my_lg(double x) {
  if (x <= 0) {
    throw std::invalid_argument(
        "ERROR: lg(x) is undefined for x <= 0!");
  }
  return my_ln(x) / M_LN10;
}
double my_pow(double base, double exponent) {
  if (base == 0 && exponent < 0) {
    throw std::invalid_argument(
        "ERROR: 0 cannot be raised to negative power!");
  }
  if (exponent == 0) {
    return 1;
  }
  if (base == 0) {
    return 0;
  }
  double int_part = 0;
  if (std::modf(exponent, &int_part) == 0.0 &&  // separates
      int_part >= static_cast<double>(INT64_MIN) &&
      int_part <= static_cast<double>(INT64_MAX)) {
    int64_t int_exp = static_cast<int64_t>(int_part);
    double result = 1;
    double factor = base;
    uint64_t abs_exp = int_exp < 0 ? static_cast<uint64_t>(-int_exp)
                                   : static_cast<uint64_t>(int_exp);
    while (abs_exp > 0) {
      if (abs_exp % 2 == 1) {
        result *= factor;
      }
      factor *= factor;
      abs_exp /= 2;
    }
    return int_exp < 0 ? 1.0 / result : result;
  }
  if (base < 0) {  // && fractional power
    throw std::invalid_argument(
        "ERROR: Negative base with fractional power!");
  }
  return my_exp(exponent * my_ln(base));
  // base^exponent = e^(ln(base^exponent)) = e^(exponent * ln(base))
}
