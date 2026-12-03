CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

all: campus

campus: main.cpp Campus.h ../Portfolio4A/Graph.h ../Portfolio4A/MinHeap.h ../Portfolio4A/Sort.h
	$(CXX) $(CXXFLAGS) main.cpp -o campus

clean:
	rm -f campus

test: campus
	./campus < commands.txt > /tmp/campus_out.txt
	diff /tmp/campus_out.txt expected_output.txt && echo "All command output matches expected_output.txt"

.PHONY: all clean test
