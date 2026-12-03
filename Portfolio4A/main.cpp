#include <limits>
#include <cstdlib>
#include <utility>
#include "Sort.h"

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


    // mergeSort tests
    std::vector<int> e;
    mergeSort(e);
    check(e.empty(), "mergeSort on empty vector");

    std::vector<int> one = {7};
    mergeSort(one);
    check(one.size() == 1 && one[0] == 7, "mergeSort on single element");

    std::vector<int> sortedAlready = {1, 2, 3, 4, 5};
    mergeSort(sortedAlready);
    check(sortedAlready == std::vector<int>({1, 2, 3, 4, 5}), "mergeSort on sorted input");

    std::vector<int> rev = {5, 4, 3, 2, 1};
    mergeSort(rev);
    check(rev == std::vector<int>({1, 2, 3, 4, 5}), "mergeSort on reversed input");

    std::vector<int> dups = {3, 1, 3, 2, 1, 2};
    mergeSort(dups);
    check(dups == std::vector<int>({1, 1, 2, 2, 3, 3}), "mergeSort with duplicates");

    std::vector<int> desc = {2, 9, 4, 1};
    mergeSort(desc, [](int a, int b) { return a > b; });
    check(desc == std::vector<int>({9, 4, 2, 1}), "mergeSort with descending comparator");

    std::vector<std::pair<int, char>> pairs = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}};
    mergeSort(pairs, [](const std::pair<int, char>& x, const std::pair<int, char>& y) {
    return x.first < y.first;
    });
    check(pairs[0].second == 'b' && pairs[1].second == 'd' &&
      pairs[2].second == 'a' && pairs[3].second == 'c', "mergeSort is stable");

    std::srand(42);
    std::vector<int> big;
    for (int i = 0; i < 1000; ++i) big.push_back(std::rand() % 500);
    long long sumBefore = 0;
    for (int x : big) sumBefore += x;
    mergeSort(big);
    long long sumAfter = 0;
    bool inOrder = true;
    for (size_t i = 0; i < big.size(); ++i) {
	sumAfter += big[i];
	if (i > 0 && big[i - 1] > big[i]) inOrder = false;
    }
    check(inOrder && sumBefore == sumAfter && big.size() == 1000,
	  "mergeSort sorts 1000 random ints");

    // Dijkstra tests
    const double INF = std::numeric_limits<double>::infinity();
    Graph d;
    d.addEdge("A", "B", 4);
    d.addEdge("A", "C", 1);
    d.addEdge("C", "B", 2);
    d.addEdge("B", "D", 1);
    d.addEdge("C", "D", 5);
    d.addEdge("D", "E", 3);
    d.addVertex("F");   // unreachable

    std::vector<double> dist = d.dijkstra(d.getId("A"));
    check(dist[d.getId("A")] == 0, "dijkstra: distance to start is 0");
    check(dist[d.getId("C")] == 1, "dijkstra: A to C is 1");
    check(dist[d.getId("B")] == 3, "dijkstra: A to B is 3 (via C, not the direct 4)");
    check(dist[d.getId("D")] == 4, "dijkstra: A to D is 4");
    check(dist[d.getId("E")] == 7, "dijkstra: A to E is 7");
    check(dist[d.getId("F")] == INF, "dijkstra: unreachable vertex is infinity");

    double total = 0;
    std::vector<int> route = d.shortestPath(d.getId("A"), d.getId("E"), total);
    check(joinNames(d, route) == "A C B D E", "shortestPath A to E");
    check(total == 7, "shortestPath A to E total distance");

    route = d.shortestPath(d.getId("A"), d.getId("F"), total);
    check(route.empty() && total == INF, "shortestPath to unreachable vertex");

    route = d.shortestPath(d.getId("A"), d.getId("A"), total);
    check(joinNames(d, route) == "A" && total == 0, "shortestPath from a vertex to itself");

    threw = false;
    try { d.dijkstra(99); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "dijkstra with bad start throws");


    // closeVertex / reopenVertex tests
    Graph cl;
    cl.addEdge("A", "B", 1);
    cl.addEdge("B", "C", 1);
    cl.addEdge("A", "C", 5);
    int clA = cl.getId("A"), clB = cl.getId("B"), clC = cl.getId("C");

    std::vector<Edge> savedEdges = cl.closeVertex(clB);
    check(cl.edgeCount() == 1, "closeVertex removes the vertex's edges");
    check(cl.neighbors(clB).empty(), "closed vertex has no neighbors");
    double clTotal = 0;
    std::vector<int> clPath = cl.shortestPath(clA, clC, clTotal);
    check(clTotal == 5, "shortest path avoids the closed vertex");

    cl.reopenVertex(clB, savedEdges);
    check(cl.edgeCount() == 3, "reopenVertex restores all edges");
    clPath = cl.shortestPath(clA, clC, clTotal);
    check(clTotal == 2, "shortest path uses the reopened vertex again");


    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
