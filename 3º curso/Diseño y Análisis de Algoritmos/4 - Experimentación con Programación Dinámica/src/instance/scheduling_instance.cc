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

#include "../../include/instance/scheduling_instance.h"

// Constructor that loads and parses instance data from a JSON file.
SchedulingInstance::SchedulingInstance(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("No se pudo abrir: " + filename);
  }
  json data = json::parse(file);

  for (const auto& s : data["shifts"]) {
    shifts_.push_back(s.get<std::string>());
  }
  for (const auto& emp : data["employees"]) {
    employees_.push_back(emp["name"].get<std::string>());
    rest_days_.push_back(emp["freeDays"].get<int>());
  }

  days_ = data["planningHorizon"].get<size_t>();

  size_t E = employees_.size();
  size_t T = shifts_.size();
  satisfaction_.assign(E, std::vector<std::vector<int>>(days_, std::vector<int>(T, 0)));
  min_employees_.assign(days_, std::vector<int>(T, 0));

  for (const auto& entry : data["satisfaction"]) {
    size_t e = entry["employee"].get<size_t>();
    size_t d = entry["day"].get<size_t>();
    size_t t = entry["shift"].get<size_t>();
    satisfaction_[e][d][t] = entry["value"].get<int>();
  }
  for (const auto& entry : data["requiredEmployees"]) {
    size_t d = entry["day"].get<size_t>();
    size_t t = entry["shift"].get<size_t>();
    min_employees_[d][t] = entry["value"].get<int>();
  }
}

// Constructor that creates a sub-instance for a range of days.
SchedulingInstance::SchedulingInstance(const SchedulingInstance& base, size_t day_start, size_t day_end)
  : employees_(base.employees_), shifts_(base.shifts_), days_(day_end - day_start), rest_days_(base.rest_days_) {
  size_t E = employees_.size();
  size_t T = shifts_.size();

  satisfaction_.assign(E, std::vector<std::vector<int>>(days_, std::vector<int>(T, 0)));
  min_employees_.assign(days_, std::vector<int>(T, 0));

  for (size_t d = 0; d < days_; ++d) {
    for (size_t t = 0; t < T; ++t) {
      min_employees_[d][t] = base.min_employees_[day_start + d][t];
      for (size_t e = 0; e < E; ++e) {
        satisfaction_[e][d][t] = base.satisfaction_[e][day_start + d][t];
      }
    }
  }
}

// Outputs the instance details including employees, shifts, and requirements.
void SchedulingInstance::print(std::ostream& os) const {
  os << "\n=== Instancia de Planificación ===\n\n";
  os << "Días: " << days_ << "\n";
  os << "Turnos : ";
  for (const auto& s : shifts_) os << s << " ";
  os << "\n\n";
  
  os << "Empleados (" << employees_.size() << "):\n";
  for (size_t e = 0; e < employees_.size(); ++e) {
    os << "  [" << std::setw(2) << std::right << e << "] ";
    os << std::left << std::setw(11) << employees_[e];
    os << " (descansos: " << rest_days_[e] << ")\n";
  }
  
  os << "\nMínimos por turno (filas = días, columnas = turnos):\n";
  size_t num_shifts = shifts_.size();
  
  std::vector<int> column_widths(num_shifts);
  for (size_t t = 0; t < num_shifts; ++t) {
    column_widths[t] = (shifts_[t].length() == 2) ? 4 : 5;
  }
  
  os << "┌─────────┬";
  for (size_t t = 0; t < num_shifts; ++t) {
    for (int i = 0; i < column_widths[t]; ++i) os << "─";
    if (t < num_shifts - 1) os << "┬";
  }
  os << "┐\n";
  
  os << "│         ";
  for (size_t t = 0; t < num_shifts; ++t) {
    os << "│ " << std::setw(column_widths[t] - 2) << std::left << shifts_[t] << " ";
  }
  os << "│\n";
  
  os << "├─────────┼";
  for (size_t t = 0; t < num_shifts; ++t) {
    for (int i = 0; i < column_widths[t]; ++i) os << "─";
    if (t < num_shifts - 1) os << "┼";
  }
  os << "┤\n";
  
  for (size_t d = 0; d < days_; ++d) {
    os << "│  Día " << std::setw(2) << std::right << (d + 1) << " ";
    for (size_t t = 0; t < num_shifts; ++t) {
      os << "│ " << std::setw(column_widths[t] - 2) << std::right << min_employees_[d][t] << " ";
    }
    os << "│\n";
  }
  
  os << "└─────────┴";
  for (size_t t = 0; t < num_shifts; ++t) {
    for (int i = 0; i < column_widths[t]; ++i) os << "─";
    if (t < num_shifts - 1) os << "┴";
  }
  os << "┘\n";
}

std::ostream& operator<<(std::ostream& os, const SchedulingInstance& inst) {
  inst.print(os);
  return os;
}