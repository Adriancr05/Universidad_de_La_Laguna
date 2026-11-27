#include <iostream>

#include "HashTable.h"
#include "tools.h"
#include "nif.h"

int main(int argc, char* argv[]) {
  try {
    args<nif> options = parse_args<nif>(argc, argv);
    if (options.show_help) {
      show_help();
      return 0;
    }
    Sequence<nif>* table = nullptr;
    if (options.technique) {
      table = new HashTable<nif, dynamicSequence<nif>>(options.ts, *options.fd);
    } else {
      table = new HashTable<nif, staticSequence<nif>>(options.ts, options.bs, *options.fd, *options.fe);
    }
    while (true) {
      print_menu();
      char choice;
      nif element;
      std::cin >> choice;
      switch (choice) {
        case '0':
          delete table;
          return 0;
        case '1':
          std::cout << "Elemento a introducir: ";
          std::cin >> element;
          if (table->insert(element)) {
            std::cout << "El elemento " << element << " se introdujo correctamente" << std::endl << std::endl;
          } else {
            if (table->search(element)) {
              std::cout << "La clave " << element << " ya está en la tabla" << std::endl;
            } else {
              std::cout << "La tabla está llena" << std::endl << std::endl;
            }
          }
          break;
        case '2':
          std::cout << "Elemento a buscar: ";
          std::cin >> element;
          if (table->search(element)) {
            std::cout << "Se encontró el elemento " << element << std::endl << std::endl;
          } else {
            std::cout << "No se encontró el elemento " << element << std::endl << std::endl;
          }
          break;
        default:
          std::cerr << "Introduzca 0, 1 o 2" << std::endl << std::endl;
          break;
      }
    }
  } catch (const std::exception& exception) {
    std::cerr << exception.what() << std::endl;
    return 1;
  }
}
