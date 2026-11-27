/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 8: Gramáticas en Forma Normal de Chomsky
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 5/11/2024
 * Archivo Grammar2CNF.cc: programa cliente.
 * Contiene la función main del proyecto que usa la clase Automaton aceptar o
 * rechazar una determinada cadena
 */

#include <iostream>
#include <fstream>
#include <cstdlib>     // exit()

#include "grammar.h"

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
        std::cout << "Modo de empleo: " << argv[0] << " input.gra output.gra" << std::endl
                  << "Los ficheros de especificación de gramáticas son ficheros de texto plano con extensión" << std::endl
                  << ".gra que contienen los elementos definitorios de la gramática G ≡ (Σ, V, S, P) en este" << std::endl
                  << "orden: símbolos terminales, símbolos no terminales, símbolo de arranque y producciones." << std::endl
                  << "El formato de cada uno de estos elementos en el fichero es el siguiente:" << std::endl
                  << "1. Símbolos terminales (alfabeto): una línea que contiene N, el número de símbolos" << std::endl
                  << "   en el alfabeto seguida de N líneas, cada una de las cuales contiene un símbolo del" << std::endl
                  << "   alfabeto. Cada símbolo del alfabeto debe ser un u ́nico caracter imprimible." << std::endl
                  << "2. Símbolos no terminales: una línea que contiene V , el número de símbolos no" << std::endl
                  << "   terminales, seguida de V líneas, cada una de las cuales contiene una cadena alfa-" << std::endl
                  << "   numérica sin espacios. Se asumirá que el primero de los símbolos no terminales de" << std::endl
                  << "   esta lista será el símbolo de arranque." << std::endl
                  << "3. Producciones: una línea que contiene P , el número de producciones de la gramáti- " << std::endl
                  << "   ca, seguida por P líneas cada una de las cuales contiene una producción en el for-" << std::endl
                  << "   mato:" << std::endl << std::endl
                  << "   A → α" << std::endl << std::endl
                  << "   siendo α ∈ (Σ ∪ V)*, es decir una secuencia de símbolos terminales y no terminales." << std::endl
                  << "   La cadena vacía, ε se representa mediante el carácter &." << std::endl;
        exit(0);
      }
    }
    std::cout << "Modo de empleo: " << argv[0] << " input.gra output.gra" << std::endl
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
  std::string grammar_input = argv[1], grammar_output = argv[2];
  std::ifstream input(grammar_input);
  if (!input.is_open()) {
    std::cerr << "No se pudo abrir el archivo " << grammar_input << std::endl;
    return 1;
  }
  Grammar grammar;
  input >> grammar;
  input.close();
  std::ofstream output(grammar_output);
  if (!output.is_open()) {
    std::cerr << "No se pudo abrir el archivo " << grammar_output << std::endl;
    return 1;
  }
  grammar.CNF();
  output << grammar;
  output.close();
  return 0;
}
