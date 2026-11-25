# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Informática Básica
#
# @author Adrián Castro Rodríguez
# @date 19 Oct 2023
# @brief A Makefile for the prgram min_max
#

CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: min_max-functions

min_max-functions: min_max-functions.o min_max-main.o
	$(CXX) $(CXXFLAGS) -o $-min_max $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o min_max ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
