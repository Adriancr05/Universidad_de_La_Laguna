/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Algoritmos y Estructuras de Datos
 *
 * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
 * @date Oct 21 2023
 * @brief Programa de implementación de la clase "rational_t"
 */

#include "rational_t.hpp"

/**
 * @brief Constructor de la clase rational_t
 * @param Dos valores enteros para inicializar un objeto
 * @return No devuelve nada
 */
rational_t::rational_t(const int n, const int d) {
  assert(d != 0);
  num_ = n, den_ = d;
}

/**
 * @brief Getter de la variable num_
 * @param No recibe ningún parámetro
 * @return valor de la variable num_
 */
int rational_t::get_num() const {
  return num_;
}

/**
 * @brief Getter de la variable den_
 * @param No recibe ningún parámetro
 * @return valor de la variable den_
 */
int rational_t::get_den() const {
  return den_;
}

/**
 * @brief Setter de la variable num_
 * @param Nuevo valor de la variable num_
 * @return No devuelve nada
 */
void rational_t::set_num(const int n) {
  num_ = n;
}

/**
 * @brief Setter de la variable den_
 * @param Nuevo valor de la variable den_
 * @return No devuelve nada
 */
void rational_t::set_den(const int d) {
  assert(d != 0);
  den_ = d;
}

/**
 * @brief Divide dos números enteros
 * @param Numerador y denominador enteros
 * @return Resultado decimal de la división
 */
double rational_t::value() const {
  return double(get_num()) / get_den();
}

/**
 * @brief Comprueba si dos números son iguales
 * @param Número a comparar y precisión
 * @return True cuando se cumpla y false cuando no
 */
bool rational_t::is_equal(const rational_t& r, const double precision) const {
  return fabs(value() - r.value()) < precision;
}

/**
 * @brief Comprueba si un número es mayor que otro
 * @param Número a comparar y precisión
 * @return True cuando se cumpla y false cuando no
 */
bool rational_t::is_greater(const rational_t& r, const double precision) const {
  return value() - r.value() > precision;
}

/**
 * @brief Comprueba si un número es menor que otro
 * @param Número a comparar y precisión
 * @return True cuando se cumpla y false cuando no
 */
bool rational_t::is_less(const rational_t& r, const double precision) const {
  return value() - r.value() < -precision;
}

/**
 * @brief Suma dos números
 * @param Número a sumar
 * @return Resultado de la suma
 */
rational_t rational_t::add(const rational_t& r) {
  int a = num_, b = den_, c = r.get_num(), d = r.get_den();
  return rational_t(a * d + b * c, b * d);
}

/**
 * @brief Resta dos números
 * @param Número a restar
 * @return Resultado de la resta
 */
rational_t rational_t::substract(const rational_t& r) {
  int a = num_, b = den_, c = r.get_num(), d = r.get_den();
  return rational_t(a * d - b * c, b * d);
}

/**
 * @brief Multiplica dos números
 * @param Número a multiplicar
 * @return Resultado de la multiplicación
 */
rational_t rational_t::multiply(const rational_t& r) {
  int a = num_, b = den_, c = r.get_num(), d = r.get_den();
  return rational_t(a * c, b * d);
}

/**
 * @brief Divide dos números
 * @param Divisor de la división
 * @return Resultado de la división
 */
rational_t rational_t::divide(const rational_t& r) {
  int a = num_, b = den_, c = r.get_num(), d = r.get_den();
  return rational_t(a * d, b * c);
}

/**
 * @brief Escribe por pantalla un número racional
 * @param Referencia al flujo de salida
 * @return No devuelve nada
 */
void rational_t::write(std::ostream& os) const {
  os << get_num() << "/" << get_den() << "=" << value() << std::endl;
}

/**
 * @brief Lee por teclado un número racional
 * @param Referencia al flujo de entrada
 * @return No devuelve nada
 */
void rational_t::read(std::istream& is) {
  std::cout << "Numerador? ";
  is >> num_;
  std::cout << "Denominador? ";
  is >> den_;
  assert(den_ != 0);
}
