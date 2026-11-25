#include <iostream>
#include <cstdlib>

#include "date.h"

void PrintProgramPurpose() {
  std::cout << "Este programa permite introducir y modificar fechas. Para"
            << " realizar una acción introduzca el número correspondiente:"
            << std::endl;
}

void PrintMenu() {
  std::cout  << "1. Mostrar fecha." << std::endl << "2. Introducir fecha."
             << std::endl << "3. Modificar fecha." << std::endl << "4. Salir"
             << " del programa" << std::endl;
}

int main() {
  PrintProgramPurpose();
  PrintMenu();
  Date date {};
  while (true) {
    int selection;
    std::cin >> selection;
    switch (selection) {
      case 1:
        std::cout << date << std::endl;
        break;
      case 2: case 3:
        std::cout << "Introduce día, mes y año respectivamente: " << std::endl;
        int day, month, year;
        std::cin >> day >> month >> year;
        date.ChangeDate(day, month, year);
        break;
      case 4:
        exit(0);
      default:
        std::cout << "El número introducido no es válido" << std::endl;
    }
    std::cout << "¿Que más desea hacer?" << std::endl;
    PrintMenu();
  }
}
