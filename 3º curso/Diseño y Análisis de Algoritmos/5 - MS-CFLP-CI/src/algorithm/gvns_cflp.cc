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

#include "../../include/algorithm/gvns_cflp.h"

// Constructor
GVNS_CFLP::GVNS_CFLP(int k_max, int iterations)
  : k_max_(k_max), iterations_(iterations) {}

// Runs the GVNS loop.
Solution* GVNS_CFLP::solve(const Instance* instance) const {
  const CFLPInstance* inst = dynamic_cast<const CFLPInstance*>(instance);
  CFLPSolution* best = dynamic_cast<CFLPSolution*>(GRASP_CFLP().constructive_fase(inst));
  best = LocalSearch::rvnd(best, inst);
  for (int i = 0; i < iterations_; i++) {
    int k = 1;
    while (k <= k_max_) {
      CFLPSolution* perturbed = shaking(best, inst, k);
      // CFLPSolution* improved = LocalSearch::vnd(perturbed, inst);
      // CFLPSolution* improved = LocalSearch::rvnd(perturbed, inst);
      CFLPSolution* improved = vnd_rl(perturbed, inst);
      if (improved->is_better(best)) {
        if (improved != perturbed) delete perturbed;
        delete best;
        best = improved;
        k = 1;
      } else {
        if (improved != perturbed) delete improved;
        delete perturbed;
        k++;
      }
    }
  }
  return best;
}

// Applies k random feasible demand transfers.
CFLPSolution* GVNS_CFLP::shaking(const CFLPSolution* solution, const CFLPInstance* instance, int k) const {
  CFLPSolution* perturbed = new CFLPSolution(
    solution->get_fixed_cost(),
    solution->get_transport_cost(),
    solution->get_total_cost(),
    solution->get_open(),
    solution->get_residual_capacities(),
    solution->get_facilities_of(),
    solution->get_clients_of(),
    solution->get_incomp_count()
  );
  
  bool success = false;
  for (int i = 0; i < k; i++) {
    if (shift(perturbed, instance)) {
      success = true;
    } else {
      break;
    }
  }
  
  if (!success && k > 0) {
    delete perturbed;
    return new CFLPSolution(
      solution->get_fixed_cost(),
      solution->get_transport_cost(),
      solution->get_total_cost(),
      solution->get_open(),
      solution->get_residual_capacities(),
      solution->get_facilities_of(),
      solution->get_clients_of(),
      solution->get_incomp_count()
    );
  }
  
  return perturbed;
}

// VND improvement phase with Reinforcement Learning.
CFLPSolution* GVNS_CFLP::vnd_rl(CFLPSolution* solution, const CFLPInstance* instance) const {
  constexpr double alpha = 0.2;
  constexpr double epsilon = 0.1;

  static thread_local std::mt19937 rng(std::random_device{}());
  std::uniform_real_distribution<double> epsilon_dist(0.0, 1.0);

  std::vector<int> pending = { 0, 1, 2, 3 };
  std::array<double, num_operators> q_values = { 0.5, 0.5, 0.5, 0.5 };
  const std::array<CFLPSolution* (*)(CFLPSolution*, const CFLPInstance*), num_operators> operators = {
    LocalSearch::shift,
    LocalSearch::swap_clients,
    LocalSearch::swap_facilities,
    LocalSearch::incompatibility_elimination
  };

  while (!pending.empty()) {
    if (epsilon_dist(rng) < epsilon) {
      std::shuffle(pending.begin(), pending.end(), rng);
    } else {
      std::sort(pending.begin(), pending.end(),
      [&](int a, int b) { return q_values[a] > q_values[b]; });
    }

    int reward;
    int op_idx = pending.front();
    int cost_before = solution->get_total_cost();
    CFLPSolution* new_solution = operators[op_idx](solution, instance);

    if (new_solution->get_total_cost() < cost_before) {
      if (new_solution != solution) delete solution;
      solution = new_solution;
      pending = { 0, 1, 2, 3 };
      reward = 1;
    } else {
      if (new_solution != solution) delete new_solution;
      pending.erase(pending.begin());
      reward = 0;
    }

    q_values[op_idx] = q_values[op_idx] + alpha * (reward - q_values[op_idx]);
  }

  return solution;
}

// Applies a random feasible demand transfer of any client from one open facility to another.
bool shift(CFLPSolution*& solution, const CFLPInstance* instance) {
  static thread_local std::mt19937 gen(std::random_device{}());

  const int num_facilities = instance->get_num_facilities();
  const int num_clients = instance->get_num_clients();
  const std::vector<short>& supply_costs = instance->get_supply_costs();
  const std::vector<short>& facilities_costs = instance->get_facilities_costs();
  const std::vector<short>& demand = instance->get_clients_demand();
  const std::vector<std::vector<short>>& incompatibilities = instance->get_incompatibilities();

  std::vector<std::vector<std::pair<short, double>>>& facilities_of = solution->get_facilities_of();
  std::vector<std::vector<std::pair<short, double>>>& clients_of = solution->get_clients_of();
  std::vector<short>& residual_capacities = solution->get_residual_capacities();
  std::vector<bool>& open = solution->get_open();
  std::vector<std::vector<short>>& incomp_count = solution->get_incomp_count();

  // Iterate clients in random order
  std::vector<int> clients(num_clients);
  std::iota(clients.begin(), clients.end(), 0);
  std::shuffle(clients.begin(), clients.end(), gen);

  // Iterate destination facilities in random order
  std::vector<int> dest_facs(num_facilities);
  std::iota(dest_facs.begin(), dest_facs.end(), 0);
  std::shuffle(dest_facs.begin(), dest_facs.end(), gen);

  // Scan the neighbourhood: first feasible move in random order.
  int move_i  = -1;
  int move_j1 = -1;
  int move_j2 = -1;
  short move_units = 0;   // integer amount to transfer

  for (int i : clients) {
    if (move_i != -1) break;
    for (int fi = 0; fi < (int)facilities_of[i].size(); fi++) {
      if (move_i != -1) break;
      short  j1 = facilities_of[i][fi].first;
      double frac1 = facilities_of[i][fi].second;
      
      if (frac1 < 1e-9) continue;

      // Calculate the integer number of units client i has in j1
      short units_in_j1 = static_cast<short>(frac1 * demand[i] + 0.5);
      if (units_in_j1 <= 0) continue;

      for (int j2 : dest_facs) {
        if (!open[j2] || j2 == j1) continue;
        if (incomp_count[i][j2] > 0) continue;
        if (residual_capacities[j2] <= 0) continue;
        
        // Maximum amount that can be transferred (integer number of units)
        short transfer_units = std::min(units_in_j1, residual_capacities[j2]);
        if (transfer_units < 1) continue;  // at least 1 unit
        
        // First feasible move (without checking improvement)
        move_i = i;
        move_j1 = j1;
        move_j2 = j2;
        move_units = transfer_units;
        break;
      }
    }
  }

  // No feasible move found.
  if (move_i == -1) return false;

  // Apply the move using the exact number of units
  double move_frac = static_cast<double>(move_units) / demand[move_i];

  // Update the fraction in j1 (facilities_of[move_i])
  bool j1_removed = false;
  for (auto it = facilities_of[move_i].begin(); it != facilities_of[move_i].end(); ++it) {
    if (it->first == move_j1) {
      it->second -= move_frac;
      if (it->second < 1e-9) {
        facilities_of[move_i].erase(it);
        j1_removed = true;
      }
      break;
    }
  }

  // Update or add the fraction in j2
  bool j2_already_present = false;
  for (auto& [j, frac] : facilities_of[move_i]) {
    if (j == move_j2) { 
      frac += move_frac; 
      j2_already_present = true; 
      break; 
    }
  }
  if (!j2_already_present) {
    facilities_of[move_i].push_back({ (short)move_j2, move_frac });
  }

  // Reflect the change in clients_of[j1]
  bool client_removed_from_j1 = false;
  for (auto it = clients_of[move_j1].begin(); it != clients_of[move_j1].end(); ++it) {
    if (it->first == move_i) {
      it->second -= move_frac;
      if (it->second < 1e-9) {
        clients_of[move_j1].erase(it);
        client_removed_from_j1 = true;
      }
      break;
    }
  }

  // Reflect the change in clients_of[j2]
  bool client_added_to_j2 = false;
  for (auto& [c, frac] : clients_of[move_j2]) {
    if (c == move_i) { 
      frac += move_frac; 
      client_added_to_j2 = true; 
      break; 
    }
  }
  if (!client_added_to_j2) {
    clients_of[move_j2].push_back({ (short)move_i, move_frac });
  }

  // Update residual capacities (integer units)
  residual_capacities[move_j1] += move_units;
  residual_capacities[move_j2] -= move_units;

  // Update incompatibility counters
  if (j1_removed || client_removed_from_j1) {
    for (short incompat : incompatibilities[move_i]) {
      if (incomp_count[incompat][move_j1] > 0) {
        incomp_count[incompat][move_j1]--;
      }
    }
  }

  if (!j2_already_present) {
    for (short incompat : incompatibilities[move_i]) {
      incomp_count[incompat][move_j2]++;
    }
  }

  solution->recalculate_costs(facilities_costs, supply_costs, demand, num_facilities);
  return true;
}
