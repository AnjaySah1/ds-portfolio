#ifndef GRAPH_H
#define GRAPH_H

#include <limits>
#include <algorithm>
#include "MinHeap.h"

#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <stdexcept>

struct Edge {
    int to;
    double weight;
};

// What goes into the MinHeap: smaller distance comes out first.
struct QueueItem {
    double dist;
    int vertex;
    bool operator<(const QueueItem& other) const { return dist < other.dist; }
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


     // Dijkstra: shortest distance from start to every vertex.
     // Unreachable vertices get infinity. prev[v] is the vertex before v on the shortest path (-1 for start and for unreachable vertices).
     std::vector<double> dijkstra(int start, std::vector<int>& prev) const {
    checkId(start);
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(size(), INF);
    prev.assign(size(), -1);

    MinHeap<QueueItem> heap;
    dist[start] = 0.0;
    heap.insert({0.0, start});

    while (!heap.isEmpty()) {
        QueueItem cur = heap.extractMin();
        if (cur.dist > dist[cur.vertex]) continue;  // stale entry, a shorter one was already used

        for (const Edge& e : adj[cur.vertex]) {
        double newDist = cur.dist + e.weight;
        if (newDist < dist[e.to]) {
            dist[e.to] = newDist;
            prev[e.to] = cur.vertex;
            heap.insert({newDist, e.to});
        }
        }
    }
    return dist;
     }

     // version that only returns distances.
     std::vector<double> dijkstra(int start) const {
    std::vector<int> prev;
    return dijkstra(start, prev);
     }


     // Path from one vertex to another as a list of vertex ids, plus the total distance.
     // If there is no path, returns an empty list and sets totalDistance to infinity.
     std::vector<int> shortestPath(int from, int to, double& totalDistance) const {
     checkId(to);
     std::vector<int> prev;
     std::vector<double> dist = dijkstra(from, prev);

     std::vector<int> path;
     if (dist[to] == std::numeric_limits<double>::infinity()) {
         totalDistance = dist[to];
         return path;
     }
     for (int v = to; v != -1; v = prev[v]) path.push_back(v);
     std::reverse(path.begin(), path.end());
     totalDistance = dist[to];
     return path;
      }

      // Temporarily closes a vertex by removing every edge that touches it.
    // Returns the removed edges so reopenVertex can put them back.
      std::vector<Edge> closeVertex(int v) {
      checkId(v);
      std::vector<Edge> removed = adj[v];
      for (const Edge& e : removed) {
        if (e.to == v) continue;
        std::vector<Edge>& list = adj[e.to];
        for (size_t i = 0; i < list.size(); ) {
            if (list[i].to == v) list.erase(list.begin() + i);
            else ++i;
        }
      }
      adj[v].clear();
      return removed;
    }

    // Restores the edges that closeVertex removed.
    void reopenVertex(int v, const std::vector<Edge>& saved) {
        checkId(v);
        for (const Edge& e : saved) {
        adj[v].push_back(e);
        if (e.to != v) adj[e.to].push_back({v, e.weight});
        }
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

