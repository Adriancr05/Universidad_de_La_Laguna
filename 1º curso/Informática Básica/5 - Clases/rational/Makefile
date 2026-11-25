CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS =

all: rational

rational: rational.o rational-main.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

.PHONY: all clean

	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -rf *.o rational ../doc
	rm -rf *~ basura b i
	rm -rf a.out
	find . -name '*~' -exec rm {} \;
	find . -name basura -exec rm {} \;
