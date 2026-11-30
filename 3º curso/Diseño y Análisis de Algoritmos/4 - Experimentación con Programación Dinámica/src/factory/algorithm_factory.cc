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

#include "../../include/factory/algorithm_factory.h"

// Creates an algorithm instance based on the JSON configuration file.
Algorithm* AlgorithmFactory::create(const std::string& json_file, const Instance* instance) {
  std::ifstream file(json_file);
  if (!file.is_open()) {
    throw std::runtime_error("No se pudo abrir el fichero de configuración: " + json_file);
  }
  json config;
  file >> config;
  return create_from_json(config, instance);
}

// Recursively builds the algorithm hierarchy from JSON configuration.
Algorithm* AlgorithmFactory::create_from_json(const json& node, const Instance* instance) {
  if (!node.contains("class")) {
    throw std::runtime_error("El JSON no contiene el campo 'class'");
  }

  std::string class_name = node["class"];

  if (class_name == "BinaryDivideAndConquer") {
    if (!node.contains("smallSolver")) {
      throw std::runtime_error("BinaryDivideAndConquer requiere el campo 'smallSolver'");
    }
    Algorithm* small_solver = create_from_json(node["smallSolver"], instance);
    return new SchedulingDC(instance, small_solver);
  }

  if (class_name == "Greedy") {
    return new SchedulingGreedy();
  }

  if (class_name == "DynamicProgramming") {
    return new SchedulingDP();
  }

  throw std::runtime_error("Clase desconocida: " + class_name);
}