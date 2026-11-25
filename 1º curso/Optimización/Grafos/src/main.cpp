/**
 * Práctica 4: La clase GRAFO
 * Autor: Adrián Castro Rodríguez
 * Curso: 2023-2024
 */

#include <cstring>

#include "grafo.h"

// Como clrscr() no es portable vamos a definirla
void clrscr() {
  std::cout << "\033[2J\033[H";
}

// Como pressanykey() no es portable vamos a definirla, solo que en vez de cualquier tecla será solo la tecla Enter
void pressenter() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cin.get();
}

// Menú de opciones según sea un grafo dirigido o no dirigido
void menu (unsigned dirigido, char &opcion) {
  std::cout << "Optimiza!cion en Grafos, 2023-2024 Adrián Castro Rodríguez" << std::endl;
  std::cout << "c. [c]argar grafo desde fichero" << std::endl;
  if (dirigido == 0) {    //Grafo no dirigido
    //Aquí se añaden más opciones al menú del grafo no dirigido
    std::cout << "i. Mostrar [i]nformacion basica del grafo" << std::endl;
    std::cout << "a. Mostrar la lista de [a]dyacencia del grafo" << std::endl;
    std::cout << "y. Mostrar la matriz de ad[y]acencia del grafo" << std::endl;
    std::cout << "m. Realizar un recorrido en a[m]plitud del grafo desde un nodo" << std::endl;
    std::cout << "r. Realizar un recorrido en p[r]ofundidad del grafo desde un nodo" << std::endl;
    std::cout << "k. Mostrar árbol generador mínimo coste, [k]ruskal" << std::endl;
  } else {                // Grafo dirigido
    //Aquí se añaden más opciones al menú del grafo dirigido
    std::cout << "i. Mostrar [i]nformacion basica del grafo" << std::endl;
    std::cout << "s. Mostrar la lista de [s]ucesores del grafo" << std::endl;
    std::cout << "p. Mostrar la lista de [p]redecesores del grafo" << std::endl;
    std::cout << "y. Mostrar la matriz de ad[y]acencia del grafo" << std::endl;
    std::cout << "m. Realizar un recorrido en a[m]plitud del grafo desde un nodo por sucesores" << std::endl;
    std::cout << "r. Realizar un recorrido en p[r]ofundidad del grafo desde un nodo por sucesores" << std::endl;
    std::cout << "b. Caminos mínimos: algoritmo de [B]ellamn-Ford-Moore, modificación PDM" << std::endl;
  }
  std::cout << "q. Finalizar el programa" << std::endl;
  std::cout << "Introduce la letra de la accion a ejecutar  > ";
  std::cin >> opcion;
}

// El principal es simplemente un gestor de menú, diferenciando acciones para
// dirigido y para no dirigido, y un menú inicial si no hay un grafo cargado
int main(int argc, char* argv[]) {
  int error_apertura;
  char nombrefichero[85], opcion;
  clrscr();
  // Si tenemos el nombre del primer fichero por argumento, es una
  // excepción, y lo intentamos cargar, si no, lo pedimos desde teclado
  if (argc > 1) {
    std::cout << "Cargando datos desde el fichero dado como argumento" << std::endl;
    strcpy(nombrefichero, argv[1]);
  } else {
    std::cout << "Introduce el nombre completo del fichero de datos" << std::endl;
    std::cin >> nombrefichero;
  }
  GRAFO G(nombrefichero, error_apertura);
  if (error_apertura == 1) {
    std::cout << "Error en la apertura del fichero desde argumento: revisa nombre y formato" << std::endl;
    pressenter();
    clrscr();
  } else {
    std::cout<< "Grafo cargado desde el fichero " << nombrefichero << std::endl;
    pressenter();
    clrscr();
    while (opcion != 'q') {
      menu(G.Es_dirigido(), opcion);
      switch (opcion) {
        case 'c' :
          clrscr();
	        std::cout << "Introduce el nombre completo del fichero de datos" << std::endl;
          std::cin >> nombrefichero;
          G.actualizar(nombrefichero, error_apertura);
          if (error_apertura == 1) {
            std::cout << "Error en la apertura del fichero: revisa nombre";
            std::cout << "y formato : puedes volver a intentarlo" << std::endl;
          }
          else {
              std::cout << "Fichero cargado correctamente desde " << nombrefichero << std::endl;
          }
          pressenter();
          clrscr();
          break;
        case 'i' :
          clrscr();
          std::cout << "Grafo cargado desde " << nombrefichero << std::endl;
          G.Info_Grafo();
          pressenter();
          clrscr();
          break;
        case 'a':
          clrscr();
          G.Mostrar_Listas(0);
          pressenter();
          clrscr();
          break;
        case 's':
          clrscr();
          G.Mostrar_Listas(1);
          pressenter();
          clrscr();
          break;
        case 'p':
          clrscr();
          G.Mostrar_Listas(-1);
          pressenter();
          clrscr();
          break;
        case 'y':
          clrscr();
          G.Mostrar_Matriz();
          pressenter();
          clrscr();
          break;
        case 'm':
          clrscr();
          G.RecorridoAmplitud();
          pressenter();
          clrscr();
          break;
        case 'r':
          clrscr();
          G.RecorridoProfundidad();
          pressenter();
          clrscr();
          break;
        case 'k':
          clrscr();
          G.Kruskal();
          pressenter();
          clrscr();
          break;
        case 'b':
          clrscr();
          G.PDM();
          pressenter();
          clrscr();
          break;
      }
    }
  }
  std::cout << "Fin del programa" << std::endl;
	return 0;
}
