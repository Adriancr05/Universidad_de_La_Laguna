/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Punto de entrada principal para el simulador RAM.
 *       Coordina la lectura del archivo fuente, la configuración de los
 *       periféricos (cintas) y el inicio de la ejecución de la máquina.
 */

#include "../include/tools.h"

int main(int argc, char* argv[]) {
  try {
    std::tuple<std::string, std::string, std::string> filenames = parse_args(argc, argv);
    run(filenames);
  } catch (const std::exception& e) {
    std::cerr << std::endl << e.what() << std::endl;
    return 1;
  }
  return 0;
}
