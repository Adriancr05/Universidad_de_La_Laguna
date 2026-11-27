#pragma once

#include <stdexcept>

// Clase base para excepciones personalizadas
class BigNumberException : public std::exception {
 public:
  BigNumberException(const char* msg) : msg_(msg) {}
  const char* what() const noexcept override {
    return msg_;
  }
private:
  const char* msg_;
};

// Excepción específica para valores incoherentes con la base
class BigNumberBadDigit : public BigNumberException {
 public:
  BigNumberBadDigit() : BigNumberException("Error: Valor fuera de rango") {}
};

// Excepción específica para división por cero
class BigNumberDivisionByZero : public BigNumberException {
 public:
  BigNumberDivisionByZero() : BigNumberException("Error: División por cero") {}
};

// Excepción específica para cadenas vacías
class BigNumberEmptyString : public BigNumberException {
 public:
  BigNumberEmptyString() : BigNumberException("Error: Cadena vacía") {}
};

// Excepción específica para tipos de número desconocidos
class BigNumberUnknownType : public BigNumberException {
 public:
  BigNumberUnknownType() : BigNumberException("Error: El programa no soporta este tipo de número") {}
};

// Excepción específica para mcd(0, 0)
class BigNumberGCDZeroZero : public BigNumberException {
 public:
  BigNumberGCDZeroZero() : BigNumberException("Error: No se puede calcular mcd(0, 0)") {}
};

// Excepción específica para la resta impropia
class BigNumberImproperSubtraction : public BigNumberException {
 public:
  BigNumberImproperSubtraction() : BigNumberException("Error: El sustraendo es mayor que el minuendo") {}
};

// Excepción específica para el formato incorrecto de entrada de un número racional
class BigNumberWrongFormatRational : public BigNumberException {
 public:
  BigNumberWrongFormatRational() : BigNumberException("Error: Formato incorrecto de entrada para un número racional") {}
};

// Excepción específica para el formato incorrecto de entrada de archivo
class BigNumberWrongFormatFile : public BigNumberException {
 public:
  BigNumberWrongFormatFile() : BigNumberException("Error: Formato incorrecto de entrada para un número racional") {}
};
