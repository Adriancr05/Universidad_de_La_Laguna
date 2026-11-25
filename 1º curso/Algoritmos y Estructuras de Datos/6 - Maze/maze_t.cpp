// AUTOR: Adrián Castro Rodríguez
// FECHA: 30 Abr 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 6

#include "maze_t.hpp"

// constructor
maze_t::maze_t(): matrix_(), visited_(), i_start_(-1), j_start_(-1), i_end_(-1), j_end_(-1) {}

// destructor
maze_t::~maze_t() {}

// método que resuelve el laberinto invocando al método recursivo
bool maze_t::solve() {
  return solve_(i_start_, j_start_);
}

// lee el laberinto en forma de matriz desde la entrada
std::istream& maze_t::read(std::istream& is) {
  int m, n;
  is >> m >> n;
  assert(m > 0 && n > 0);
  matrix_.resize(m, n);
  visited_.resize(m, n);
  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      short s;
      is >> s;
      if (s == START_ID) {
        i_start_ = i;
        j_start_ = j;
      } else if (s == END_ID) {
        i_end_ = i;
        j_end_   = j;
      }
      matrix_(i, j) = s;
    }
  }
  assert (i_start_ != -1 && j_start_ != -1 && i_end_ != -1 && j_end_ != -1);
  return is;
}

// muestra el laberinto por pantalla
std::ostream& maze_t::write(std::ostream& os) const {
  os << matrix_.get_m() << "x" << matrix_.get_n() << std::endl;
  for (int i = 1; i <= matrix_.get_m(); i++) {
    for (int j = 1; j <= matrix_.get_n(); j++) {
      switch (matrix_(i, j)) {
        case START_ID:
          os << START_CHR;
          break;
        case END_ID:
          os << END_CHR;
          break;
        case WALL_ID:
          os << WALL_CHR;
          break;
        case PASS_ID:
          os << PASS_CHR;
          break;
        case PATH_ID:
          os << PATH_CHR;
          break;
      }
    }
    os << std::endl;
  }
  return os;
}

// método para imprimir la solución
void maze_t::print_solution() const {
  dll_node_t<pair_t<int>>* aux = solution_.get_head();
  std::cout << '(' << aux->get_data().get_val() << ", " << aux->get_data().get_inx() << ')';
  aux = aux->get_next();
  if (aux == NULL) {
    return;
  }
  while (aux != NULL) {
    std::cout << " -> (" << aux->get_data().get_val() << ", " << aux->get_data().get_inx() << ')';
    aux = aux->get_next();
  }
}


// FASE I
// comprueba que la fila i y columna j son válidas antes de pasar a ellas
bool maze_t::is_ok_(const int i, const int j) const {
  return i > 0 && i <= matrix_.get_m() && j > 0 && j <= matrix_.get_n() && matrix_(i, j) != 1 && !visited_(i, j);
}

// FASE II y FASE III
// método recursivo que resuelve el laberinto
bool maze_t::solve_(const int i, const int j) {
  if (matrix_(i, j) == END_ID) {
    return true;
  }
  visited_(i, j) = true;
  matrix_(i, j) = PATH_ID;
  solution_.push_back(new dll_node_t<pair_t<int>>{{i, j}});
  for (int k = 0; k < 4; k++) {
    if (is_ok_(i + i_d[k], j + j_d[k])) {
      if (solve_(i + i_d[k], j + j_d[k])) {
        // modificación
        if (k == W) {
          giro_izq_++;
        }
        return true;
      }
    }
  }
  visited_(i, j) = false;
  matrix_(i, j) = PASS_ID;
  solution_.pop_back();
  return false;
}

// operador de entrada sobrecargado
std::istream& operator>>(std::istream& is, maze_t& M) {
  return M.read(is);
}

// operador de salida sobrecargado
std::ostream& operator<<(std::ostream& os, const maze_t& M) {
  return M.write(os);
}
