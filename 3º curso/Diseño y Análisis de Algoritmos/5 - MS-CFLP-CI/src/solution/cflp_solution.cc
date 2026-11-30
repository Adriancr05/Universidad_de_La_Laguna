/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 5 - MS-CFLP-CI
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 28 2026
 */

#include "../../include/solution/cflp_solution.h"
#include <cmath>

// Initializes all solution fields from the provided cost, assignment, and compatibility data.
CFLPSolution::CFLPSolution(
  const int fixed_cost,
  const int transport_cost,
  const int total_cost,
  const std::vector<bool>& open,
  const std::vector<short>& residual_capacities,
  const std::vector<std::vector<std::pair<short, double>>>& facilities_of,
  const std::vector<std::vector<std::pair<short, double>>>& clients_of,
  const std::vector<std::vector<short>>& incomp_count)
  : fixed_cost_(fixed_cost),
    transport_cost_(transport_cost),
    total_cost_(total_cost),
    open_(open),
    residual_capacities_(residual_capacities),
    facilities_of_(facilities_of),
    clients_of_(clients_of),
    incomp_count_(incomp_count) {}

// Prints the solution to the output stream.
void CFLPSolution::print(long long time, std::ostream& os) const {
  int open_count = 0;
  for (bool b : open_) if (b) open_count++;
  int incompatibility_count = 0;
  for (const auto& facility_incomp : incomp_count_) {
    for (short count : facility_incomp) {
      incompatibility_count += count;
    }
  }
  os << "Open facilities   : " << open_count << std::endl;
  os << "Fixed Cost        : " << fixed_cost_ << std::endl;
  os << "Transport Cost    : " << transport_cost_ << std::endl;
  os << "Total Cost        : " << total_cost_ << std::endl;
  os << "Incompatibilities : " << incompatibility_count / 2 << std::endl;
  os << "Time (s)          : " << time / 1000000.0 << std::endl;
}

// Returns true if this solution has a strictly lower total cost than the given solution.
bool CFLPSolution::is_better(const Solution* solution) const {
  const auto* other = dynamic_cast<const CFLPSolution*>(solution);
  return total_cost_ < other->total_cost_;
}

// Checks wether or not the solution is feasible
bool CFLPSolution::check_solution(const Instance* instance) const {
  const auto inst = dynamic_cast<const CFLPInstance*>(instance);
  const int num_facilities = inst->get_num_facilities();
  const int num_clients = inst->get_num_clients();
  const std::vector<short>& capacities = inst->get_facilities_capacities();
  const std::vector<short>& demand = inst->get_clients_demand();
  const std::vector<std::vector<short>>& incompatibilities = inst->get_incompatibilities();
  
  for (int i = 0; i < num_clients; i++) {
    short total_assigned = 0;
    for (const auto& [j, fraction] : facilities_of_[i]) {
      short assigned_units = static_cast<short>(std::round(fraction * demand[i]));
      total_assigned += assigned_units;
    }
    if (total_assigned != demand[i]) {
      std::cerr << "ERROR: Client " << i << " demand not fully satisfied. Assigned: " 
                << total_assigned << " / " << demand[i] << std::endl;
      return false;
    }
  }
  
  std::vector<short> total_load(num_facilities, 0);
  for (int i = 0; i < num_clients; i++) {
    for (const auto& [j, fraction] : facilities_of_[i]) {
      short load = static_cast<short>(fraction * demand[i] + 0.5);
      total_load[j] += load;
    }
  }
  
  for (int j = 0; j < num_facilities; j++) {
    if (total_load[j] > capacities[j]) {
      std::cerr << "ERROR: Facility " << j << " capacity exceeded. Load: " 
                << total_load[j] << " / " << capacities[j] << std::endl;
      return false;
    }
  }
  
  std::vector<std::vector<bool>> clients_in_facility(
    num_clients,
    std::vector<bool>(num_facilities, false)
  );
  
  for (int i = 0; i < num_clients; i++) {
    for (const auto& [j, fraction] : facilities_of_[i]) {
      if (fraction > 1e-9) {
        clients_in_facility[i][j] = true;
      }
    }
  }
  
  for (int i1 = 0; i1 < num_clients; i1++) {
    for (short i2 : incompatibilities[i1]) {
      if (i2 <= i1) continue;
      
      for (int j = 0; j < num_facilities; j++) {
        if (clients_in_facility[i1][j] && clients_in_facility[i2][j]) {
          std::cerr << "ERROR: Incompatible clients " << i1 << " and " << i2 
                    << " are both assigned to facility " << j << std::endl;
          return false;
        }
      }
    }
  }
  
  return true;
}

void CFLPSolution::recalculate_costs(
  const std::vector<short>& facilities_costs,
  const std::vector<short>& supply_costs,
  const std::vector<short>& demand,
  int num_facilities
) {
  fixed_cost_ = 0;
  for (int j = 0; j < (int)open_.size(); j++) {
    if (open_[j]) fixed_cost_ += facilities_costs[j];
  }
  transport_cost_ = 0;
  int num_clients = (int)facilities_of_.size();
  for (int i = 0; i < num_clients; i++) {
    for (const auto& [j, fraction] : facilities_of_[i]) {
      transport_cost_ += supply_costs[i * num_facilities + j] * fraction * demand[i];
    }
  }
  total_cost_ = fixed_cost_ + transport_cost_;
}
