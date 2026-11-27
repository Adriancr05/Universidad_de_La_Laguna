# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Práctica 6: Diseño e implementación de un simulador de autómatas finitos
# Autor: Adrián Castro Rodríguez
# Correo: alu0101649931@ull.edu.es
# Fecha: 22/10/2024
# Archivo makefile
# Makefile del programa ./p06_automata_simulator

CXX = g++
CXXFLAGS = -std=c++17 -Wall

SOURCES = $(wildcard *.cc)
OBJECTS = $(SOURCES:.cc=.o)
EXECUTABLE = p06_automata_simulator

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
