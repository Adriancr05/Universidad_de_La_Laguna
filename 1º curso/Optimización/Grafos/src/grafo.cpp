/**
 * Práctica 4: La clase GRAFO
 * Autor: Adrián Castro Rodríguez
 * Curso: 2023-2024
 */

#include "grafo.h"

GRAFO::GRAFO(char nombrefichero[85], int &errorapertura) {
	build (nombrefichero, errorapertura);
}

GRAFO::~GRAFO() {
	destroy();
}

void GRAFO::build (char nombrefichero[85], int &errorapertura) {
	ElementoLista dummy;
	std::ifstream textfile;
	textfile.open(nombrefichero);
	if (textfile.is_open()) {
		unsigned i, j, k;
		// leemos por conversion implícita el numero de nodos, arcos y el atributo dirigido
		textfile >> (unsigned &) n >> (unsigned &) m >> (unsigned &) dirigido;
		// los nodos internamente se numeran desde 0 a n-1
		// creamos las n listas de sucesores
		LS.resize(n);
    // leemos los m arcos
		for (k = 0; k < m; k++) {
			// damos los valores a dummy.j y dummy.c
			textfile >> (unsigned &) i  >> (unsigned &) j >> (int &) dummy.c;
			dummy.j = j - 1;
			// situamos en la posición del nodo i a dummy mediante push_back
			LS[i - 1].push_back(dummy);
			// hacemos un segundo push_back si es no dirigido y no es un lazo
			if (!Es_dirigido()) {
				if (i != j) {
					dummy.j = i - 1;
					LS[i - 1].push_back(dummy);
				}
			// construimos LP si es dirigido
			} else {
				// creamos las n listas de predecesores
				LP.resize(n);
				// damos valor a dummy.j
				dummy.j = i - 1;
				// situamos en la posición del nodo j a dummy mediante push_back
				LP[j - 1].push_back(dummy);
			}
			// creamos la matriz de adyacencia y costes
			A.resize(n, LA_nodo(n, {0, inf}));
			for (int i = 0; i < n; i++) {
				for (int j = 0; j < n; j++) {
					for (int k = 0; k < LS[i].size(); k++) {
						if (LS[i][k].j == j) {
							A[i][j].j = 1;
							A[i][j].c = LS[i][k].c;
						}
					}
					if (i == j) {
						A[i][j].c = 0;
					}
				}
			}
			errorapertura = 0;
		}
	// devolvemos el valor de errorapertura
	} else {
		errorapertura = 1;
	}
}

void GRAFO::destroy() {
	for (unsigned i = 0; i < n; i++) {
		LS[i].clear();
		A[i].clear();
		if (dirigido == 1) {
    	LP[i].clear();
    }
	}
	LS.clear();
	LP.clear();
	A.clear();
}

void GRAFO::actualizar(char nombrefichero[85], int& errorapertura) {
  // limpiamos la memoria dinamica asumida en la carga previa, como el destructor
  destroy();
  // Leemos del fichero y actualizamos G con nuevas LS y, en su caso, LP
  build(nombrefichero, errorapertura);
}

unsigned GRAFO::Es_dirigido() {
	return dirigido;
}

void GRAFO::Info_Grafo() {
	std::cout << "Número de nodos (orden): " << n << std::endl;
	if (Es_dirigido()) {
		std::cout << "Número de arcos: " << m << std::endl;
		std::cout << "Tipo: grafo dirigido." << std::endl;
	} else {
		std::cout << "Número de aristas: " << m << std::endl;
		std::cout << "Tipo: grafo no dirigido." << std::endl;
	}
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

void Mostrar_Lista(std::vector<LA_nodo> L) {
	for (int i = 0; i < L.size(); i++) {
		if (L[i].empty()) {
			std::cout << '[' << i + 1 << ']';
		} else {
			std::cout << '[' << i + 1 << "] : " << L[i][0].j + 1 << '(' << L[i][0].c << ')';
			for (int j = 1; j < L[i].size(); j++) {
				std::cout << ", " << L[i][j].j + 1 << '(' << L[i][j].c << ')';
			}
		}
		std::cout << std::endl;
	}
}

void GRAFO::Mostrar_Listas(int l) {
	if (l == -1) {
		std::cout << "Lista de predecesores:" << std::endl;
		Mostrar_Lista(LP);
	} else if (l == 0) {
		std::cout << "Lista de adyacencia:" << std::endl;
		Mostrar_Lista(LS);
	} else {
		std::cout << "Lista de sucesores:" << std::endl;
		Mostrar_Lista(LS);
	}
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

// Muestra la matriz de adyacencia, tanto los nodos adyacentes como sus costes
void GRAFO::Mostrar_Matriz() {
	std::cout << "Matriz de adyacencia:" << std::endl;
	std::cout << std::endl << std::endl << "\t";
	for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << A[i][j].j << "\t";
    }
    std::cout << std::endl << "\t";
  }
	std::cout << std::endl << std::endl;
	std::cout << "Matriz de costes:" << std::endl;
	std::cout << std::endl << std::endl << "\t";
	for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
			if (A[i][j].c == inf) {
				std::cout << "\u221E" << "\t";
			} else {
				std::cout << A[i][j].c << "\t";
			}
    }
    std::cout << std::endl << "\t";
  }
	std::cout << std::endl << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

// Recorrido en profundidad recursivo con recorridos enum y postnum
void GRAFO::dfs_num(unsigned i, std::vector<LA_nodo>  L, std::vector<bool>& visitado, std::vector<unsigned>& prenum,
	                  unsigned& prenum_ind, std::vector<unsigned>& postnum, unsigned& postnum_ind) {
	visitado[i] = true;
  prenum[prenum_ind++] = i + 1;        //asignamos el orden de visita prenum que corresponde el nodo i
  for (unsigned j = 0; j < L[i].size(); j++) {
  	if (!visitado[L[i][j].j]) {
    	dfs_num(L[i][j].j, L, visitado, prenum, prenum_ind, postnum, postnum_ind);
    }
	}
	postnum[postnum_ind++] = i + 1;      //asignamos el orden de visita posnum que corresponde al nodo i
}

// Recorrido en profundidad desde un nodo inicial
void GRAFO::RecorridoProfundidad() {
	// creación e inicialización de variables y vectores
	unsigned i = 0, prenum_ind = 0, postnum_ind = 0;
	std::vector<unsigned> prenum(n, 0), postnum(n, 0);
	std::vector<bool> visitado(n, false);
	// solicitud al usuario del nodo inicial del recorrido en profundidad
	std::cout << "Vamos a construir un recorrido en profundidad" << std::endl;
	std::cout << "Elija nodo de partida? [1-" << n << "]: ";
	std::cin >> i;
	dfs_num(i - 1, LS, visitado, prenum, prenum_ind, postnum, postnum_ind);
	// mostrar en pantalla el preorden
	std::cout << "Orden de visita de los nodos en preorden" << std::endl;
	std::cout << " [" << prenum[0] << "] ";
	for (int j = 1; j < prenum.size(); j++) {
		if (prenum[j] == 0) {
			break;
		}
		std::cout << "-> [" << prenum[j] << "] ";
	}
	std::cout << std::endl;
	// mostrar en pantalla el postorden
	std::cout << "Orden de visita de los nodos en postorden" << std::endl;
	std::cout << " [" << postnum[0] << "] ";
	for (int j = 1; j < postnum.size(); j++) {
		if (postnum[j] == 0) {
			break;
		}
		std::cout << "-> [" << postnum[j] << "] ";
	}
	std::cout << std::endl;
	// fin de la función
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

// Recorrido en amplitud con la construcción de pred y d: usamos la cola
void GRAFO::bfs_num(unsigned i, std::vector<LA_nodo>  L, std::vector<unsigned>& pred, std::vector<unsigned>& d) {
  std::vector<bool> visitado(n, false);    // creamos e inicializamos el vector visitado
  visitado[i] = true;
  pred.resize(n, 0);                       // inicializamos pred
  d.resize(n, 0);                          // inicializamos d
  pred[i] = i;
  d[i] = 0;
  std::queue<unsigned> cola;               // creamos e inicializamos la cola
  cola.push(i);                            // iniciamos el recorrido desde el nodo i + 1
	// al menos entra una vez al visitar el nodo i + 1 y continúa hasta que la cola se vacíe
	while (!cola.empty()) {
		unsigned k = cola.front();             // cogemos el nodo k + 1 de la cola
    cola.pop();                            // lo sacamos de la cola
    // hacemos el recorrido sobre L desde el nodo k + 1
    for (unsigned j = 0; j < L[k].size(); j++) {
      // Recorremos todos los nodos u adyacentes al nodo k + 1
			if (!visitado[L[k][j].j]) {          // si el nodo u no está visitado
				visitado[L[k][j].j] = true;        // lo visitamos
				cola.push(L[k][j].j);              // lo metemos en la cola
				pred[L[k][j].j] = k + 1;           // le asignamos el predecesor
				d[L[k][j].j] = d[k] + 1;           // le calculamos su etiqueta distancia
			}
    }
  }
}

// Calcula el valor máximo en un vector
unsigned max(std::vector<unsigned> v) {
	unsigned max = v[0];
	for (int i = 1; i < v.size(); i++) {
		if (v[i] > max) {
			max = v[i];
		}
	}
	return max;
}

// Recorrido en amplitud desde un nodo inicial
void GRAFO::RecorridoAmplitud() {
	// creación e inicialización de variables y vectores
	unsigned i = 0;
	std::vector<unsigned> pred, d;
	// solicitud al usuario del nodo inicial del recorrido en amplitud
	std::cout << "Vamos a construir un recorrido en profundidad" << std::endl;
	std::cout << "Elije nodo de partida? [1-" << n << "]: ";
	std::cin >> i;
	std::cout << "Nodo inicial: " << i << std::endl << std::endl;
	bfs_num(i - 1, LS, pred, d);
	// mostrar en pantalla la etiqueta distancia
	std::cout << "Nodos según la distancia al nodo inicial en número de aristas" << std::endl;
	std::cout << "Distancia 0 aristas : " << i << std::endl;
	for (int j = 1; j <= max(d); j++) {
		std::cout << "Distancia " << j << " aristas ";
		for (int k = 0; k < d.size(); k++) {
			if (d[k] == j) {
				std::cout << ": " << k + 1 << ' ';
			}
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	// mostrar en pantalla los predecesores
	std::cout << "Ramas de conexión en el recorrido" << std::endl;
	for (int j = 1; j <= max(d); j++) {
		for (int k = 0; k < d.size(); k++) {
			if (d[k] == j) {
				std::vector<unsigned> v;
				unsigned aux = k + 1;
				while (aux != i) {
					v.push_back(aux);
					aux = pred[aux - 1];
				}
				std::cout << i << ' ';
				for (int l = v.size() - 1; l >= 0; l--) {
					std::cout << "- " << v[l] << ' ';
				}
				std::cout << std::endl;
			}
		}
	}
	// fin de la función
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

void GRAFO::Kruskal() {
	// cargamos todas las aristas de la lista de adyacencia
	std::vector<AristaPesada> Aristas(m), MST;
	unsigned k = 0;
	for (unsigned i = 0; i < n; i++) {
		for (unsigned j = 0; j < LS[i].size(); j++) {
			if (i < LS[i][j].j) {
				Aristas[k].extremo1 = i;
				Aristas[k].extremo2 = LS[i][j].j;
				Aristas[k++].peso = LS[i][j].c;
			}
		}
	}
	// inicializamos la posición de la arista de menor coste, el contador de aristas y el coste del MST respectivamente
	unsigned head = 0, cont = 1;
	int pesoMST = 0;
	// inicializamos el registro de componentes conexas: cada nodo está en su componente conexa
	std::vector<unsigned> Raiz(n);
	for (unsigned i = 0; i < n; i++) {
		Raiz[i] = i;
	}
	// bucle principal del algoritmo de Kruskal
	while (head < m && cont < n) {
		// buscamos el coste mínimo
		for (int i = head + 1; i < m; i++) {
			if (Aristas[i].peso < Aristas[head].peso) {
				std::swap(Aristas[head], Aristas[i]);
			}
		}
		// si las etiquetas de los nodos no coinciden
		if (Raiz[Aristas[head].extremo1] != Raiz[Aristas[head].extremo2]) {
			// añadimos la arista al vector MST
			MST.push_back(Aristas[head]);
			// unificamos las etiquetas de los nodos
			unsigned kill = Raiz[Aristas[head].extremo1];
			for (int i = 0; i < n; i++) {
        if (Raiz[i] == kill) {
          Raiz[i] = Raiz[Aristas[head].extremo2];
        }
      }
			// actualizamos el peso del MST y el contador de aristas
			pesoMST += Aristas[head].peso;
			cont++;
		}
		// pasamos a la siguiente arista
		head++;
	}
	// comprobamos si el grafo es conexo
	if (MST.size() == n - 1) {
		// si el grafo es conexo mostramos las aristas incorporadas al MST
		for (int i = 0; i < MST.size(); i++) {
			std::cout << "Arista número " << i + 1 << " incorporada (" << MST[i].extremo1 + 1 << ", ";
			std::cout << MST[i].extremo2 + 1 << "), con peso " << MST[i].peso << std::endl;
		}
		std::cout << "El peso del árbol generador de mínimo coste es " << pesoMST << std::endl;
	} else {
		// si el grafo no es conexo entonces no tiene Mostrar_Lista
		std::cout << "El grafo no es conexo, por lo que no tiene árbol generador de mínimo coste" << std::endl;
	}
	// fin de la función
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}

// método para imprimir por pantalla el camino mínimo entre dos nodos
void MostrarCamino(unsigned s, unsigned i, std::vector<unsigned> pred) {
	if (i != s) {
		MostrarCamino(s, pred[i] - 1, pred);
		std::cout << " -> " << i + 1;
	} else {
		std::cout << s + 1;
	}
}

// método que comprueba si existen ciclos negativos en un grafo
bool GRAFO::HayCicloNegativo() {
  // inicializamos la distancia desde el nodo origen a todos los demás a infinito
  std::vector<int> d(n, inf);
  // la distancia al nodo origen es 0
	d[0] = 0;
  // iteramos n-1 veces
  for (int i = 0; i < n - 1; ++i) {
    // iteramos sobre todos los arcos
    for (int j = 0; j < n; ++j) {
      for (int k = 0; k < LS[j].size(); ++k) {
        unsigned x = LS[j][k].j;
        int peso = LS[j][k].c;
        // si hay una mejora en la distancia actualizamos
        if (d[j] != inf && d[x] > d[j] + peso) {
          d[x] = d[j] + peso;
        }
      }
    }
  }
  // comprobamos si hay algún arco que mejore la distancia
  for (int j = 0; j < n; ++j) {
    for (int k = 0; k < LS[j].size(); ++k) {
      unsigned x = LS[j][k].j;
      int peso = LS[j][k].c;
      // si hay una mejora, significa que hay un ciclo negativo
      if (d[j] != inf && d[x] > d[j] + peso) {
        return true;
      }
    }
  }
  // si no encontramos ningún ciclo negativo, devolvemos false
  return false;
}

void GRAFO::PDM() {
	// comprobamos si hay ciclos negativos
	if (HayCicloNegativo()) {
		std::cout << "No se pueden construir los caminos mínimos porque hay un ciclo negativo" << std::endl;
		// fin de la función
		std::cout << std::endl;
		std::cout << "Presione enter para continuar . . ." << std::endl;
		return;
	}
	unsigned s;
	std::deque<unsigned> dcola;
	// inicialmente todas las etiquetas distancias son infinito
	std::vector<int> d(n, inf);
	// inicialmente el pred es null
	std::vector<unsigned> pred(n, 0);
	// solicitud al usuario del nodo de partida s
	std::cout << "Vamos a construir el camino mínimo desde un nodo hasta los demás" << std::endl;
	std::cout << "Elije nodo de partida? [1-" << n << "]: ";
	std::cin >> s;
	// la etiqueta distancia del nodo s es 0, y es su propio pred
	d[s - 1] = 0;
	pred[s - 1] = s;
	// añadimos s a dcola y actualizamos Encola
	dcola.push_back(s - 1);
	while (!dcola.empty()) {
		// sacamos el primer nodo, k, de la dcola y lo borramos
		unsigned k = dcola.front();
		dcola.pop_front();
		for (int i = 0; i < LS[k].size(); i++) {
			if (d[LS[k][i].j] > d[k] + LS[k][i].c) {
				if (pred[LS[k][i].j] == 0) {          // si el nodo j nunca ha estado en la cola
					dcola.push_back(LS[k][i].j);        // final de la cola
				} else {                              // ya ha estado en la cola
					if (std::find(dcola.begin(), dcola.end(), LS[k][i].j + 1) == dcola.end()) {
						dcola.push_front(LS[k][i].j);     // principio de la cola
					}
				}
				// actualizamos las etiquetas
				d[LS[k][i].j] = d[k] + LS[k][i].c;
        pred[LS[k][i].j] = k + 1;
			}
		}
	}
	// imprimimos todos los caminos mínimos por pantalla
	std::cout << "Soluciones:" << std::endl;
	for (int i = 0; i < n; i++) {
		MostrarCamino(s - 1, i, pred);
		std::cout << " (" << d[i]  << ')' << std::endl;
	}
	// fin de la función
	std::cout << std::endl;
	std::cout << "Presione enter para continuar . . ." << std::endl;
}
