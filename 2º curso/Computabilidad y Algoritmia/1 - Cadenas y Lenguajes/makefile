# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Práctica 2: Cadenas y lenguajes
# Autor: Adrián Castro Rodríguez
# Correo: alu0101649931@ull.edu.es
# Fecha: 17/09/2024
# Archivo makefile
# Makefile del programa p02_strings

CXX = g++
CXXFLAGS = -std=c++17 -Wall

SOURCES = $(wildcard *.cc)
EXECUTABLE = p02_strings

all: $(EXECUTABLE)

$(EXECUTABLE): $(SOURCES:.cc=.o)
	$(CXX) -o $@ $^

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(EXECUTABLE)

.PHONY: clean

run: $(EXECUTABLE)
	./$(EXECUTABLE)
