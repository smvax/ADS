// Copyright 2026 smvax

#define _USE_MATH_DEFINES
#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>
#include "../lib_calculator/lexem.h"
#include "../lib_calculator/expression.h"

static constexpr double test_accuracy = 1e-10;

TEST(ClassLexem, can_create_default_lexem) {
  Lexem lex;

  EXPECT_EQ("NONE", lex.name);
  EXPECT_EQ(Constant, lex.type);
  EXPECT_EQ(DBL_MAX, lex.value);
  EXPECT_EQ(-1, lex.priority);
  EXPECT_EQ(nullptr, lex.function);
  EXPECT_EQ(0u, lex.position);
}

TEST(ClassLexem, can_create_constant_lexem) {
  Lexem lex("3.14", Constant, 3.14, -1, nullptr, 2);

  EXPECT_EQ("3.14", lex.name);
  EXPECT_EQ(Constant, lex.type);
  EXPECT_DOUBLE_EQ(3.14, lex.value);
  EXPECT_EQ(-1, lex.priority);
  EXPECT_EQ(nullptr, lex.function);
  EXPECT_EQ(2u, lex.position);
}

TEST(ClassLexem, can_create_function_lexem_and_call_pointer) {
  Lexem lex("sin", Function, DBL_MAX, 5, my_sin, 0);

  EXPECT_EQ("sin", lex.name);
  EXPECT_EQ(Function, lex.type);
  EXPECT_EQ(5, lex.priority);
  ASSERT_NE(nullptr, lex.function);
  EXPECT_NEAR(0.0, lex.function(0.0), test_accuracy);
}

TEST(ClassLexem, can_store_all_lexem_types) {
  Lexem c("5", Constant);
  Lexem v("x", Variable);
  Lexem ob("(", OpenBracket);
  Lexem cb(")", ClosedBracket);
  Lexem fn("cos", Function, DBL_MAX, 5, my_cos);
  Lexem op("+", Operator, DBL_MAX, 1);
  Lexem uop("-", UnaryOperator, DBL_MAX, 3);

  EXPECT_EQ(Constant, c.type);
  EXPECT_EQ(Variable, v.type);
  EXPECT_EQ(OpenBracket, ob.type);
  EXPECT_EQ(ClosedBracket, cb.type);
  EXPECT_EQ(Function, fn.type);
  EXPECT_EQ(Operator, op.type);
  EXPECT_EQ(UnaryOperator, uop.type);
}

TEST(FunctionsForCalculator, can_compute_my_abs) {
  EXPECT_DOUBLE_EQ(0, my_abs(0));
  EXPECT_DOUBLE_EQ(4.25, my_abs(4.25));
  EXPECT_DOUBLE_EQ(4.25, my_abs(-4.25));
}

TEST(FunctionsForCalculator, can_compute_my_sin) {
  EXPECT_NEAR(0, my_sin(0.0), test_accuracy);
  EXPECT_NEAR(1, my_sin(M_PI / 2.0), test_accuracy);
  EXPECT_NEAR(0, my_sin(M_PI), test_accuracy);
  EXPECT_NEAR(-1, my_sin(-M_PI / 2.0), test_accuracy);
  EXPECT_NEAR(std::sin(100.5), my_sin(100.5), test_accuracy);
}

TEST(FunctionsForCalculator, can_compute_my_cos) {
  EXPECT_NEAR(1, my_cos(0.0), test_accuracy);
  EXPECT_NEAR(0, my_cos(M_PI / 2.0), test_accuracy);
  EXPECT_NEAR(-1, my_cos(M_PI), test_accuracy);
  EXPECT_NEAR(std::cos(-75.25), my_cos(-75.25), test_accuracy);
}

TEST(FunctionsForCalculator, can_compute_my_tg_normal) {
  EXPECT_NEAR(0, my_tg(0), test_accuracy);
  EXPECT_NEAR(1, my_tg(M_PI / 4.0), test_accuracy);
  EXPECT_NEAR(-1, my_tg(-M_PI / 4.0), test_accuracy);
  EXPECT_NEAR(std::tan(-M_PI / 3.0), my_tg(-M_PI / 3.0), test_accuracy);
}

TEST(FunctionsForCalculator, can_throw_when_my_tg_cos_is_zero) {
  EXPECT_THROW(my_tg(M_PI / 2.0), std::invalid_argument);
}

TEST(FunctionsForCalculator, can_compute_my_ctg_normal) {
  EXPECT_NEAR(1, my_ctg(M_PI / 4.0), test_accuracy);
  EXPECT_NEAR(-1, my_ctg(-M_PI / 4.0), test_accuracy);
  EXPECT_NEAR(1.0 / std::tan(-M_PI / 3.0), my_ctg(-M_PI / 3.0), test_accuracy);
}

TEST(FunctionsForCalculator, can_throw_when_my_ctg_sin_is_zero) {
  EXPECT_THROW(my_ctg(0), std::invalid_argument);
  EXPECT_THROW(my_ctg(M_PI), std::invalid_argument);
}

TEST(FunctionsForCalculator, can_compute_my_exp) {
  EXPECT_NEAR(1, my_exp(0), test_accuracy);
  EXPECT_NEAR(M_E, my_exp(1), test_accuracy);
  EXPECT_NEAR(std::exp(3.5), my_exp(3.5), test_accuracy);
  EXPECT_NEAR(std::exp(-4.2), my_exp(-4.2), test_accuracy);
}

TEST(FunctionsForCalculator, can_compute_my_ln_normal) {
  EXPECT_NEAR(0, my_ln(1.0), test_accuracy);
  EXPECT_NEAR(1, my_ln(M_E), test_accuracy);
  EXPECT_NEAR(std::log(0.25), my_ln(0.25), test_accuracy);
  EXPECT_NEAR(std::log(25), my_ln(25), test_accuracy);
}

TEST(FunctionsForCalculator, can_throw_when_my_ln_non_positive) {
  EXPECT_THROW(my_ln(0), std::invalid_argument);
  EXPECT_THROW(my_ln(-5), std::invalid_argument);
}

TEST(FunctionsForCalculator, can_compute_my_lg_normal) {
  EXPECT_NEAR(0, my_lg(1), test_accuracy);
  EXPECT_NEAR(1, my_lg(10), test_accuracy);
  EXPECT_NEAR(3, my_lg(1000), test_accuracy);
}

TEST(FunctionsForCalculator, can_throw_when_my_lg_non_positive) {
  EXPECT_THROW(my_lg(0), std::invalid_argument);
  EXPECT_THROW(my_lg(-1), std::invalid_argument);
}

TEST(FunctionsForCalculator, can_compute_my_pow_normal) {
  EXPECT_DOUBLE_EQ(1, my_pow(5, 0));
  EXPECT_DOUBLE_EQ(1, my_pow(0, 0));
  EXPECT_DOUBLE_EQ(0, my_pow(0, 3));
  EXPECT_DOUBLE_EQ(8, my_pow(2, 3));
  EXPECT_DOUBLE_EQ(-8, my_pow(-2, 3));
  EXPECT_DOUBLE_EQ(0.125, my_pow(2, -3));
  EXPECT_NEAR(3, my_pow(9, 0.5), test_accuracy);
}

TEST(FunctionsForCalculator, can_throw_when_my_pow_invalid_domain) {
  EXPECT_THROW(my_pow(0, -2), std::invalid_argument);
  EXPECT_THROW(my_pow(-4, 0.5), std::invalid_argument);
}
