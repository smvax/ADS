// Copyright 2026 smvax

#include "../lib_calculator/expression.h"

#include <cfloat>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>

enum ParserState { StateStart, StateInNumber, StateInWord };

static bool is_digit(char c) {
  return c >= '0' && c <= '9';
}
static bool is_lower_letter(char c) {
  return c >= 'a' && c <= 'z';
}
static bool is_letter(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}
static bool is_operator(char c) {
  return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
static int get_operator_priority(char op) {
  if (op == '+' || op == '-') {
    return 1;
  }
  if (op == '*' || op == '/') {
    return 2;
  }
  if (op == '^') {
    return 4;
  }
  return -1;
}

using MathFunc = double (*)(double);  // for linter

static MathFunc find_function(const std::string& name) {
  if (name == "sin") {
    return my_sin;
  }
  if (name == "cos") {
    return my_cos;
  }
  if (name == "tg") {
    return my_tg;
  }
  if (name == "ctg") {
    return my_ctg;
  }
  if (name == "abs") {
    return my_abs;
  }
  if (name == "exp") {
    return my_exp;
  }
  if (name == "ln") {
    return my_ln;
  }
  if (name == "lg") {
    return my_lg;
  }
  return nullptr;
}

Expression::Expression(const std::string& expr) {
  parse(expr);
  construct_polish_record();
}

double Expression::get_variable(char name) const {
  for (size_t i = 0; i < _variables.get_size(); ++i) {
    if (_variables[i].first == name) {
      return _variables[i].second;
    }
  }
  throw std::invalid_argument(std::string(  // for concatenation
      "ERROR: Unknown variable: ") + name + "!");
}
bool Expression::are_variables_set() const noexcept {
  for (size_t i = 0; i < _variables.get_size(); ++i) {
    if (_variables[i].second == DBL_MAX) {
      return false;
    }
  }
  return true;
}

void Expression::set_variable(char name, double value) {
  for (size_t i = 0; i < _variables.get_size(); ++i) {
    if (_variables[i].first == name) {
      _variables[i].second = value;
      return;
    }
  }
  throw std::invalid_argument(std::string(
      "ERROR: Unknown variable: ") + name + "!");
}

void Expression::parse(const std::string& expr) {
  _raw_expr = expr;
  _lexems = TSLList<Lexem>();
  _rev_polish = TSLList<Lexem>();
  _variables = TVector<std::pair<char, double>>();
  if (expr.empty()) {
    throw_parse_error(expr, 0, "empty expression");
  }
  ParserState state = StateStart;
  std::string buffer;
  size_t lex_start = 0;
  bool has_dot = false;
  for (size_t i = 0; i <= expr.size(); ++i) {
    bool at_end = (i == expr.size());
    char c = at_end ? ' ' : expr[i];

    if (state == StateInNumber) {
      if (!at_end) {
        if (is_digit(c)) {
          buffer.push_back(c);
          continue;
        }
        if (c == '.') {
          if (has_dot) {
            throw_parse_error(expr, i, "multiple points in number");
          }
          has_dot = true;
          buffer.push_back(c);
          continue;
        }
        if (is_letter(c)) {
          throw_parse_error(expr, i, "unexpected letter in number");
        }
      }
      register_number(buffer, lex_start, expr);
      buffer.clear();
      has_dot = false;
      state = StateStart;

    } else if (state == StateInWord) {
      if (!at_end && (is_letter(c) || is_digit(c))) {
        buffer.push_back(c);
        continue;
      }
      register_word(buffer, lex_start, expr);
      buffer.clear();
      state = StateStart;
    }

    if (at_end || c == ' ' || c == '\t') {
      continue;
    }

    if (is_digit(c)) {
      state = StateInNumber;
      lex_start = i;
      has_dot = false;
      buffer.push_back(c);
    } else if (c == '.') {
      throw_parse_error(expr, i, "number cannot start with point");
    } else if (is_letter(c)) {
      state = StateInWord;
      lex_start = i;
      buffer.push_back(c);
    } else if (is_operator(c)) {
      int prior = get_operator_priority(c);
      _lexems.push_back(
          Lexem(std::string(1, c), Operator, DBL_MAX, prior, nullptr, i));
    } else if (c == '(') {
      _lexems.push_back(Lexem("(", OpenBracket, DBL_MAX, -1, nullptr, i));
    } else if (c == ')') {
      _lexems.push_back(Lexem(")", ClosedBracket, DBL_MAX, -1, nullptr, i));
    } else {
      throw_parse_error(expr, i,
                        std::string("unsupported character '") + c + "'");
    }
  }
  if (_lexems.is_empty()) {
    throw_parse_error(expr, 0, "expression contains only spaces");
  }
}

void Expression::construct_polish_record() {
  if (_lexems.is_empty()) {
    throw_parse_error(_raw_expr, 0, "no lexems to build polish record");
  }
  _rev_polish = TSLList<Lexem>();
  int bracket_balance = 0;
  bool has_prev = false;
  Lexem prev;
  for (Lexem& cur : _lexems) {
    if (!has_prev) {
      if (cur.type == Operator) {
        if (cur.name == "-") {
          cur.type = UnaryOperator;
          cur.priority = 3;
        } else {
          throw_parse_error(_raw_expr, cur.position,
                            "binary operator at start of expression");
        }
      } else if (cur.type == ClosedBracket) {
        throw_parse_error(_raw_expr, cur.position,
                          "closing bracket at start of expression");
      }
    } else {
      if (prev.type == OpenBracket && cur.type == Operator) {
        if (cur.name == "-") {
          cur.type = UnaryOperator;
          cur.priority = 3;
        } else {
          throw_parse_error(_raw_expr, cur.position,
                            "binary operator after opening bracket");
        }
      } else if (prev.type == Function && cur.type != OpenBracket) {
        throw_parse_error(_raw_expr, cur.position,
                          "expected '(' after function name");
      } else if ((prev.type == Operator || prev.type == UnaryOperator) &&
                 (cur.type == Operator || cur.type == UnaryOperator ||
                  cur.type == ClosedBracket)) {
        throw_parse_error(_raw_expr, cur.position,
                          "invalid lexem after operator");
      } else if (prev.type == OpenBracket && cur.type == ClosedBracket) {
        throw_parse_error(_raw_expr, cur.position, "empty brackets");
      } else if ((prev.type == Constant || prev.type == Variable ||
                  prev.type == ClosedBracket) &&
                 (cur.type == Constant || cur.type == Variable ||
                  cur.type == Function || cur.type == OpenBracket)) {
        throw_parse_error(_raw_expr, cur.position,
                          "missing operator between operands");
      }
    }
    if (cur.type == OpenBracket) {
      ++bracket_balance;
    } else if (cur.type == ClosedBracket) {
      --bracket_balance;
      if (bracket_balance < 0) {
        throw_parse_error(_raw_expr, cur.position, "unmatched closing bracket");
      }
    }
    prev = cur;
    has_prev = true;
  }
  if (bracket_balance != 0) {
    throw_parse_error(_raw_expr, _raw_expr.size(), "unclosed opening bracket");
  }
  if (prev.type != Constant && prev.type != Variable &&
      prev.type != ClosedBracket) {
    throw_parse_error(_raw_expr, prev.position,
                      "expression cannot end with operator or function");
  }

  TStackOnList<Lexem> op_stack(_lexems.size());
  for (const Lexem& cur : _lexems) {
    if (cur.type == Constant || cur.type == Variable) {
      _rev_polish.push_back(cur);
    } else if (cur.type == Function || cur.type == OpenBracket) {
      op_stack.push(cur);
    } else if (cur.type == Operator || cur.type == UnaryOperator) {
      while (!op_stack.is_empty()) {
        const Lexem& top = op_stack.top();
        if (top.type != Operator && top.type != UnaryOperator) {
          break;
        }
        bool is_right_assoc = (cur.name == "^" || cur.type == UnaryOperator);
        bool should_pop = is_right_assoc ? (top.priority > cur.priority)
                                         : (top.priority >= cur.priority);
        if (!should_pop) {
          break;
        }
        _rev_polish.push_back(op_stack.pop());
      }
      op_stack.push(cur);
    } else if (cur.type == ClosedBracket) {
      while (!op_stack.is_empty() && op_stack.top().type != OpenBracket) {
        _rev_polish.push_back(op_stack.pop());
      }
      op_stack.pop();
      if (!op_stack.is_empty() && op_stack.top().type == Function) {
        _rev_polish.push_back(op_stack.pop());
      }
    }
  }
  while (!op_stack.is_empty()) {
    _rev_polish.push_back(op_stack.pop());
  }
}

double Expression::calculate() {
  if (_rev_polish.is_empty()) {
    throw std::logic_error("polish record is empty");
  }
  TStackOnList<Lexem> eval_stack(_rev_polish.size());
  for (const Lexem& cur : _rev_polish) {
    if (cur.type == Constant) {
      eval_stack.push(cur);
    } else if (cur.type == Variable) {
      double val = get_variable(cur.name[0]);
      if (val == DBL_MAX) {
        throw std::invalid_argument(
            std::string("ERROR: Variable is not set: ") + cur.name);
      }
      eval_stack.push(Lexem(cur.name, Constant, val));
    } else if (cur.type == UnaryOperator) {
      Lexem operand = eval_stack.pop();
      eval_stack.push(Lexem("NONE", Constant, -operand.value));
    } else if (cur.type == Function) {
      Lexem operand = eval_stack.pop();
      double res = cur.function(operand.value);
      eval_stack.push(Lexem("NONE", Constant, res));
    } else if (cur.type == Operator) {
      Lexem right = eval_stack.pop();
      Lexem left = eval_stack.pop();
      double res = 0;
      if (cur.name == "+") {
        res = left.value + right.value;
      } else if (cur.name == "-") {
        res = left.value - right.value;
      } else if (cur.name == "*") {
        res = left.value * right.value;
      } else if (cur.name == "/") {
        if (right.value == 0) {
          throw std::invalid_argument("ERROR: Division by zero!");
        }
        res = left.value / right.value;
      } else if (cur.name == "^") {
        res = my_pow(left.value, right.value);
      }
      eval_stack.push(Lexem("NONE", Constant, res));
    }
  }
  return eval_stack.pop().value;
}

void Expression::register_variable(char name) {
  for (size_t i = 0; i < _variables.get_size(); ++i) {
    if (_variables[i].first == name) {
      return;
    }
  }
  _variables.push_back(std::make_pair(name, DBL_MAX));
}
void Expression::register_number(const std::string& buffer,
    size_t start_pos, const std::string& expr) {
  if (buffer.empty() || buffer.back() == '.') {
    throw_parse_error(expr, start_pos + buffer.size(), "invalid number format");
  }
  double val = std::stod(buffer);
  _lexems.push_back(Lexem(buffer, Constant, val, -1, nullptr, start_pos));
}
void Expression::register_word(const std::string& buffer,
    size_t start_pos, const std::string& expr) {
  if (buffer.size() == 1 && is_lower_letter(buffer[0])) {
    _lexems.push_back(Lexem(buffer, Variable, DBL_MAX, -1, nullptr, start_pos));
    register_variable(buffer[0]);
    return;
  }
  double (*fn)(double) = find_function(buffer);
  if (fn != nullptr) {
    _lexems.push_back(Lexem(buffer, Function, DBL_MAX, 5, fn, start_pos));
    return;
  }
  throw_parse_error(expr, start_pos,
      "unknown function or invalid variable '" + buffer + "'");
}
void Expression::throw_parse_error(const std::string& expr,
    size_t pos, const std::string& reason) const {
  std::string prefix = "Input expression: ";
  std::string message = prefix + expr + "\n";
  message += std::string(prefix.size() + pos, ' ') + "^\n";
  message += "Error in function 'Parser::parse()' at "
      + std::to_string(pos) + " symbol: " + reason;
  throw std::invalid_argument(message);
}
