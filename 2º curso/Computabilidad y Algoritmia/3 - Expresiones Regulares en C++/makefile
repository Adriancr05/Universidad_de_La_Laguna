# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Asignatura: Computabilidad y Algoritmia
# Curso: 2º
# Práctica 4: Expresiones regulares en C++
# Autor: Adrián Castro Rodríguez
# Correo: alu0101649931@ull.edu.es
# Fecha: 08/10/2024
# Archivo makefile
# Makefile del programa p04_code_analyzer

CXX = g++
CXXFLAGS = -std=c++17 -Wall

SOURCES = analyzer.cc main.cc
EXECUTABLE = p04_code_analyzer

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
