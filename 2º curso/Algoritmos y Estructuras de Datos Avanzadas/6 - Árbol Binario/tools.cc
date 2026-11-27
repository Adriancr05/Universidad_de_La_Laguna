/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Algortimos y Estructuras de Datos Avanzadas
 * Curso: 2º
 * Práctica 6: Implementación del TDA Árbol
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 29/04/2025
 * Archivo tools.cc: contiene las implementaciones de las funciones auxiliares del main.
 */


#include "tools.h"

// Imprime el manú
void print_menu() {
  std::cout << "[0] Salir" << std::endl;
  std::cout << "[1] Insertar clave" << std::endl;
  std::cout << "[2] Buscar clave" << std::endl;
  std::cout << "[3] Mostrar árbol inorden" << std::endl;
  std::cout << "¿Qué desea hacer? > ";
}

// Muestra el mensaje de ayuda
void show_help() {
  std::cout << "./binary_tree -ab <abb|avl> -init <i> [s] [f] [-trace <y|n>]" << std::endl;
  std::cout << "-ab <abb|avl>, para indicar el tipo de árbol con el que se va a trabajar" << std::endl;
  std::cout << "-init <i> [s] [f], indica la forma de introducir los datos de la secuencia." << std::endl;
  std::cout << "    i = manual." << std::endl;
  std::cout << "    i = random [s], s es el número de elementos a generar." << std::endl;
  std::cout << "    i = file [s] [f], s es el número de elementos a generar." << std::endl;
  std::cout << "                      f es nombre del fichero de entrada." << std::endl;
  std::cout << "-trace <y|n>, indica si se muestra o no la traza durante la ejecución." << std::endl;
}

// Rellena el árbol con los datos de la entrada
void fill_tree(AB<nif>*& tree, std::vector<nif> nifs, bool trace, bool avl) {
  std::cout << "\033[1mÁrbol vacío\033[0m" << std::endl;
  std::cout << "Nivel 0: [·]" << std::endl << std::endl;
  for (const nif n : nifs) {
    if (trace && avl) {
      if (tree->buscar(n)) {
        std::cerr << "Esta clave ya ha sido insertada" << std::endl << std::endl;
      } else {
        std::cout << std::endl;
        std::cout << "\033[1mInsertar: " << n << "\033[0m" << std::endl;
        tree->insertar_trace(n);
      }
    } else if (tree->insertar(n)) {
      std::cout << std::endl;
      std::cout << "\033[1mInsertar: " << n << "\033[0m" << std::endl;
      std::cout << *tree << std::endl;
    } else {
      std::cerr << "Esta clave ya ha sido insertada" << std::endl << std::endl;
    }
  }
}

// Crea el vector con los datos a introducir a partir de la entrada
std::vector<nif> read(bool init, const long size, const std::string& file) {
  std::vector<nif> nifs(size);
  if (init) {
    std::ifstream ifs(file);
    if (!ifs.is_open()) throw std::invalid_argument("Error al abrir el archivo " + file);
    for (int i = 0; i < size; i++) {
      nif tmp;
      if (ifs >> tmp) nifs[i] = tmp;
      else nifs[i] = nif();
    }
  }
  return nifs;
}

// Procesa los parámetros pasados por comando
args parse_args(int argc, char* argv[]) {
  args options;
  std::vector<std::string> args_list(argv, argv + argc);
  if (argc == 2 && args_list[1] == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc < 5 || argc > 9) {
    throw std::invalid_argument("Número de parámetros incorrecto, introduzca ./binary_tree --help para más información");
  }
  for (int i = 1; i < argc; i++) {
    if (args_list[i] == "-ab") {
      if (args_list[++i] == "abb") options.tree = 0;
      else if (args_list[i] == "avl") options.tree = 1;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -ab");
    } else if (args_list[i] == "-init") {
      if (args_list[++i] == "manual") {
        options.init = 0;
      } else if (args_list[i] == "random") {
        options.init = 0;
        try {
          options.size = std::stoul(args_list[++i]);
        } catch (...) {
          throw std::invalid_argument("Parámetro incorrecto para la opción -init random");
        }
      } else if (args_list[i] == "file") {
        options.init = 1;
        try {
          options.size = std::stoul(args_list[++i]);
        } catch (...) {
          throw std::invalid_argument("Parámetro incorrecto para la opción -init file");
        }
        options.file = args_list[++i];
      } else {
        throw std::invalid_argument("Parámetro incorrecto para la opción -init");
      }
    } else if (args_list[i] == "-trace") {
      if (args_list[++i] == "y") options.trace = true;
      else if (args_list[i] == "n") options.trace = false;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -trace");
    } else {
      throw std::invalid_argument("Parámetro desconocido: " + args_list[i]);
    }
  }
  return options;
}
