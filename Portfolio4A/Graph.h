#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <queue>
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

    // Breadth-first search: returns vertex ids in visit order.
    std::vector<int> bfs(int start) const {
	checkId(start);
	std::vector<int> order;
	std::vector<bool> visited(size(), false);
	std::queue<int> q;

	visited[start] = true;
	q.push(start);

	while (!q.empty()) {
	    int u = q.front();
	    q.pop();
	    order.push_back(u);
	    for (const Edge& e : adj[u]) {
		if (!visited[e.to]) {
		    visited[e.to] = true;
		    q.push(e.to);
		}
	    }
	}
	return order;
     }

     // Depth-first search: returns vertex ids in visit order.
     std::vector<int> dfs(int start) const {
	checkId(start);
	std::vector<int> order;
	std::vector<bool> visited(size(), false);
	dfsVisit(start, visited, order);
	return order;

     }
     // True if every vertex can be reached from every other vertex.
     bool isConnected() const {
	 if (size() <= 1) return true;
	 return (int)bfs(0).size() == size();
     }

private:
    std::vector<std::string> names;
    std::vector<std::vector<Edge>> adj;
    std::unordered_map<std::string, int> idByName;

    void checkId(int id) const {
	if (id < 0 || id >= (int)names.size())
	    throw std::out_of_range("vertex id out of range");
    }

    void dfsVisit(int u, std::vector<bool>& visited, std::vector<int>& order) const {
	visited[u] = true;
	order.push_back(u);
	for (const Edge& e : adj[u]) {
	     if (!visited[e.to]) {
		dfsVisit(e.to, visited, order);
	     }
	}
    }
};

#endif

