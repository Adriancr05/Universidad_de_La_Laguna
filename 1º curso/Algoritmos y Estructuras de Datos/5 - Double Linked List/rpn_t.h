// AUTOR: Adrián Castro Rodríguez
// FECHA: 12 Abr 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 2.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 4

#ifndef RPNT_H_
#define RPNT_H_

#include <iostream>
#include <cctype>
#include <cmath>

#include "queue_l_t.h"

// Clase RPN (Reverse Polish Notation)
template <class T> class rpn_t {
 public:
  // constructor
 rpn_t(void) : stack_(), n_results_(0) {}

  // destructor
  ~rpn_t() {}

  // operaciones
  const int evaluate(queue_l_t<char>&);

  const int get_n_results() const { return n_results_; }     // modificación

 private:
  T stack_;
  int n_results_;     // modificación
  void operate_(const char operador);
};


// operaciones
template<class T> const int rpn_t<T>::evaluate(queue_l_t<char>& q) {
  while (!q.empty()) 	{
    char c = q.front();
    q.pop();
    std::cout << "Sacamos de la cola un carácter: " << c;
    if (isdigit(c)) {
      int i = c - '0';
      stack_.push(i);
      std::cout << " (es un dígito) " << std::endl << "   Lo metemos en la pila..." << std::endl;
    } else {
      std::cout << " (es un operador)" << std::endl;
      operate_(c);
      n_results_++;     // modificación
    }
  }
  int result = stack_.top();
  stack_.pop();
  return result;
}

template<class T> void rpn_t<T>::operate_(const char c) {
  assert(c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == 'r' || c == 'l' || c == 'c');
  int result;
  if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
    int a, b;
    b = stack_.top();
    stack_.pop();
    std::cout << "   Sacamos de la pila un operando: " << b << std::endl;
    a = stack_.top();
    stack_.pop();
    std::cout << "   Sacamos de la pila otro operando: " << a << std::endl;
    switch (c) {
      case '+':
        result = a + b;
        break;
      case '-':
        result = a - b;
        break;
      case '*':
        result = a * b;
        break;
      case '/':
        result = a / b;
        break;
      case '^':
        result = pow(a, b);
        break;
    }
  } else {
    int n = stack_.top();
    stack_.pop();
    std::cout << "   Sacamos de la pila el operando: " << n << std::endl;
    switch (c) {
      case 'r':
        result = sqrt(n);
        break;
      case 'l':
        result = std::log(n) / std::log(2.0);
        break;
      case 'c':
        result = pow(n, 2);
        break;
    }
  }
  stack_.push(result);
  std::cout << "   Metemos en la pila el resultado: " << result << std::endl;
}

#endif  // RPNT_H_
