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
 * Archivo NodoB.h: contiene la clase NodoB.
 */

#pragma once

template <class Key>
class NodoB {
 public:
  // Constructor
  NodoB(const Key& dato = Key{}) : dato_(dato), izdo_(nullptr), dcho_(nullptr) {}
  //Destructor
  ~NodoB() { delete izdo_; delete dcho_; }

  // Getter dato
  const Key& dato() const { return dato_; }

  // Getter y setter hijo izquierdo
  NodoB<Key>* izdo() const { return izdo_; }
  NodoB<Key>*& izdo() { return izdo_; }

  // Getter y setter hijo derecho
  NodoB<Key>* dcho() const { return dcho_; }
  NodoB<Key>*& dcho() { return dcho_; }

 protected:
  Key dato_;
  NodoB<Key>* izdo_;
  NodoB<Key>* dcho_;
};
