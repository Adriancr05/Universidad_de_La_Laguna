// AUTOR: Adrián Castro Rodríguez
// FECHA: 12 Abr 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 2.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 4

#include <iostream>

#include "stack_l_t.h"
#include "queue_l_t.h"
#include "rpn_t.h"

int main(void) {
  rpn_t<stack_l_t<int> > calculadora;
  queue_l_t<char> cola;
  while (!std::cin.eof()) {
    std::cin >> std::ws; // lee los espacios en blanco, que dan problemas
    if (!std::cin.eof()) {
      char c;
      std::cin >> c;
      cola.push(c);
    }
  }
  std::cout << "Expresión a evaluar: ";
  cola.write();
  int r = calculadora.evaluate(cola);
  std::cout << "Resultado: " << r << std::endl;
  // modificación
  std::cout << "Número de inserciones en la pila: " << calculadora.get_n_results() << std::endl;
  return 0;
}
