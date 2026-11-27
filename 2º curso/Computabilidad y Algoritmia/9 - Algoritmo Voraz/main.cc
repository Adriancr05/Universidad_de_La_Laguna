#include <iostream>
#include <string>
#include <fstream>

#include "point_types.h"
#include "point_set.h"

int main(int argc, char* argv[]) {
  EMST::point_set emst;
  std::cin >> emst;
  emst.EMST();
  std::cout << std::endl << emst << std::endl;
  if (argc == 2 && std::string(argv[1]) == "-d") {
    std::ofstream output("graph.dot");
    emst.write_tree(output);
    output.close();
    std::cout << "La información del grafo se ha guardado en 'graph.dot'" << std::endl;
  }
  return 0;
}
