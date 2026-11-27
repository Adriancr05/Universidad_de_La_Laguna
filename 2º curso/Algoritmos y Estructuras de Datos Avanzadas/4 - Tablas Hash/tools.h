#include <iostream>
#include <string>
#include <stdexcept>

template <class Key>
struct args {
  bool technique;
  bool show_help = false;
  unsigned ts = 0;
  unsigned bs = 0;
  DispersionFunction<Key>* fd;
  ExplorationFunction<Key>* fe;
};

void print_menu() {
  std::cout << "0 - Salir del programa" << std::endl;
  std::cout << "1 - Insertar elemento" << std::endl;
  std::cout << "2 - Buscar elemento" << std::endl;
  std::cout << "Introduzca su elección: ";
}

void show_help() {
  std::cout << "./hash_table -hash <open|close> -ts <s> -fd <f> [-bs <b>] [-fe <f>]" << std::endl;
  std::cout << "-hash <open|close>, indica la técnica de dispersión a utilizar." << std::endl;
  std::cout << "-ts <s>, s es el tamaño de la tabla." << std::endl;
  std::cout << "-bs <s>, s es el tamaño del bloque. Sólo para dispersión cerrada." << std::endl;
  std::cout << "-fd <f>, f es el código que identifica a una función de dispersión." << std::endl;
  std::cout << "    1 - Módulo." << std::endl;
  std::cout << "    2 - Basada en la suma." << std::endl;
  std::cout << "    3 - Pseudoaleatoria." << std::endl;
  std::cout << "-fe <f>, f es el código que identifica a una función de exploración. Sólo para dispersión cerrada." << std::endl;
  std::cout << "    1     - Exploración lineal." << std::endl;
  std::cout << "    2     - Exploración cuadrática." << std::endl;
  std::cout << "    3 <f> - Doble dispersión, f es el código que identifica a una función de dispersión." << std::endl;
  std::cout << "    4     - Redispersión." << std::endl;
}

template <class Key>
args<Key> parse_args(int argc, char* argv[]) {
  args<Key> options;
  std::vector<std::string> args_list(argv, argv + argc);
  if (argc == 2 && args_list[1] == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc < 7 || argc > 12) {
    throw std::invalid_argument("Número de parámetros incorrecto, introduzca ./hash_table --help para más información");
  }
  for (int i = 1; i < argc; i++) {
    if (args_list[i] == "-hash") {
      if (args_list[++i] == "close") options.technique = false;
      else if (args_list[i] == "open") options.technique = true;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -hash");
    } else if (args_list[i] == "-ts") {
      options.ts = std::stoul(args_list[++i]);
    } else if (args_list[i] == "-bs") {
      options.bs = std::stoul(args_list[++i]);
    } else if (args_list[i] == "-fd") {
      switch (args_list[++i][0]) {
        case '1': options.fd = new Module<Key>(options.ts); break;
        case '2': options.fd = new SumBased<Key>(options.ts); break;
        case '3': options.fd = new Pseudorandom<Key>(options.ts); break;
        default: throw std::invalid_argument("Parámetro incorrecto para la opción -fd");
      }
    } else if (args_list[i] == "-fe") {
      switch (args_list[++i][0]) {
        case '1': options.fe = new LinearExploration<Key>(); break;
        case '2': options.fe = new QuadraticExploration<Key>(); break;
        case '3': {
          DispersionFunction<Key>* double_hash_fd = nullptr;
          switch (args_list[++i][0]) {
            case '1': double_hash_fd = new Module<Key>(options.ts); break;
            case '2': double_hash_fd = new SumBased<Key>(options.ts); break;
            case '3': double_hash_fd = new Pseudorandom<Key>(options.ts); break;
            default: throw std::invalid_argument("Parámetro incorrecto para la opción -fe 3");
          }
          options.fe = new DoubleHashing<Key>(*double_hash_fd);
          break;
        }
        case '4': options.fe = new Rehashing<Key>(); break;
        default: throw std::invalid_argument("Parámetro incorrecto para la opción -fe");
      }
    } else {
      throw std::invalid_argument("Parámetro desconocido: " + args_list[i]);
    }
  }
  return options;
}
