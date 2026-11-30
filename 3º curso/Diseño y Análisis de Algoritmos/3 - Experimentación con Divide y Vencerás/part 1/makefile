# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Diseño y Análisis de Algoritmos
#
# @author Adrián Castro Rodríguez
# @author Román Gómez Delgado
# @since Mar 10 2026
# @desc Makefile
#       Reglas de compilación y enlazado del proyecto.

IDIR = include
SDIR = src
BDIR = build

CXX = g++
CXXFLAGS = -I$(IDIR) -std=c++17 -Wall -g

SOURCES = $(wildcard $(SDIR)/*.cc)

OBJ = $(SOURCES:$(SDIR)/%.cc=$(BDIR)/%.o)

TARGET = sorting_algorithms

all: $(BDIR) $(TARGET)

$(BDIR):
	mkdir -p $(BDIR)

$(BDIR)/%.o: $(SDIR)/%.cc
	$(CXX) -c -o $@ $< $(CXXFLAGS)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(CXXFLAGS)

.PHONY: clean
clean:
	rm -rf $(BDIR) $(TARGET)
