CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -I../Portfolio4A

all: campus

campus: main.cpp Campus.h ../Portfolio4A/Graph.h ../Portfolio4A/MinHeap.h ../Portfolio4A/Sort.h
	$(CXX) $(CXXFLAGS) main.cpp -o campus

clean:
	rm -f campus
