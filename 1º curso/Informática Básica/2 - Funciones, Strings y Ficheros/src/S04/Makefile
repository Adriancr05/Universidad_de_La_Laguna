# Universidad de La Laguna
# Escuela Superior de Ingeniería y Tecnología
# Grado en Ingeniería Informática
# Informática Básica
#
# @author Adrián Castro Rodríguez
# @date 19 Oct 2023
# @brief A Makefile for the prgram find_letter
#

CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: find_letter-functions

find_letter-functions: find_letter-functions.o find_letter-main.o
	$(CXX) $(CXXFLAGS) -o $-find_letter $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o find_letter ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
