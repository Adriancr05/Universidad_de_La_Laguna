# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Diseño y Análisis de Algoritmos
# Curso: 2º
# Práctica 1: Análisis de Algoritmos
# Autor: Adrián Castro Rodríguez
# Correo: alu0101649931@ull.edu.es
# Fecha: 03/02/2026

CXX = g++
CXXFLAGS = -std=c++20 -Wall

SOURCES = $(wildcard src/*.cc)
OBJECTS = $(SOURCES:.cc=.o)
EXECUTABLE = matrix-product

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(EXECUTABLE)

.PHONY: clean

run: $(EXECUTABLE)
	./$(EXECUTABLE)
