/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 6: Diseño e implementación de un simulador de autómatas finitos
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 22/10/2024
 * Archivo main.cc: programa cliente.
 * Contiene la función main del proyecto que usa la clase Automaton aceptar o
 * rechazar una determinada cadena
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>     // exit

#include "automaton.h"

/**
 * @brief Función que comprueba el uso correcto del programa y ofrece una opción --help
 * @param argc Número de argumentos pasados por línea de comandos.
 * @param argv Array de cadenas que contiene los argumentos pasados por línea de comandos.
 */
void Usage(int argc, char* argv[]) {
  if (argc != 3) {
    if (argc == 2) {
      std::string parameter = argv[1];
      if (parameter == "--help") {
        std::cout << "Modo de empleo: " << argv[0] << " input.fa input.txt" << std::endl
                  << "Formato de input.fa" << std::endl
                  << "• Línea 1: Símbolos del alfabeto separados por espacios." << std::endl
                  << "• Línea 2: Número total de estados del autómata." << std::endl
                  << "• Línea 3: Estado de arranque del autómata." << std::endl
                  << "• A continuación figurará una línea para cada uno de los estados. Cada línea" << std::endl
                  << "  contendrá los siguientes números, separados entre sí por espacios en blanco:" << std::endl
                  << "  • Número identificador del estado. Los estados del autómata se representarán" << std::endl
                  << "    mediante números naturales. La numeración de los estados corresponderá a los" << std::endl
                  << "    primeros números comenzando en 0." << std::endl
                  << "  • Un 1 si se trata de un estado de aceptación y un 0 en caso contrario." << std::endl
                  << "  • Número de transiciones que posee el estado." << std::endl
                  << "  • A continuación, para cada una de las transiciones, y utilizando espacios en" << std::endl
                  << "    blanco como separadores, se detallará la información siguiente:" << std::endl
                  << "    • Símbolo de entrada necesario para que se produzca la transición. Para re-" << std::endl
                  << "      presentar la cadena vacía (el no consumir símbolo de la entrada) se utilizará" << std::endl
                  << "      el carácter &." << std::endl
                  << "    • Estado destino de la transición." << std::endl;
        exit(0);
      }
    }
    std::cout << "Modo de empleo: " << argv[0] << " input.fa input.txt" << std::endl
              << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(0);
  }
}

/**
 * @brief Función principal del programa
 * @param argc Número de argumentos pasados al programa.
 * @param argv Array de punteros a caracteres que contiene los argumentos pasados por línea de comandos.
 * @return int Código de retorno del programa. 0 si la ejecución fue exitosa, otro valor si hubo errores.
 */
int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::string fa = argv[1], inputs = argv[2];
  std::ifstream input(fa);
  if (!input.is_open()) {
    std::cerr << "No se pudo abrir el archivo " << fa << std::endl;
    return 1;
  }
  std::stringstream buffer;
  buffer << input.rdbuf();
  std::string content = buffer.str();
  input.close();
  Automaton automaton(content);
  std::ifstream strings(inputs);
  if (!strings.is_open()) {
    std::cerr << "No se pudo abrir el archivo " << inputs << std::endl;
    return 1;
  }
  std::string line;
  while (std::getline(strings, line)) {
    std::cout << line << " --- " << (automaton.CheckString(line) ? "Acepted" : "Rejected") << std::endl;
  }
  return 0;
}
