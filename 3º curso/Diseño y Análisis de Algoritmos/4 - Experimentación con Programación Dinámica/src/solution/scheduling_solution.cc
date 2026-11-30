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

#include "../../include/solution/scheduling_solution.h"

// Constructor
SchedulingSolution::SchedulingSolution(size_t num_employees, size_t num_days)
  : schedule_(num_employees, std::vector<int>(num_days, -1)) {}

// Computes the objective function value as satisfaction sum plus covered shifts.
int SchedulingSolution::objective(const SchedulingInstance& inst) const {
  int sastisfaction_sum     = 0;
  int shifts_covered_sum = 0;
  for (size_t e = 0; e < num_employees(); ++e) {
    for (size_t d = 0; d < num_days(); ++d) {
      if (schedule_[e][d] != -1) {
        sastisfaction_sum += inst.satisfaction(e, d, schedule_[e][d]);
      }
    }
  }
  for (size_t d = 0; d < num_days(); ++d) {
    for (size_t t = 0; t < inst.num_shifts(); ++t) {
      int assigned = 0;
      for (size_t e = 0; e < num_employees(); ++e) {
        if (schedule_[e][d] == static_cast<int>(t)) assigned++;
      }
      if (assigned >= inst.required(d, t)) shifts_covered_sum++;
    }
  }
  return sastisfaction_sum + shifts_covered_sum * 100;
}

// Verifies if each employee has the correct number of rest days.
bool SchedulingSolution::check_free_days(const SchedulingInstance& inst) const {
  for (size_t e = 0; e < num_employees(); ++e) {
    int rest_days = 0;
    for (size_t d = 0; d < num_days(); ++d) {
      if (schedule_[e][d] == -1) rest_days++;
    }
    if (rest_days != inst.free_days(e)) return false;
  }
  return true;
}

// Outputs the scheduling solution in a formatted table with statistics.
void SchedulingSolution::print(const SchedulingInstance& inst, long long time, std::ostream& os) const {
  size_t D = num_days();
  size_t E = num_employees();

  os << "\n=== Solución de Planificación ===\n";
  os << "┌─────────────";
  for (size_t d = 0; d < D; ++d) os << "┬───────";
  os << "┐\n";

  os << "│             ";
  for (size_t d = 0; d < D; ++d) os << "│ Día " << std::setw(2) << std::left << (d + 1);
  os << "│\n";

  os << "├─────────────";
  for (size_t d = 0; d < D; ++d) os << "┼───────";
  os << "┤\n";

  for (size_t e = 0; e < E; ++e) {
    std::string emp_name = inst.employee_name(e);
    os << "│ " << std::setw(12) << std::left << emp_name;
    
    for (size_t d = 0; d < D; ++d) {
      if (schedule_[e][d] == -1) {
        os << "│  REST ";
      } else {
        std::string shift = inst.shift_name(schedule_[e][d]);
        os << "│   " << std::setw(3) << std::left << shift << " ";
      }
    }
    os << "│\n";
  }

  os << "└─────────────";
  for (size_t d = 0; d < D; ++d) os << "┴───────";
  os << "┘\n";

  os << "Función objetivo: " << objective(inst) << std::endl;
  os << "Tiempo: " << time << " µs" << std::endl;
  os << "Restricción descansos: " << (check_free_days(inst) ? "Ok" : "No cumplida") << std::endl;

  bool turnos_ok = true;
  for (size_t d = 0; d < num_days(); ++d) {
    for (size_t t = 0; t < inst.num_shifts(); ++t) {
      int assigned = 0;
      for (size_t e = 0; e < num_employees(); ++e)
        if (schedule_[e][d] == static_cast<int>(t)) assigned++;
      if (assigned < inst.required(d, t)) {
        if (turnos_ok) os << "Restricción turnos: No cumplida" << std::endl;
        turnos_ok = false;
      }
    }
  }
  if (turnos_ok) os << "Restricción turnos: Ok" << std::endl;
}

// Validates that all shift coverage requirements are met for each day
bool SchedulingSolution::check_shifts(const SchedulingInstance& inst) const {
  for (size_t d = 0; d < num_days(); ++d) {
    for (size_t t = 0; t < inst.num_shifts(); ++t) {
      int assigned = 0;
      for (size_t e = 0; e < num_employees(); ++e) {
        if (schedule_[e][d] == static_cast<int>(t)) assigned++;
      }
      if (assigned < inst.required(d, t)) return false;
    }
  }
  return true;
}