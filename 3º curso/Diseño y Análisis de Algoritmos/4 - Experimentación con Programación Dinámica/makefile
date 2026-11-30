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
LDIR = lib
SDIR = src
BDIR = build

CXX = g++
CXXFLAGS = -I$(IDIR) -I$(LDIR) -std=c++17 -Wall -g

SOURCES = $(shell find $(SDIR) -name "*.cc")

OBJ = $(patsubst $(SDIR)/%.cc, $(BDIR)/%.o, $(SOURCES))

TARGET = scheduling

all: $(TARGET)

$(BDIR)/%.o: $(SDIR)/%.cc
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $< $(CXXFLAGS)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(CXXFLAGS)

.PHONY: clean
clean:
	rm -rf $(BDIR) $(TARGET)