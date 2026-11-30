/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 1: Análisis de Algoritmos
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 11/02/2026
 */

 #include <vector>
 #include <string>
 #include <iomanip>
 #include <sstream>
 #include <iostream>
 #include <algorithm>

 #include "../include/algorithm.h"
 #include "../include/chronometer.h"

 int main() {
   constexpr int entries = 50;
   Chronometer chrono;
   MatrixProductRows algorithm_1;
   MatrixProductColumns algorithm_2;
   std::vector<std::tuple<int, int, long long, long long>> results;
   for (int i = 0; i < entries; i++) {
     MatrixInstance instance;
     int n = instance.get_A().get_n();
     int m = instance.get_B().get_m();
     chrono.restart();
     chrono.start();
     Solution* solution_1 = algorithm_1.solve(&instance);
     chrono.stop();
     long long time_1 = chrono.get_time();
     delete solution_1;
     chrono.restart();
     chrono.start();
     Solution* solution_2 = algorithm_2.solve(&instance);
     chrono.stop();
     long long time_2 = chrono.get_time();
     delete solution_2;
     results.emplace_back(n, m, time_1, time_2);
   }
   std::sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
     int total_a = std::get<0>(a) * std::get<1>(a);
     int total_b = std::get<0>(b) * std::get<1>(b);
     if (total_a != total_b) return total_a < total_b;
     if (std::get<0>(a) != std::get<0>(b)) return std::get<0>(a) < std::get<0>(b);
     else return std::get<1>(a) < std::get<1>(b);
   });
   std::vector<std::tuple<std::string, long long, long long>> displayResults;
   size_t wDim = 10, wRows = 4, wCols = 7;
   for (const auto& [n, m, time_1, time_2] : results) {
     std::ostringstream dimension;
     dimension << n << " × " << m << " = " << n * m;
     std::string dimStr = dimension.str();
     wDim = std::max(wDim, dimStr.length());
     wRows = std::max(wRows, std::to_string(time_1).length());
     wCols = std::max(wCols, std::to_string(time_2).length());
     displayResults.emplace_back(dimStr, time_1, time_2);
   }
   wDim += 2;
   wRows += 4;
   wCols += 2;
   std::cout << std::left << std::setw(wDim - 1) << " Dimensions" << "|" << std::setw(wRows) << "  Rows" << "|"
             << std::setw(wCols) << "  Columns\n" << std::string(wDim + wRows + wCols + 2, '-') << '\n';
   for (const auto& [dimension, time_1, time_2] : displayResults) {
     std::cout << std::left << std::setw(wDim) << (" " + dimension) << "|" << std::right
               << std::setw(wRows - 1) << time_1 << " |" << std::right << std::setw(wCols) << time_2 << "\n";
   }
   return 0;
 }
