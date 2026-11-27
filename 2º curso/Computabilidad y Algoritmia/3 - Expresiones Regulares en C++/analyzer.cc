// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 4: Expresiones regulares en C++
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 08/10/2024
// Archivo analyzer.h: programa de implementación de la clase Analyzer.
// Contiene la implementación de la clase Analyzer.

#include "analyzer.h"

// Constructor por defecto
Analyzer::Analyzer(const std::string& file) : file_(file) {}

// Compruba si hay un comentario de cabezera en el código para usarlo de descripción
std::string Analyzer::Description() const {
  std::regex expression("/\\*(.|\\n)*?\\*/");
  std::smatch matches;
  return regex_search(file_, matches, expression) ? matches[0].str() : "";
}

// Analiza las variables del código (línea, tipo, nombre)
std::vector<std::vector<std::string>> Analyzer::Variables() const {
  std::vector<std::vector<std::string>> variables;
  std::regex expression("^\\s*(int|double) (.*);$");
  std::smatch matches;
  std::istringstream code(file_);
  std::string line;
  int counter = 0;
  while (std::getline(code, line)) {
    counter++;
    if (regex_search(line, matches, expression)) {
      std::string type = (matches[1] == "int") ? "INT" : "DOUBLE";
      variables.push_back({std::to_string(counter), type, matches[2]});
    }
  }
  return variables;
}

// Cuenta el número de variables por tipo
std::vector<int> Analyzer::VariablesNumber() const {
  std::vector<int> variables_number = {0, 0};
  std::vector<std::vector<std::string>> variables = Variables();
  for (const auto& variable : variables) {
    variable[1] == "INT" ? variables_number[0]++ : variables_number[1]++;
  }
  return variables_number;
}

// Analiza los bucles del código (línea, tipo)
std::vector<std::vector<std::string>> Analyzer::Statements() const {
  std::vector<std::vector<std::string>> statements;
  std::regex expression("^\\s*(for|while) ");
  std::smatch matches;
  std::istringstream code(file_);
  std::string line;
  int counter = 0;
  while (std::getline(code, line)) {
    counter++;
    if (regex_search(line, matches, expression)) {
      statements.push_back({std::to_string(counter), matches[1]});
    }
  }
  return statements;
}

// Cuenta el número de bucles por tipo
std::vector<int> Analyzer::StatementsNumber() const {
  std::vector<int> statements_number = {0, 0};
  std::vector<std::vector<std::string>> statements = Statements();
  for (const auto& statement : statements) {
    statement[1] == "for" ? statements_number[0]++ : statements_number[1]++;
  }
  return statements_number;
}

// Comprueba si hay o no función main en el código
bool Analyzer::IsThereMain() const {
  std::regex expression("^\\s*int main\\s*\\(.*\\)");
  std::smatch matches;
  std::istringstream code(file_);
  std::string line;
  while (std::getline(code, line)) {
    if (regex_search(line, matches, expression)) {
      return true;
    }
  }
  return false;
}

// Analiza los comentarios multilínea del código (línea inicio, comentario, línea fin)
std::vector<std::vector<std::string>> Analyzer::MultilineComments() const {
  std::vector<std::vector<std::string>> multiline_comments;
  std::regex expression_begin("^\\s*/\\*");
  std::regex expression_end("\\*/\\s*$");
  std::smatch matches;
  std::istringstream code(file_);
  std::string line;
  int counter = 0;
  while (std::getline(code, line)) {
    counter++;
    if (regex_search(line, matches, expression_begin)) {
      std::vector<std::string> match = {std::to_string(counter)};
      match.push_back(line);
      while (std::getline(code, line)) {
        counter++;
        match.push_back(line);
        if (regex_search(line, matches, expression_end)) {
          match.push_back(std::to_string(counter));
          break;
        }
      }
      multiline_comments.push_back(match);
    }
  }
  return multiline_comments;
}

// Analiza los comentarios de una línea del código (línea, comentario)
std::vector<std::vector<std::string>> Analyzer::SingleLineComments() const {
  std::vector<std::vector<std::string>> single_line_comments;
  std::regex expression("^\\s*(//.*)$");
  std::smatch matches;
  std::istringstream code(file_);
  std::string line;
  int counter = 0;
  while (std::getline(code, line)) {
    counter++;
    if (regex_search(line, matches, expression)) {
      single_line_comments.push_back({std::to_string(counter), matches[1]});
    }
  }
  return single_line_comments;
}
