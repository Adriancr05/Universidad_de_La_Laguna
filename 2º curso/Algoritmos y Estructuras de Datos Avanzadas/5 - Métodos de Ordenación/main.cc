#include <cstdlib>
#include <iostream>

#include "nif.h"
#include "tools.h"
#include "Sequence.h"
#include "SortMethod.h"

bool trace = false;

int main(int argc, char* argv[]) {
  SortMethod<nif>* sort = nullptr;
  try {
    args options = parse_args(argc, argv);
    if (options.show_help) {
      show_help();
      return 0;
    }
    srand(time(0));
    staticSequence<nif> s(options.size);
    read<nif>(s, options.init, options.file);
    if (trace) std::cout << "Traza:" << std::endl;
    switch (options.ord) {
      case 1: sort = new Insertion<nif>(s); break;
      case 2: sort = new ShakeSort<nif>(s); break;
      case 3: sort = new QuickSort<nif>(s); break;
      case 4: sort = new HeapSort<nif>(s); break;
      case 5: sort = new ShellSort<nif>(s, options.alpha); break;
    }
    sort->Sort();
    std::cout << "Secuencia ordenada: " << sort->get_s() << std::endl;
    delete sort;
    return 0;
  } catch (const std::exception& exception) {
    std::cerr << exception.what() << std::endl;
    delete sort;
    return 1;
  }
}
