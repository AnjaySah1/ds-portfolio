#include <iostream>
#include "Graph.h"
#include "Campus.h"

int main(int argc, char* argv[]) {
    std::string file = (argc > 1) ? argv[1] : "campus.txt";

    Graph campus;
    if (!loadCampus(file, campus)) {
	std::cerr << "Could not open map file: " << file << "\n";
	return 1;
    }

    std::cout << "Loaded " << campus.size() << " buildings and "
	      << campus.edgeCount() << " paths from " << file << "\n";
    return 0;
}
