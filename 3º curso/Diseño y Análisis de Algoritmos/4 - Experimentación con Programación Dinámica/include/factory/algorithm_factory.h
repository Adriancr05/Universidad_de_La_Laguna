/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 4 - Experimentación con Programación Dinámica
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Mar 17 2026
 */

#ifndef ALGORITHM_FACTORY_H
#define ALGORITHM_FACTORY_H

#include <string>
#include <fstream>

#include "../../lib/json.hpp"
#include "../algorithm/algorithm.h"
#include "../algorithm/scheduling_dc.h"
#include "../algorithm/scheduling_dp.h"
#include "../algorithm/scheduling_greedy.h"
#include "../instance/scheduling_instance.h"

using json = nlohmann::json;

// Creates algorithm objects dynamically based on JSON configuration files.
class AlgorithmFactory {
 public:
  static Algorithm* create(const std::string& json_file, const Instance* instance);
 private:
  static Algorithm* create_from_json(const json& node, const Instance* instance);
};

#endif  // ALGORITHM_FACTORY_H