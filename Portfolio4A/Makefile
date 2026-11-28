CXX	   = g++
CXXFLAGS   = -std=c++17 -Wall -Wextra -pedantic

all: graph_test

graph_test: main.cpp Graph.h Sort.h MinHeap.h
	$(CXX) $(CXXFLAGS) main.cpp -o graph_test

test: graph_test
	./graph_test

clean:
	rm -f graph_test

