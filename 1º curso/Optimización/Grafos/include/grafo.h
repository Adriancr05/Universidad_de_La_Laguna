/**
 * Práctica 4: La clase GRAFO
 * Autor: Adrián Castro Rodríguez
 * Curso: 2023-2024
 */

#ifndef _GRAPH_H
#define _GRAPH_H

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <deque>
#include <limits>                  // pressenter()
#include <algorithm>               // swap() y find()

const unsigned UERROR = 65000;     // para ciertos algoritmos es necesario codificar este valor de error
const int maxint = 1000000;        // para ciertos algoritmos es necesario codificar este valor de máximo
const int inf = 0x7F800000;        // infinito

// definición de un elemento de la lista de adyacencia
typedef struct {
	unsigned j;    // nodo
	int c;         // atributo para expresar los costes
} ElementoLista;

// definición del tipo de una lista de adyacencia de un nodo
typedef std::vector<ElementoLista> LA_nodo;

// definición de arista pesada
typedef struct {
	unsigned extremo1, extremo2;
	int peso;
} AristaPesada;

class GRAFO {
 public:
  GRAFO(char nombrefichero[], int &errorapertura);
	~GRAFO();                        // destructor del objeto grafo
  void actualizar (char nombrefichero[], int &errorapertura);
  unsigned Es_dirigido();				   // devuelve 0 si el grafo es no dirigido y 1 si es dirigido
  void Info_Grafo();							 // devuelve información básica del grafo
  void Mostrar_Listas(int l);		   // muestra la lista de adyacencia
  void Mostrar_Matriz();					 // muestra la matriz de adyacencia: nodos y costes
  void RecorridoProfundidad();     // construye un recorrido en profundidad desde un nodo inicial
  void RecorridoAmplitud();        // construye un recorrido en amplitud desde un nodo inicial
	void Kruskal();                  // construye el MST a partir del algoritmo de Kruskal
	void PDM();                      // muestra los caminos mínimo usando el algoritmo de Bellman, Ford y Moore
 private:
	unsigned dirigido;		           // 0 si el grafo es no dirigido y 1 si es dirigido
	unsigned n;		                   // número de NODOS
	unsigned m;		                   // número de ARCOS
	std::vector<LA_nodo> LS;		     // lista de adyacencia de los sucesores
	std::vector<LA_nodo> LP;		     // lista de adyacencia de los predecesores
	std::vector<LA_nodo> A;		       // matriz de adyacencia y costes
	void build (char nombrefichero[85], int &errorapertura);    // crea LS, A y LP desde la lectura del fichero
	void destroy();		               // destructor del LS, A, y LP, en su caso
	// Recorrido en profundidad recursivo
	void dfs_num(unsigned i, std::vector<LA_nodo>  L, std::vector<bool>& visitado, std::vector<unsigned>& prenum,
							 unsigned& prenum_ind, std::vector<unsigned>& postnum, unsigned& postnum_ind);
	// Recorrido en amplitud
	void bfs_num(unsigned i, std::vector<LA_nodo>  L, std::vector<unsigned>& pred, std::vector<unsigned>& d);
	// Método que comprueba si existen ciclos negativos en un grafo
	bool HayCicloNegativo();
};

#endif
