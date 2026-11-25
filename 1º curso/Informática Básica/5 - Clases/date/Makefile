CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: date

date: date.o date-main.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o date ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
