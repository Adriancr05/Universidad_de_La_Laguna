# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Informática Básica
#
# @author Adrián Castro Rodríguez
# @date 3 Nov 2023
# @brief A Makefile for the program substring
#

CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: substring-functions

substring-functions: substring-functions.o substring-main.o
	$(CXX) $(CXXFLAGS) -o $-substring $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o substring ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
