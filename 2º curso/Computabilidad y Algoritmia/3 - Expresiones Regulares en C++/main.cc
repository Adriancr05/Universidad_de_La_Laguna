// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 4: Expresiones regulares en C++
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 08/10/2024
// Archivo main.cc: programa cliente.
// Contiene la función main del proyecto que usa la clase analyzer para analizar
// el contenido de un fichero de código C++.

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>     // exit

#include "analyzer.h"

// Comprueba el uso correcto del programa y ofrece una opción --help
void Usage(int argc, char* argv[]) {
  if (argc != 3) {
    if (argc == 2) {
      std::string parameter = argv[1];
      if (parameter == "--help") {
        std::cout << "Modo de empleo: " << argv[0] << " code.cc codescheme.txt" << std::endl
                  << "El primer fichero es el fichero de entrada que tiene que ser un fichero de código C++ "
                  << "sintácticamente correcto" << std::endl
                  << "El fichero de salida resumirá la estructura del fichero de entrada: variables declaradas, "
                  << "bucles utilizados, comentarios incluidos así como indicación de la existencia o no de un "
                  << "programa principal." << std::endl;
        exit(0);
      }
    }
    std::cout << "Modo de empleo: " << argv[0] << " code.cc codescheme.txt" << std::endl
              << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(0);
  }
}

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::string code = argv[1], codescheme = argv[2];
  // Se abre el fichero de código
  std::ifstream input(code);
  if (!input.is_open()) {
    std::cerr << "No se pudo abrir el archivo." << std::endl;
    return 1;
  }
  // Se transforma el código a una cadena
  std::stringstream buffer;
  buffer << input.rdbuf();
  std::string content = buffer.str();
  input.close();
  Analyzer file(content);
  // Se abre el fichero de texto
  std::ofstream scheme(codescheme);
  if (!scheme.is_open()) {
    std::cerr << "No se pudo abrir el archivo." << std::endl;
    return 1;
  }
  // Se escribe el nombre del programa
  scheme << "PROGRAM: " << code << std::endl;
  // Se escribe la descripción del programa
  if (file.Description() != "") {
    scheme << "DESCRIPTION:" << std::endl << file.Description() << std::endl;
  }
  // Se escriben las variables
  scheme << std::endl << "VARIABLES:" << std::endl;
  std::vector<std::vector<std::string>> variables = file.Variables();
  for (const auto& variable : variables) {
    scheme << "[Line " << variable[0] << "] " << variable[1] << ": " << variable[2] << std::endl;
  }
  std::vector<int> variables_number = file.VariablesNumber();
  scheme << "Number of int variables: " << variables_number[0] << std::endl
         << "Number of double variables: " << variables_number[1] << std::endl;
  // Se escriben los bucles
  scheme << std::endl << "STATEMENTS:" << std::endl;
  std::vector<std::vector<std::string>> statements = file.Statements();
  for (const auto& statement : statements) {
    scheme << "[Line " << statement[0] << "] LOOP: " << statement[1] << std::endl;
  }
  std::vector<int> statements_number = file.StatementsNumber();
  scheme << "Number of for statements: " << statements_number[0] << std::endl
         << "Number of while statements: " << statements_number[1] << std::endl;
  // Se indica la existencia o no de la función main
  scheme << std::endl << "MAIN:" << std::endl << (file.IsThereMain() ? "True" : "False") << std::endl;
  // Se escriben los comentarios
  scheme << std::endl << "COMMENTS:" << std::endl;
  std::vector<std::vector<std::string>> multiline_comments = file.MultilineComments();
  for (const auto& comment : multiline_comments) {
    if (comment[0] == "1") {
      scheme << "[Line 1-" << comment[comment.size() - 1] << "] DESCRIPTION" << std::endl;
    } else {
      scheme << "[Line " << comment[0] << '-' << comment[comment.size() - 1] << ']' << std::endl;
      for (int i = 1; i < comment.size() - 1; i++) {
        scheme << comment[i] << std::endl;
      }
    }
  }
  std::vector<std::vector<std::string>> single_line_comments = file.SingleLineComments();
  for (const auto& comment : single_line_comments) {
    scheme << "[Line " << comment[0] << "] " << comment[1] << std::endl;
  }
  scheme.close();
  return 0;
}
