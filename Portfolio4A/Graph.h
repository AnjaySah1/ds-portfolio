#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <unordered_map>
#include <stdexcept>

struct Edge {
    int to;
    double weight;
};

class Graph {
public:
    Graph() {}

    // Adds a vertex and returns its id. If the name already exists, returns the existing id instead of making a duplicate.

    int addVertex(const std::string& name) {
	auto it = idByName.find(name);
	if (it != idByName.end()) return it->second;
	int id = (int)names.size();
	names.push_back(name);
	adj.push_back(std::vector<Edge>());
	idByName[name] = id;
	return id;
    }

    // Undirected edge: stored in both adjacency lists.
    void addEdge(int u, int v, double weight) {
	checkId(u);
	checkId(v);
	if (weight < 0) {
	    throw std::invalid_argument("negative weight not allowed");
	}

	adj[u].push_back({v, weight});
	if (u != v) {
	    adj[v].push_back({u, weight});
	}
    }

    // Name-based version, handy for loading the campus map in Part B.
    void addEdge(const std::string& a, const std::string& b, double weight) {
        addEdge(addVertex(a), addVertex(b), weight);
    }

    int size() const { return (int)names.size(); }

    int edgeCount() const {
        int total = 0;

	for (int u = 0; u < size(); ++u) {
	    for (const Edge& edge : adj[u]) {
		if (u <= edge.to) {
		    ++total;
		}
	    }
	}

	return total;
    }

    bool hasVertex(const std::string& name) const {
	return idByName.count(name) > 0;
    }

    // Returns -1 if the name is not in the graph.
    int getId(const std::string& name) const {
	auto it = idByName.find(name);
	return it == idByName.end() ? -1 : it->second;
    }

    const std::string& getName(int id) const {
	checkId(id);
	return names[id];
    }

    const std::vector<Edge>& neighbors(int id) const {
	checkId(id);
	return adj[id];
    }

private:
    std::vector<std::string> names;
    std::vector<std::vector<Edge>> adj;
    std::unordered_map<std::string, int> idByName;

    void checkId(int id) const {
	if (id < 0 || id >= (int)names.size())
	    throw std::out_of_range("vertex id out of range");
    }
};

#endif

