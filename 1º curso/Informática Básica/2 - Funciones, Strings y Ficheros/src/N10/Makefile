# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Informática Básica
#
# @author Adrián Castro Rodríguez
# @date 19 Oct 2023
# @brief A Makefile for the prgram count_vowels
#

CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: binomial_coefficient-functions

binomial_coefficient-functions: binomial_coefficient-functions.o binomial_coefficient-main.o
	$(CXX) $(CXXFLAGS) -o $-binomial_coefficient $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o binomial_coefficient ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
