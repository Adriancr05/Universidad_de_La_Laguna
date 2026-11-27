# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Práctica 8: Gramáticas en Forma Normal de Chomsky
# Autor: Adrián Castro Rodríguez
# Correo: alu0101649931@ull.edu.es
# Fecha: 5/11/2024
# Archivo makefile
# Makefile del programa ./Grammar2CNF

CXX = g++
CXXFLAGS = -std=c++17 -Wall

SOURCES = $(wildcard *.cc)
OBJECTS = $(SOURCES:.cc=.o)
EXECUTABLE = ./Grammar2CNF

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(EXECUTABLE)

.PHONY: clean

run: $(EXECUTABLE)
	./$(EXECUTABLE)
