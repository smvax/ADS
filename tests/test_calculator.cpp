// Copyright 2026 smvax

#define _USE_MATH_DEFINES
#include <gtest/gtest.h>
#include <cmath>
#include <cfloat>
#include <stdexcept>
#include <string>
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

TEST(ClassExpression, can_create_default_expression) {
  Expression expr;

  EXPECT_EQ("", expr.get_raw_expr());
  EXPECT_TRUE(expr.get_lexems().is_empty());
  EXPECT_TRUE(expr.get_rev_polish().is_empty());
  EXPECT_EQ(0u, expr.get_variables().get_size());
  EXPECT_TRUE(expr.are_variables_set());
}

TEST(ClassExpression, can_create_expression_from_string_normal) {
  Expression expr("2 + 3 * 4");

  EXPECT_EQ("2 + 3 * 4", expr.get_raw_expr());
  EXPECT_EQ(5u, expr.get_lexems().size());
  EXPECT_EQ(5u, expr.get_rev_polish().size());
  EXPECT_DOUBLE_EQ(14.0, expr.calculate());
}

TEST(ClassExpression, can_parse_numbers_and_whitespace_normal) {
  Expression expr("  12.5 + \t 0.75 * 2 ");

  EXPECT_EQ(5u, expr.get_lexems().size());
  EXPECT_NEAR(14.0, expr.calculate(), test_accuracy);
}

TEST(ClassExpression, can_throw_when_parse_empty_or_spaces_only) {
  Expression expr;

  EXPECT_THROW(expr.parse(""), std::invalid_argument);
  EXPECT_THROW(expr.parse("   \t  "), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_parse_invalid_number_format) {
  Expression expr;

  EXPECT_THROW(expr.parse("3.14.3 + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse(".5 + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse("5. + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse("12a + 1"), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_parse_invalid_word_or_symbol) {
  Expression expr;

  EXPECT_THROW(expr.parse("Sin(0)"), std::invalid_argument);
  EXPECT_THROW(expr.parse("x4 + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse("ab + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse("x_1 + 1"), std::invalid_argument);
  EXPECT_THROW(expr.parse("2 & 3"), std::invalid_argument);
  EXPECT_THROW(expr.parse("2 % 3"), std::invalid_argument);
  EXPECT_THROW(expr.parse("2 $ 3"), std::invalid_argument);
}

TEST(ClassExpression, can_include_position_and_caret_in_parse_error) {
  Expression expr;

  try {
    expr.parse("x + y * (x^2 - 16*)x");
  } catch (const std::invalid_argument& ex) {
    std::string msg = ex.what();
    EXPECT_NE(std::string::npos, msg.find("Input expression: "));
    EXPECT_NE(std::string::npos, msg.find("^"));
    EXPECT_NE(std::string::npos,
              msg.find("Error in function 'Parser::parse()' at 18 symbol:"));
  }
}

TEST(ClassExpression, can_throw_when_construct_polish_on_empty_lexems) {
  Expression expr;

  EXPECT_THROW(expr.construct_polish_record(), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_syntax_invalid_at_start_or_end) {
  EXPECT_THROW(Expression("+5"), std::invalid_argument);
  EXPECT_THROW(Expression("*5"), std::invalid_argument);
  EXPECT_THROW(Expression(")5 + 1"), std::invalid_argument);
  EXPECT_THROW(Expression("2 +"), std::invalid_argument);
  EXPECT_THROW(Expression("-"), std::invalid_argument);
  EXPECT_THROW(Expression("sin"), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_brackets_mismatched_or_empty) {
  EXPECT_THROW(Expression("()"), std::invalid_argument);
  EXPECT_THROW(Expression("sin()"), std::invalid_argument);
  EXPECT_THROW(Expression("(1 + 2"), std::invalid_argument);
  EXPECT_THROW(Expression("((1 + 2)"), std::invalid_argument);
  EXPECT_THROW(Expression("1 + 2)"), std::invalid_argument);
  EXPECT_THROW(Expression("(1 + 2))"), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_operators_or_operands_invalid) {
  EXPECT_THROW(Expression("(+5)"), std::invalid_argument);
  EXPECT_THROW(Expression("(*5)"), std::invalid_argument);
  EXPECT_THROW(Expression("sin x"), std::invalid_argument);
  EXPECT_THROW(Expression("sin + 1"), std::invalid_argument);
  EXPECT_THROW(Expression("2 + * 3"), std::invalid_argument);
  EXPECT_THROW(Expression("2 * -3"), std::invalid_argument);
  EXPECT_THROW(Expression("2 + )"), std::invalid_argument);
  EXPECT_THROW(Expression("2x"), std::invalid_argument);
  EXPECT_THROW(Expression("2 3"), std::invalid_argument);
  EXPECT_THROW(Expression("(1 + 2)(3 + 4)"), std::invalid_argument);
  EXPECT_THROW(Expression("2(1 + 3)"), std::invalid_argument);
  EXPECT_THROW(Expression("2sin(0)"), std::invalid_argument);
}

TEST(ClassExpression, can_use_operator_priority_and_associativity) {
  Expression e1("10 - 3 - 2");
  Expression e2("24 / 6 / 2");
  Expression e3("2 ^ 3 ^ 2");
  Expression e4("-2 ^ 2");
  Expression e5("(-2) ^ 3");
  Expression e6("((1 + 2) * (3 + 4)) / 7");

  EXPECT_DOUBLE_EQ(5.0, e1.calculate());
  EXPECT_DOUBLE_EQ(2.0, e2.calculate());
  EXPECT_DOUBLE_EQ(512.0, e3.calculate());
  EXPECT_DOUBLE_EQ(-4.0, e4.calculate());
  EXPECT_DOUBLE_EQ(-8.0, e5.calculate());
  EXPECT_DOUBLE_EQ(3.0, e6.calculate());
}

TEST(ClassExpression, can_handle_unary_minus_in_valid_positions) {
  Expression e1("-5 + 2");
  Expression e2("2 * (-3 + 1)");
  Expression e3("-(-4)");

  EXPECT_DOUBLE_EQ(-3.0, e1.calculate());
  EXPECT_DOUBLE_EQ(-4.0, e2.calculate());
  EXPECT_DOUBLE_EQ(4.0, e3.calculate());
}

TEST(ClassExpression, can_compute_all_supported_functions_normal) {
  Expression e_sin("sin(0)");
  Expression e_cos("cos(0)");
  Expression e_tg("tg(0)");
  Expression e_ctg("ctg(1)");
  Expression e_abs("abs(-7.5)");
  Expression e_exp("exp(1)");
  Expression e_ln("ln(1)");
  Expression e_lg("lg(100)");

  EXPECT_NEAR(0.0, e_sin.calculate(), test_accuracy);
  EXPECT_NEAR(1.0, e_cos.calculate(), test_accuracy);
  EXPECT_NEAR(0.0, e_tg.calculate(), test_accuracy);
  EXPECT_NEAR(1.0 / std::tan(1.0), e_ctg.calculate(), test_accuracy);
  EXPECT_DOUBLE_EQ(7.5, e_abs.calculate());
  EXPECT_NEAR(M_E, e_exp.calculate(), test_accuracy);
  EXPECT_NEAR(0.0, e_ln.calculate(), test_accuracy);
  EXPECT_NEAR(2.0, e_lg.calculate(), test_accuracy);
}

TEST(ClassExpression, can_manage_variables_and_recalculate_normal) {
  Expression expr("x * sin(y) + abs(x - 10)");

  EXPECT_EQ(2u, expr.get_variables().get_size());
  EXPECT_FALSE(expr.is_variable_set('x'));
  EXPECT_FALSE(expr.is_variable_set('y'));
  EXPECT_FALSE(expr.are_variables_set());

  expr.set_variable('x', 3.0);
  EXPECT_TRUE(expr.is_variable_set('x'));
  EXPECT_FALSE(expr.are_variables_set());

  expr.set_variable('y', M_PI / 2.0);
  EXPECT_TRUE(expr.is_variable_set('y'));
  EXPECT_TRUE(expr.are_variables_set());
  EXPECT_DOUBLE_EQ(3.0, expr.get_variable('x'));
  EXPECT_NEAR(10.0, expr.calculate(), test_accuracy);

  expr.set_variable('x', 12.0);
  expr.set_variable('y', 0.0);
  EXPECT_NEAR(2.0, expr.calculate(), test_accuracy);
}

TEST(ClassExpression, can_register_duplicate_variables_once) {
  Expression expr("x + x * x - x");

  EXPECT_EQ(1u, expr.get_variables().get_size());
  expr.set_variable('x', 4.0);
  EXPECT_DOUBLE_EQ(16.0, expr.calculate());
}

TEST(ClassExpression, can_throw_when_variable_unknown_or_not_set) {
  Expression expr("x + 1");

  EXPECT_THROW(expr.get_variable('z'), std::invalid_argument);
  EXPECT_THROW(expr.set_variable('z', 5.0), std::invalid_argument);
  EXPECT_THROW(expr.is_variable_set('z'), std::invalid_argument);
  EXPECT_THROW(expr.calculate(), std::invalid_argument);
}

TEST(ClassExpression, can_throw_when_calculate_empty_or_domain_error) {
  Expression empty_expr;
  EXPECT_THROW(empty_expr.calculate(), std::logic_error);

  Expression parsed_only;
  parsed_only.parse("2 + 2");
  EXPECT_THROW(parsed_only.calculate(), std::logic_error);

  Expression div_zero("10 / (2 - 2)");
  EXPECT_THROW(div_zero.calculate(), std::invalid_argument);

  Expression bad_ln("ln(-2)");
  EXPECT_THROW(bad_ln.calculate(), std::invalid_argument);

  Expression bad_lg("lg(0)");
  EXPECT_THROW(bad_lg.calculate(), std::invalid_argument);

  Expression bad_ctg("ctg(0)");
  EXPECT_THROW(bad_ctg.calculate(), std::invalid_argument);

  Expression bad_pow("0 ^ (-2)");
  EXPECT_THROW(bad_pow.calculate(), std::invalid_argument);
}
