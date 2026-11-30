/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 3 - Experimentación con Divide y Vencerás
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Feb 24 2026
 */

#include "../include/tools.h"

void show_help() {
  std::cout << "./sorting_algorithms [-mode <n|d>] [-sa <ms|qs>] [-size <size>] [-out <filename>]" << std::endl
            << "-mode <n|d>, para indicar el modo del programa" << std::endl
            << "    n → Modo normal: se elige algoritmo, se ejecuta con diferentes tamaños de" << std::endl
            << "                     instancia y se muestra el tiempo que tarda en su ejecución." << std::endl
            << "    d → Modo debug: se elige algoritmo y tamaño de instancia y se muestra por" << std::endl
            << "                    pantalla tanto la instancia como la solución obtenida." << std::endl
            << "-sa <ms|qs>, para indicar el algoritmo a usar" << std::endl
            << "    ms → Merge Sort" << std::endl
            << "    qs → Quick Sort" << std::endl
            << "-size <size>, para indicar si se quiere el numero de instancias a ordenar." << std::endl
            << "-out <filename>, para indicar si se quiere la salida por fichero." << std::endl;
}

args parse_args(int argc, char* argv[]) {
  args options;
  std::vector<std::string> args_list(argv, argv + argc);
  if (argc == 2 && args_list[1] == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc > 9) {
    throw std::invalid_argument("Número de parámetros incorrecto, introduzca ./sorting_algorithms --help para más información");
  }
  
  for (int i = 1; i < argc; i++) {
    if (args_list[i] == "-mode") {
      if (i + 1 >= argc) throw std::invalid_argument("Parámetro faltante para -mode");
      if (args_list[++i] == "n") options.mode = false;
      else if (args_list[i] == "d") options.mode = true;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -mode");
    } else if (args_list[i] == "-sa") {
      if (i + 1 >= argc) throw std::invalid_argument("Parámetro faltante para -sa");
      if (args_list[++i] == "ms") options.algorithm = 1;
      else if (args_list[i] == "qs") options.algorithm = 2;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -sa");
    } else if (args_list[i] == "-size") {
      if (i + 1 >= argc) throw std::invalid_argument("Parámetro faltante para -size");
      try {
        options.size = std::stoul(args_list[++i]);
      } catch (...) {
        throw std::invalid_argument("Parámetro incorrecto para la opción -size");
      }
      if (options.size < 1) throw std::invalid_argument("El tamaño tiene que ser mayor que 1");
    } else if (args_list[i] == "-out") {
      if (i + 1 >= argc) throw std::invalid_argument("Parámetro faltante para -out");
      options.output = true;
      options.filename = args_list[++i];
    } else {
      throw std::invalid_argument("Parámetro desconocido: " + args_list[i]);
    }
  }
  
  if (options.mode) {
    if (options.algorithm == 0) throw std::invalid_argument("En el modo debug hay que elegir algoritmo");
    if (options.size == 0) throw std::invalid_argument("En el modo debug hay que elegir tamaño");
  }
  return options;
}

void execute_algorithms(const args& options) {
  if (!options.mode) {
    if (options.output) {
      std::ofstream output(options.filename);
      if (!output.is_open()) {
        throw std::invalid_argument("Error al abrir el archivo: " + options.filename);
      }
      execute_normal(options.algorithm, options.size, output);
      output.close();
    } else {
      execute_normal(options.algorithm, options.size);
    }
  } else {
    if (options.output) {
      std::ofstream output(options.filename);
      if (!output.is_open()) {
        throw std::invalid_argument("Error al abrir el archivo: " + options.filename);
      }
      execute_debug(options.algorithm, options.size, output);
      output.close();
    } else {
      execute_debug(options.algorithm, options.size, std::cout);
    }
  }
}

void execute_normal(int algorithm, size_t size, std::ostream& os) {
  if (algorithm != 0) execute_one(algorithm, size, os);
  else execute_both(size, os);
}

void execute_one(int algorithm, size_t size, std::ostream& os) {
  Algorithm* sorting_method;
  SequenceInstance* sequence;
  Solution* solution;
  Chronometer chrono;
  std::string title;
  long long time;
  std::vector<std::pair<int, std::string>> results;
  
  size_t max_size = std::max(size, static_cast<size_t>(100));
  results.reserve(max_size / 10);
  
  if (algorithm == 1) {
    sorting_method = new MergeSort();
    title = "Merge Sort";
  } else {
    sorting_method = new QuickSort();
    title = "Quick Sort";
  }
  
  try {
    for (size_t i = 10; i <= max_size; i += 10) {
      sequence = new SequenceInstance(i);
      try {
        chrono.start();
        solution = sorting_method->solve(sequence);
        chrono.stop();
        time = chrono.get_time();
        chrono.restart();
        results.push_back({static_cast<int>(i), std::to_string(time)});
        delete solution;
      } catch (const StackOverflowException&) {
        chrono.restart();
        results.push_back({static_cast<int>(i), "OVERFLOW"});
      }
      delete sequence;
    }
    print_simple_table(results, title, os);
  } catch (...) {
    delete sorting_method;
    throw;
  }
  delete sorting_method;
}

void print_simple_table(const std::vector<std::pair<int, std::string>>& data, const std::string& title, std::ostream& os) {
  if (data.empty()) {
    os << "No hay datos para mostrar." << std::endl;
    return;
  }

  int maxSizeWidth = 4;
  int maxTimeWidth = 8;
  for (const auto& [size, time] : data) {
    maxSizeWidth = std::max(maxSizeWidth, static_cast<int>(std::to_string(size).length()));
    maxTimeWidth = std::max(maxTimeWidth, static_cast<int>(time.length()));
  }
  maxSizeWidth += 2;
  maxTimeWidth += 2;
  int totalWidth = maxSizeWidth + maxTimeWidth + 3;

  os << "╔";
  for (int i = 0; i < totalWidth - 2; i++) os << "═";
  os << "╗\n" << "║" << std::setw(totalWidth - 2) << std::left << title << "║\n" << "╠";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╦";
  for (int i = 0; i < maxTimeWidth; i++) os << "═";
  os << "╣\n" << "║" << std::setw(maxSizeWidth) << std::left << "Size" << "║"
     << std::setw(maxTimeWidth) << std::left << "Time (μs) " << "║\n" << "╠";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╬";
  for (int i = 0; i < maxTimeWidth; i++) os << "═";
  os << "╣\n";

  for (const auto& [size, time] : data) {
    os << "║" << std::setw(maxSizeWidth) << std::right << size << "║"
       << std::setw(maxTimeWidth) << std::right << time << "║\n";
  }

  os << "╚";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╩";
  for (int i = 0; i < maxTimeWidth; i++) os << "═";
  os << "╝\n";
}

void execute_both(size_t size, std::ostream& os) {
  MergeSort* merge_sort = new MergeSort();
  QuickSort* quick_sort = new QuickSort();
  SequenceInstance* sequence = nullptr;
  Solution* solution1 = nullptr;
  Solution* solution2 = nullptr;
  Chronometer chrono;
  long long time1, time2;
  std::vector<std::tuple<int, std::string, std::string>> results;

  size_t max_size = std::max(size, static_cast<size_t>(100));
  results.reserve(max_size / 10);

  try {
    for (size_t i = 10; i <= max_size; i += 10) {
      sequence = new SequenceInstance(i);
      std::string stime1 = "OVERFLOW";
      std::string stime2 = "OVERFLOW";

      try {
        chrono.start();
        solution1 = merge_sort->solve(sequence);
        chrono.stop();
        time1 = chrono.get_time();
        chrono.restart();
        stime1 = std::to_string(time1);
      } catch (const StackOverflowException&) {
        chrono.restart();
      }

      try {
        chrono.start();
        solution2 = quick_sort->solve(sequence);
        chrono.stop();
        time2 = chrono.get_time();
        chrono.restart();
        stime2 = std::to_string(time2);
      } catch (const StackOverflowException&) {
        chrono.restart();
      }

      results.push_back({static_cast<int>(i), stime1, stime2});
      delete sequence;
      delete solution1;
      delete solution2;
      sequence = nullptr;
      solution1 = nullptr;
      solution2 = nullptr;
    }
    print_comparison_table(results, os);
  } catch (...) {
    delete merge_sort;
    delete quick_sort;
    throw;
  }
  delete merge_sort;
  delete quick_sort;
}

void print_comparison_table(const std::vector<std::tuple<int, std::string, std::string>>& data, std::ostream& os) {
  if (data.empty()) {
    os << "No hay datos para mostrar." << std::endl;
    return;
  }

  int maxSizeWidth = 4;
  int maxWidth = 10;
  for (const auto& [size, time1, time2] : data) {
    maxSizeWidth = std::max(maxSizeWidth, static_cast<int>(std::to_string(size).length()));
    maxWidth = std::max(maxWidth, static_cast<int>(time1.length()));
    maxWidth = std::max(maxWidth, static_cast<int>(time2.length()));
  }
  maxSizeWidth += 2;
  maxWidth += 2;

  os << "╔";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╦";
  for (int i = 0; i < maxWidth + maxWidth + 1; i++) os << "═";
  os << "╗\n" << "║" << std::setw(maxSizeWidth) << std::left << "" << "║"
     << std::setw(maxWidth + maxWidth + 1) << std::left << "Time (μs)" << " ║\n"
     << "║" << std::setw(maxSizeWidth) << std::left << "Size" << "╠";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╦";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╣\n" << "║" << std::setw(maxSizeWidth) << std::left << "" << "║"
     << std::setw(maxWidth) << std::left << "Merge Sort" << "║"
     << std::setw(maxWidth) << std::left << "Quick Sort" << "║\n" << "╠";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╬";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╬";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╣\n";

  for (const auto& [size, time1, time2] : data) {
    os << "║" << std::setw(maxSizeWidth) << std::right << size << "║"
       << std::setw(maxWidth) << std::right << time1 << "║"
       << std::setw(maxWidth) << std::right << time2 << "║\n";
  }

  os << "╚";
  for (int i = 0; i < maxSizeWidth; i++) os << "═";
  os << "╩";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╩";
  for (int i = 0; i < maxWidth; i++) os << "═";
  os << "╝\n";
}

void execute_debug(int algorithm, size_t size, std::ostream& os) {
  if (size < 1) {
    throw std::invalid_argument("El tamaño debe ser al menos 1");
  }
  
  Algorithm* sorting_method;
  if (algorithm == 1) {
    sorting_method = new MergeSort();
  } else {
    sorting_method = new QuickSort();
  }
  
  SequenceInstance* sequence = new SequenceInstance(size);
  os << "Algoritmo: " << (algorithm == 1 ? "Merge Sort" : "Quick Sort") << std::endl;
  os << "Instancia: " << *sequence << std::endl;
  
  Chronometer chrono;
  Solution* solution = nullptr;
  try {
    chrono.start();
    solution = sorting_method->solve(sequence);
    chrono.stop();
    
    os << "Solución: " << *static_cast<SequenceSolution*>(solution) << std::endl;
    os << "Tiempo: " << chrono.get_time() << " µs" << std::endl;
  } catch (...) {
    delete sorting_method;
    delete sequence;
    delete solution;
    throw;
  }
  
  delete sorting_method;
  delete sequence;
  delete solution;
}