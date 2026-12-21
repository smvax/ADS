// Copyright 2026 smvax

#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "../lib_calculator/expression.h"

static void print_state(const Expression* expr) {
  std::cout << "Current expression:" << std::endl;
  if (expr == nullptr) {
    std::cout << "<not set>" << std::endl << std::endl;
    std::cout << "Variables and values:" << std::endl << "<none>"
        << std::endl << std::endl;
    return;
  }
  std::cout << expr->get_raw_expr() << std::endl << std::endl;
  std::cout << "Variables and values:" << std::endl;
  const TVector<std::pair<char, double>>& vars = expr->get_variables();
  if (vars.get_size() == 0) {
    std::cout << "<none>" << std::endl << std::endl;
    return;
  }
  for (size_t i = 0; i < vars.get_size(); ++i) {
    char name = vars[i].first;
    std::cout << name << " = ";
    if (expr->is_variable_set(name)) {
      std::cout << vars[i].second;
    } else {
      std::cout << "?";
    }
    if (i + 1 < vars.get_size()) {
      std::cout << ", ";
    }
  }
  std::cout << std::endl << std::endl;
}

int main() {
  std::unique_ptr<Expression> current_expr;

  while (true) {
    print_state(current_expr.get());
    std::cout << "Menu:" << std::endl
              << "1. Create new expression" << std::endl
              << "2. Set variables" << std::endl
              << "3. Calculate expression value" << std::endl
              << "0. Exit" << std::endl << std::endl
              << "Your choice: ";

    std::string choice_line;
    if (!std::getline(std::cin, choice_line)) {
      break;
    }

    if (choice_line == "0") {
      break;
    }

    if (choice_line == "1") {
      std::cout << "Enter expression: ";
      std::string input;
      if (!std::getline(std::cin, input)) {
        break;
      }
      try {
        auto next_expr = std::make_unique<Expression>(input);
        current_expr = std::move(next_expr);
      } catch (const std::exception& ex) {
        std::cout << std::endl << ex.what() << std::endl << std::endl;
      }
    } else if (choice_line == "2") {
      if (!current_expr) {
        std::cout << std::endl << "Create an expression first."
            << std::endl << std::endl;
        continue;
      }
      const TVector<std::pair<char, double>>& vars =
          current_expr->get_variables();
      if (vars.get_size() == 0) {
        std::cout << std::endl << "Expression has no variables." <<
            std::endl << std::endl;
        continue;
      }
      for (size_t i = 0; i < vars.get_size(); ++i) {
        char name = vars[i].first;
        std::cout << name << " = ";
        std::string val_line;
        if (!std::getline(std::cin, val_line)) {
          break;
        }
        if (val_line.empty()) {
          continue;
        }
        try {
          size_t parsed_len = 0;
          double val = std::stod(val_line, &parsed_len);
          if (parsed_len != val_line.size()) {
            throw std::invalid_argument("invalid number");
          }
          current_expr->set_variable(name, val);
        } catch (const std::exception&) {
          std::cout << "Invalid value for '" << name << "', skipped."
                    << std::endl;
        }
      }
      std::cout << std::endl;
    } else if (choice_line == "3") {
      if (!current_expr) {
        std::cout << std::endl << "Create an expression first." <<
            std::endl << std::endl;
        continue;
      }
      if (!current_expr->are_variables_set()) {
        std::cout << std::endl << "Set values for all variables first." <<
            std::endl << std::endl;
        continue;
      }
      try {
        double result = current_expr->calculate();
        std::cout << std::endl << "Result: " << result <<
            std::endl << std::endl;
      } catch (const std::exception& ex) {
        std::cout << std::endl << ex.what() << std::endl << std::endl;
      }
    } else {
      std::cout << std::endl << "Unknown menu item." <<
          std::endl << std::endl;
    }
  }
  return 0;
}
