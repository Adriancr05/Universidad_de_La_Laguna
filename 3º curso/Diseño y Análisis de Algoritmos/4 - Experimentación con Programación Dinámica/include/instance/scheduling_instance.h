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

#ifndef SCHEDULING_INSTANCE_H
#define SCHEDULING_INSTANCE_H

#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "instance.h"
#include "../lib/json.hpp"

using json = nlohmann::json;

// Loads and represents a complete scheduling problem instance from JSON data.
class SchedulingInstance : public Instance {
 public:
  explicit SchedulingInstance(const std::string&);
  SchedulingInstance(const SchedulingInstance&, size_t, size_t);

  inline size_t num_employees() const { return employees_.size(); }
  inline size_t num_shifts() const { return shifts_.size(); }
  inline size_t num_days() const { return days_; }

  inline const std::string& employee_name(size_t e) const { return employees_[e]; }
  inline const std::string& shift_name(size_t t) const { return shifts_[t]; }

  inline int satisfaction(size_t e, size_t d, size_t t) const { return satisfaction_[e][d][t]; }
  inline int required(size_t d, size_t t) const { return min_employees_[d][t]; }
  inline int free_days(size_t e) const { return rest_days_[e]; }

  void print(std::ostream& = std::cout) const;

 private:
  std::vector<std::string> employees_;
  std::vector<std::string> shifts_;
  size_t days_ = 0;

  std::vector<std::vector<std::vector<int>>> satisfaction_;
  std::vector<std::vector<int>> min_employees_;
  std::vector<int> rest_days_;
};

std::ostream& operator<<(std::ostream&, const SchedulingInstance&);

#endif  // SCHEDULING_INSTANCE_H