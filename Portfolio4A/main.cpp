#include <iostream>
#include <string>
#include <vector>
#include "Graph.h"

static int passed = 0, failed = 0;

void check(bool cond, const std::string& label) {
    if (cond) { std::cout << "PASS: " << label << "\n"; passed++; }
    else      { std::cout << "FAIL: " << label << "\n"; failed++; }
}

std::string joinNames(const Graph& g, const std::vector<int>& ids) {
    std::string s;
    for (size_t i = 0; i < ids.size(); ++i) {
	if (i > 0) s += " ";
	s += g.getName(ids[i]);
    }
    return s;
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


    // BFS / DFS tests
    Graph t;
    t.addEdge("A", "B", 1);
    t.addEdge("A", "C", 1);
    t.addEdge("B", "D", 1);
    t.addEdge("C", "D", 1);
    t.addEdge("D", "E", 1);
    t.addVertex("F");   // isolated, not reachable from A

    check(joinNames(t, t.bfs(t.getId("A"))) == "A B C D E", "bfs from A");
    check(joinNames(t, t.dfs(t.getId("A"))) == "A B D C E", "dfs from A");
    check(joinNames(t, t.bfs(t.getId("F"))) == "F", "bfs from isolated vertex");
    check(joinNames(t, t.dfs(t.getId("E"))) == "E D B A C", "dfs from E");

    threw = false;
    try { t.bfs(99); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "bfs with bad start throws");


    // isConnected tests
    Graph empty;
    check(empty.isConnected(), "empty graph is connected");

    Graph single;
    single.addVertex("X");
    check(single.isConnected(), "single vertex is connected");

    check(!t.isConnected(), "graph with isolated vertex F is not connected");

    t.addEdge("E", "F", 2);
    check(t.isConnected(), "graph becomes connected after linking F");

    Graph twoParts;
    twoParts.addEdge("P", "Q", 1);
    twoParts.addEdge("R", "S", 1);
    check(!twoParts.isConnected(), "two separate components are not connected");



    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
