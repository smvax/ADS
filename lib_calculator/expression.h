// Copyright 2026 smvax

#ifndef LIB_CALCULATOR_EXPRESSION_H_
#define LIB_CALCULATOR_EXPRESSION_H_

#include <cstddef>
#include <string>
#include <utility>

#include "../lib_calculator/lexem.h"
#include "../lib_singly_linked_list/singly_linked_list.h"
#include "../lib_stack_on_list/stack_on_list.h"
#include "../lib_vector/vector.h"

class Expression {
  std::string _raw_expr;
  TSLList<Lexem> _lexems;
  TSLList<Lexem> _rev_polish;
  TVector<std::pair<char, double>> _variables;

 public:
  Expression() = default;
  explicit Expression(const std::string& expr);

  double get_variable(char name) const;
  inline const std::string& get_raw_expr() const noexcept;
  inline const TSLList<Lexem>& get_lexems() const noexcept;
  inline const TSLList<Lexem>& get_rev_polish() const noexcept;
  inline const TVector<std::pair<char, double>>& get_variables() const noexcept;
  bool is_variable_set(char name) const;
  bool are_variables_set() const noexcept;

  void set_variable(char name, double value);

  void parse(const std::string& expr);
  void construct_polish_record();
  double calculate();

 private:
  void register_variable(char name);
  // for parsing:
  void register_number(const std::string& buffer,
      size_t start_pos, const std::string& expr);
  void register_word(const std::string& buffer,
      size_t start_pos, const std::string& expr);
  void throw_parse_error(const std::string& expr,
      size_t pos, const std::string& reason) const;
};

inline const std::string& Expression::get_raw_expr() const noexcept {
  return _raw_expr;
}
inline const TSLList<Lexem>& Expression::get_lexems() const noexcept {
  return _lexems;
}
inline const TSLList<Lexem>& Expression::get_rev_polish() const noexcept {
  return _rev_polish;
}
inline const TVector<std::pair<char, double>>& Expression::get_variables()
    const noexcept {
  return _variables;
}
inline bool Expression::is_variable_set(char name) const {
  return get_variable(name) != DBL_MAX;
}

#endif  // LIB_CALCULATOR_EXPRESSION_H_
