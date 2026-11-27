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
 * Archivo main.cc: contiene el main del programa.
 */

#include "AVL.h"
#include "nif.h"
#include "tools.h"

int main(int argc, char* argv[]) {
  args options;
  std::vector<nif> nifs;
  try {
    options = parse_args(argc, argv);
    if (options.show_help) {
      show_help();
      return 0;
    }
    nifs = read(options.init, options.size, options.file);
  } catch (const std::exception& exception) {
    std::cerr << exception.what() << std::endl;
    return 1;
  }
  srand(time(0));
  AB<nif>* tree = nullptr;
  if (options.tree) tree = new AVL<nif>();
  else tree = new ABB<nif>();
  fill_tree(tree, nifs, options.trace, options.tree);
  bool quit = false;
  while (!quit) {
    print_menu();
    short selection;
    std::cin >> selection;
    switch (selection) {
      case 0:
        quit = true;
        break;
      case 1: {
        std::cout << "Clave a insertar > ";
        nif k;
        std::cin >> k;
        if (options.trace && options.tree) {
          if (tree->buscar(k)) {
            std::cerr << "Esta clave ya ha sido insertada" << std::endl << std::endl;
          } else {
            std::cout << std::endl;
            std::cout << "\033[1mInsertar: " << k << "\033[0m" << std::endl;
            tree->insertar_trace(k);
          }
        } else if (tree->insertar(k)) {
          std::cout << std::endl;
          std::cout << "\033[1mInsertar: " << k << "\033[0m" << std::endl;
          std::cout << *tree << std::endl;
        } else {
          std::cerr << "Esta clave ya ha sido insertada" << std::endl << std::endl;
        }
        break;
      }
      case 2: {
        std::cout << "Clave a buscar > ";
        nif k;
        std::cin >> k;
        std::cout << (tree->buscar(k) ? "Clave encontrada" : "Clave no encontrada") << std::endl << std::endl;
        break;
      }
      case 3:
        tree->inorden();
        break;
      default:
        std::cerr << "Por favor introduzca un número del cero al tres" << std::endl << std::endl;
        break;
    }
  }
  return 0;
}
