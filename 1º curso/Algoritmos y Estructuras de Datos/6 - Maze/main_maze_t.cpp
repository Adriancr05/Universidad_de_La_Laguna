// AUTOR: Adrián Castro Rodríguez
// FECHA: 30 Abr 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 6

#include <iostream>
#include "maze_t.hpp"

int main() {
  maze_t M;
  std::cin >> M;
  std::cout << M << std::endl;
  if (M.solve()) {
    std::cout << "¡¡ Se ha encontrado una salida al laberinto !!" << std::endl;
    std::cout << M << std::endl;
    std::cout << "Solución ";
    M.print_solution();
    // modificación
    std::cout << std::endl;
    std::cout << "Número de giros a la izquierda: " << M.get_giro_izq() << std::endl;
  } else {
    std::cout << "No se ha podido encontrar la salida del laberinto..." << std::endl;
  }
  return 0;
}
