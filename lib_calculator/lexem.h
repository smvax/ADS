// Copyright 2026 smvax

#ifndef LIB_CALCULATOR_LEXEM_H_
#define LIB_CALCULATOR_LEXEM_H_

#include <cfloat>  // for DBL_EPSILON
#include <cstddef>  // for size_t
#include <string>
#include <utility>

enum TypeLexem {
  Constant,
  Variable,
  OpenBracket,
  ClosedBracket,
  Function,
  Operator,
  UnaryOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  double value;
  int priority;
  double (*function)(double);
  size_t position;

  Lexem(std::string _name = "NONE", TypeLexem _type = Constant,
        double _value = DBL_MAX, int _priority = -1,
        double (*_function)(double) = nullptr, size_t _position = 0);
};

inline double my_abs(double x) {
  return x < 0.0 ? -x : x;
}
double my_sin(double x);
double my_cos(double x);
double my_tg(double x);
double my_ctg(double x);
double my_exp(double x);
double my_ln(double x);
double my_lg(double x);
double my_pow(double base, double exponent);

#endif  // LIB_CALCULATOR_LEXEM_H_
