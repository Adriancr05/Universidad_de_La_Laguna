#include <iostream>
#include <string>
#include <fstream>

#include "point_set.h"

int main(int argc, char* argv[]) {
  CyA::point_set hull;
  std::cin >> hull;
  hull.quickHull();
  std::cout << std::endl << hull;
  if (argc == 2 && std::string(argv[1]) == "-d") {
    std::ofstream output("graph.dot");
    hull.write_hull(output);
    output.close();
    std::cout << std::endl << "La información del grafo se ha guardado en 'graph.dot'" << std::endl;
  }
  return 0;
}
