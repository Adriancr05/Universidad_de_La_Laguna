/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Algoritmos y Estructuras de Datos
 *
 * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
 * @date Oct 21 2023
 * @brief Programa de declaración de la clase "rational_t"
 */

#pragma once

#include <iostream>
#include <cassert>
#include <cmath>

# define EPSILON 1e-6

class rational_t {
 public:  // Elementos públicos
  /**
   * @brief Constructor de la clase rational_t
   * @param Dos valores enteros para inicializar un objeto
   * @return No devuelve nada
   */
  rational_t(const int = 0, const int = 1);

  /**
   * @brief Destructor de la clase rational_t
   * @param No recibe ningún parámetro
   * @return No duvuelve nada
   */
  ~rational_t() {}

  /**
   * @brief Getter de la variable num_
   * @param No recibe ningún parámetro
   * @return valor de la variable num_
   */
  int get_num() const;

  /**
   * @brief Getter de la variable den_
   * @param No recibe ningún parámetro
   * @return valor de la variable den_
   */
  int get_den() const;

  /**
   * @brief Setter de la variable num_
   * @param Nuevo valor de la variable num_
   * @return No devuelve nada
   */
  void set_num(const int);

  /**
   * @brief Setter de la variable den_
   * @param Nuevo valor de la variable den_
   * @return No devuelve nada
   */
  void set_den(const int);

  /**
   * @brief Divide dos números enteros
   * @param Numerador y denominador enteros
   * @return Resultado decimal de la división
   */
  double value(void) const;

  /**
   * @brief Comprueba si dos números son iguales
   * @param Número a comparar y precisión
   * @return True cuando se cumpla y false cuando no
   */
  bool is_equal(const rational_t&, const double precision = EPSILON) const;

  /**
   * @brief Comprueba si un número es mayor que otro
   * @param Número a comparar y precisión
   * @return True cuando se cumpla y false cuando no
   */
  bool is_greater(const rational_t&, const double precision = EPSILON) const;

  /**
   * @brief Comprueba si un número es menor que otro
   * @param Número a comparar y precisión
   * @return True cuando se cumpla y false cuando no
   */
  bool is_less(const rational_t&, const double precision = EPSILON) const;

  /**
   * @brief Suma dos números
   * @param Número a sumar
   * @return Resultado de la suma
   */
  rational_t add(const rational_t&);

  /**
   * @brief Resta dos números
   * @param Número a restar
   * @return Resultado de la resta
   */
  rational_t substract(const rational_t&);

  /**
   * @brief Multiplica dos números
   * @param Número a multiplicar
   * @return Resultado de la multiplicación
   */
  rational_t multiply(const rational_t&);

  /**
   * @brief Divide dos números
   * @param Divisor de la división
   * @return Resultado de la división
   */
  rational_t divide(const rational_t&);

  /**
   * @brief Escribe por pantalla un número racional
   * @param Referencia al flujo de salida
   * @return No devuelve nada
   */
  void write(std::ostream& = std::cout) const;

  /**
   * @brief Lee por teclado un número racional
   * @param Referencia al flujo de entrada
   * @return No devuelve nada
   */
  void read(std::istream& = std::cin);

 private:  // Elementos privados
  int num_;
  int den_;
};
