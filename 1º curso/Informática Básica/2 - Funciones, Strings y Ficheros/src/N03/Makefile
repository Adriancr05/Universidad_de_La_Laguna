# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Informática Básica
#
# @author Adrián Castro Rodríguez
# @date 6 Nov 2023
# @brief A Makefile for the program sin_cos
#

CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: sin_cos-functions

sin_cos-functions: sin_cos-functions.o sin_cos-main.o
	$(CXX) $(CXXFLAGS) -o $-sin_cos $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o sin_cos ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
