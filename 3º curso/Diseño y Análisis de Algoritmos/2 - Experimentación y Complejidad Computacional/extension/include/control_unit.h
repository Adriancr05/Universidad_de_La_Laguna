/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Unidad de Control de la Máquina RAM.
 *       Gestiona las operaciones aritméticas y la lógica de los saltos
 *       condicionales e incondicionales del simulador.
 */

#ifndef CONTROL_UNIT_H
#define CONTROL_UNIT_H

class ControlUnit {
 public:
  ControlUnit() {};
  int add(int, int) const;
  int sub(int, int) const;
  int mul(int, int) const;
  int div(int, int) const;
  bool jump() const;
  bool jzero(int) const;
  bool jgtz(int) const;
};

#endif  // CONTROL_UNIT_H
