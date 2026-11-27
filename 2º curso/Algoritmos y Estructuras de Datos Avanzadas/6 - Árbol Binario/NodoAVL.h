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
 * Archivo NodoAVL.h: contiene la clase NodoAVL.
 */

#pragma once

#include "NodoB.h"

template <class Key>
class NodoAVL : public NodoB<Key> {
 public:
  // Constructor
  NodoAVL(const Key& dato = Key{}) : NodoB<Key>(dato), bal_(0) {
    this->izdo_ = nullptr;
    this->dcho_ = nullptr;
  }
  //Destructor
  ~NodoAVL() { delete this->izdo_; delete this->dcho_; }

  // Getter y setter balanceo
  short bal() const { return bal_; }
  void bal(const short bal) { bal_ = bal; }

  // Getter y setter nodo izquierdo
  NodoAVL<Key>* izdo() const { return dynamic_cast<NodoAVL<Key>*>(this->izdo_); }
  NodoAVL<Key>*& izdo() { return reinterpret_cast<NodoAVL<Key>*&>(this->izdo_); }
  void izdo(NodoAVL<Key>* izdo) { this->izdo_ = izdo; }

  // Getter y setter nodo derecho
  NodoAVL<Key>* dcho() const { return dynamic_cast<NodoAVL<Key>*>(this->dcho_); }
  NodoAVL<Key>*& dcho() { return reinterpret_cast<NodoAVL<Key>*&>(this->dcho_); }
  void dcho(NodoAVL<Key>* dcho) { this->dcho_ = dcho; }

 private:
  short bal_;
};
