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
 * Archivo ABB.h: contiene la clase ABB.
 */

#pragma once

#include "AB.h"

template <class Key>
class ABB : public AB<Key> {
 public:
  ABB();
  bool insertar(const Key&) override;
  void insertar_trace(const Key&) override { return; }
  bool buscar(const Key&) const override;
};

// Constructor
template <class Key>
ABB<Key>::ABB() {
  this->raiz_ = nullptr;
}

// Función auxiliar para la inserción de nodos
template <class Key>
bool insertar_rama(NodoB<Key>*& nodo, const Key& clave) {
  if (nodo == nullptr) { nodo = new NodoB<Key>(clave); return true; }
  else if (clave < nodo->dato()) return insertar_rama(nodo->izdo(), clave);
  else if (clave > nodo->dato()) return insertar_rama(nodo->dcho(), clave);
  else return false;
}

// Insertar nodo
template <class Key>
bool ABB<Key>::insertar(const Key& k) {
  return insertar_rama(this->raiz_, k);
}

// Función auxiliar para la búsqueda de nodos
template <class Key>
NodoB<Key>* buscar_rama(NodoB<Key>* nodo, const Key& clave) {
  if (nodo == nullptr) return nullptr;
  if (clave == nodo->dato()) return nodo;
  if (clave < nodo->dato()) return buscar_rama(nodo->izdo(), clave);
  return buscar_rama(nodo->dcho(), clave);
}

// Buscar un nodo
template <class Key>
bool ABB<Key>::buscar(const Key& k) const {
  return buscar_rama(this->raiz_, k) != nullptr;
}
