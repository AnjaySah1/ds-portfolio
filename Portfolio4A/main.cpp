#include <iostream>
#include "Graph.h"

static int passed = 0, failed = 0;

void check(bool cond, const std::string& label) {
    if (cond) { std::cout << "PASS: " << label << "\n"; passed++; }
    else      { std::cout << "FAIL: " << label << "\n"; failed++; }
}

int main() {
    Graph g;

    int a = g.addVertex("A");
    int b = g.addVertex("B");
    int c = g.addVertex("C");
    check(g.size() == 3, "three vertices added");
    check(g.addVertex("A") == a, "duplicate name returns existing id");
    check(g.size() == 3, "duplicate name does not grow the graph");


    g.addEdge(a, b, 4.0);
    g.addEdge(b, c, 2.5);
    check(g.edgeCount() == 2, "two edges added");
    check(g.neighbors(a).size() == 1, "A has one neighbor");
    check(g.neighbors(b).size() == 2, "B has two neighbors (undirected)");
    check(g.neighbors(c)[0].to == b, "C points back to B");

    g.addEdge("C", "D", 1.0);   // D is created automatically
    check(g.size() == 4 && g.hasVertex("D"), "name-based addEdge creates new vertex");
    check(g.getId("Z") == -1, "unknown name returns -1");

    bool threw = false;
    try { g.addEdge(a, 99, 1.0); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "bad vertex id throws");

    threw = false;
    try { g.addEdge(a, b, -1.0); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "negative weight throws");

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
