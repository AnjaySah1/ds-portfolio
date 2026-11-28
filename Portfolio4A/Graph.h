#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <queue>
#include <limits>
#include <stdexcept>
#include "MinHeap.h"

struct Edge {
    int to;
    double weight;
};

class Graph {
public:
    Graph() {}

    int addVertex(const std::string& name);		// returns vertex id
    void addEdge(int u, int v, double weight);		// undirected: add both directions

    std::vector<int> bfs(int start) const;
    std::vector<int> dfs(int start) const;
    std::vector<double> dijkstra(int start) const;	// also fills predecessors.
    bool isConnected() const;

    int size() const { return (int)names.size(); }

private:
    std::vector<std::string> names;
    std::vector<std::vector<Edge>> adj;
};

#endif

