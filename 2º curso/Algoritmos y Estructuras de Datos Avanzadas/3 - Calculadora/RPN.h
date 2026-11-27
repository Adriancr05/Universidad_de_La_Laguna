#pragma once

#include <iostream>
#include <string>
#include <stack>
#include <queue>

#include "BigNumber.h"

// Definición de plantilla de clases BigRational
template <unsigned char Base>
class RPN {
 public:
  RPN() : stack_(), numbers_() {}
  RPN(const std::map<std::string, BigNumber<Base>*>& numbers) : stack_(), numbers_(numbers) {}
  ~RPN() {}
  BigNumber<Base>* evaluate(std::queue<std::string>&);
 private:
  std::stack<BigNumber<Base>*> stack_;
  std::map<std::string, BigNumber<Base>*> numbers_;
  void operate(const char operador);
};

// Evalúa una expresión
template<unsigned char Base>
BigNumber<Base>* RPN<Base>::evaluate(std::queue<std::string>& q) {
  while (!q.empty()) {
    std::string c = q.front(); q.pop();
    (c == "+" || c == "-" ||c == "*" ||c == "/") ? operate(c[0]) : stack_.push(numbers_[c]);
  }
  BigNumber<Base>* result = stack_.top(); stack_.pop();
  return result;
}

// Ejecuta una operación independiente
template<unsigned char Base>
void RPN<Base>::operate(const char c) {
  if (stack_.size() < 2) throw BigNumberWrongFormatFile();
  BigNumber<Base>* b = stack_.top(); stack_.pop();
  BigNumber<Base>* a = stack_.top(); stack_.pop();
  switch (c) {
    case '+': stack_.push((*a + *b).clone()); break;
    case '-': stack_.push((*a - *b).clone()); break;
    case '*': stack_.push((*a * *b).clone()); break;
    case '/': stack_.push((*a / *b).clone()); break;
  }
}
