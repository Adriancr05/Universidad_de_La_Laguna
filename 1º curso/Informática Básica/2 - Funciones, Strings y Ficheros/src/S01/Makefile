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

all: count_vowels-functions

count_vowels-functions: count_vowels-functions.o count_vowels-main.o
	$(CXX) $(CXXFLAGS) -o $-count_vowels $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o count_vowels ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
