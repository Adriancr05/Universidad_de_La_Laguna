/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Algortimos y Estructuras de Datos Avanzadas
 * Curso: 2º
 * Práctica 6: Implementación del TDA Árbol
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 29/04/2025
 * Archivo AB.h: contiene la clase AB.
 */

#pragma once

#include <iostream>
#include <utility>
#include <queue>
#include "NodoB.h"

template <class Key> class AB;

template <class Key> std::ostream& operator<<(std::ostream&, const AB<Key>&);

template <class Key>
class AB {
 public:
  virtual bool insertar(const Key&) = 0;
  virtual void insertar_trace(const Key&) = 0;
  virtual bool buscar(const Key&) const = 0;
  void inorden() const;
  friend std::ostream& operator<< <>(std::ostream&, const AB<Key>&);
 protected:
  NodoB<Key>* raiz_;
};

// Función auxiliar para el recorrido en inorden
template <class Key>
void recorrido_inorden(NodoB<Key>* nodo) {
  if (nodo == nullptr) return;
  recorrido_inorden(nodo->izdo());
  std::cout << nodo->dato() << ' ';
  recorrido_inorden(nodo->dcho());
}

// Recorrido en inorden
template <class Key>
void AB<Key>::inorden() const {
  recorrido_inorden(raiz_);
  std::cout << std::endl;
}

// Recorrido por niveles
template <class Key>
void niveles(NodoB<Key>* raiz, std::ostream& os) {
  std::queue<std::pair<NodoB<Key>*, int>> Q;
  NodoB<Key>* nodo;
  int nivel, nivel_actual = 0;
  Q.push({raiz, 0});
  os << "Nivel 0: ";
  while (!Q.empty()) {
    nodo = Q.front().first;
    nivel = Q.front().second;
    Q.pop();
    if (nivel > nivel_actual) {
      nivel_actual = nivel;
      os << std::endl << "Nivel " << nivel << ": ";
    }
    if (nodo != nullptr) {
      os << '[' << nodo->dato() << "] ";
      Q.push({nodo->izdo(), nivel + 1});
      Q.push({nodo->dcho(), nivel + 1});
    } else {
      os << "[·] ";
    }
  }
  os << std::endl;
}

// Sobrecarga del operador de salida
template <class Key>
std::ostream& operator<<(std::ostream& os, const AB<Key>& AB) {
  niveles(AB.raiz_, os);
  return os;
}
