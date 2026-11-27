#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <queue>
#include <map>

#include "BigNumber.h"

// Lee todos los números junto con sus etiquetas y devuelve el std::map correspondiente
template <unsigned char Base>
std::map<std::string, BigNumber<Base>*> read_numbers(std::ifstream& is, std::vector<std::string>& op) {
  std::map <std::string, BigNumber<Base>*> numbers;
  std::string line;
  while (std::getline(is, line)) {
    if (line.empty()) continue;
    if (line.find('=') == std::string::npos) {
      op.push_back(line);
    } else {
      std::istringstream iss(line);
      std::string label, n;
      char equal;
      iss >> label >> equal >> n;
      numbers.emplace(label, BigNumber<Base>::create(n));
    }
  }
  return numbers;
}

// Evalúa una expresión y devuelve el resultado junto con su etiqueta
template <unsigned char Base>
std::map<std::string, BigNumber<Base>*> evaluate(const std::map<std::string, BigNumber<Base>*>& numbers, const std::vector<std::string>& op) {
  std::map<std::string, BigNumber<Base>*> results;
  for (const std::string& str : op) {
    std::istringstream iss(str);
    std::string label;
    char question;
    iss >> label >> question;
    std::queue<std::string> q;
    std::string tmp;
    while (iss >> tmp) {
      q.push(tmp);
    }
    RPN<Base> r(numbers);
    results.emplace(label, r.evaluate(q));
  }
  return results;
}

// Imprime el resultado en el fichero de salida
template <unsigned char Base>
void print_result(std::ifstream& is, std::ofstream& os, const int base) {
  std::vector<std::string> op;
  std::map<std::string, BigNumber<Base>*> numbers = read_numbers<Base>(is, op);
  os << "Base = " << base << std::endl;
  for (const auto& number : numbers) {
    os << number.first << " = " << *(number.second) << std::endl;
  }
  std::map<std::string, BigNumber<Base>*> results = evaluate<Base>(numbers, op);
  for (const auto& result : results) {
    os << result.first << " = " << *(result.second) << std::endl;
  }
}
