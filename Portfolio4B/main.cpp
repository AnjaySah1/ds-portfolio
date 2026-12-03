#include <limits>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unistd.h>
#include "../Portfolio4A/Graph.h"
#include "Campus.h"
#include "../Portfolio4A/Sort.h"

std::string toUpper(std::string s) {
    for (char& c : s) {
    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return s;
}

// Looks up a building by name. Prints a message and returns -1 if it does not exist.
int findBuilding(const Graph& g, const std::string& name) {
    int id = g.getId(name);
    if (id == -1) std::cout << "Unknown building: " << name << "\n";
    return id;
}

// ROUTE <from> <to>: shortest path and total distance using Dijkstra.
void doRoute(const Graph& g, const std::string& from, const std::string& to) {
    int a = findBuilding(g, from);
    int b = findBuilding(g, to);
    if (a == -1 || b == -1) return;

    double total = 0;
    std::vector<int> path = g.shortestPath(a, b, total);
    if (path.empty()) {
    std::cout << "No path exists from " << from << " to " << to << ".\n";
    return;
    }

    std::cout << "Route: ";
    for (size_t i = 0; i < path.size(); ++i) {
    if (i > 0) std::cout << " -> ";
    std::cout << g.getName(path[i]);
    }
    std::cout << "\nTotal distance: " << total << " meters\n";
}

// REACHABLE <from>: every building we can walk to, found with BFS.
void doReachable(const Graph& g, const std::string& from) {
    int a = findBuilding(g, from);
    if (a == -1) return;

    std::vector<int> order = g.bfs(a);
    if (order.size() == 1) {
    std::cout << "No other buildings are reachable from " << from << ".\n";
    return;
    }
    std::cout << (order.size() - 1) << (order.size() == 2 ? " building" : " buildings") << " reachable from " << from << ".\n";
    for (size_t i = 1; i < order.size(); ++i) {   // index 0 is the starting building
        std::cout << "  " << g.getName(order[i]) << "\n";
    }
}

// CONNECTED: can every building reach every other building?
void doConnected(const Graph& g) {
    if (g.isConnected()) {
    std::cout << "Yes: every building can reach every other building.\n";
    return;
    }

    // Not connected: find the separate groups by running BFS from each unvisited building.
    std::vector<bool> seen(g.size(), false);
    std::vector<std::vector<int>> groups;
    for (int v = 0; v < g.size(); ++v) {
    if (seen[v]) continue;
    std::vector<int> group = g.bfs(v);
    for (int u : group) seen[u] = true;
    groups.push_back(group);
    }

    std::cout << "No: the map has " << groups.size() << " separate groups.\n";
    for (size_t i = 0; i < groups.size(); ++i) {
    std::cout << "  Group " << (i + 1) << ": ";
    for (size_t j = 0; j < groups[i].size(); ++j) {
        if (j > 0) std::cout << ", ";
        std::cout << g.getName(groups[i][j]);
    }
    std::cout << "\n";
    }
}

struct Near {
    int id;
    double dist;
};

// NEAREST <from> <k>: the k closest buildings by walking distance, sorted with my merge sort.
void doNearest(const Graph& g, const std::string& from, int k) {
    int a = findBuilding(g, from);
    if (a == -1) return;
    if (k < 1) {
        std::cout << "k must be at least 1.\n";
        return;
    }

    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist = g.dijkstra(a);

    std::vector<Near> found;
    for (int v = 0; v < g.size(); ++v) {
        if (v != a && dist[v] != INF) found.push_back({v, dist[v]});
    }

    if (found.empty()) {
        std::cout << "No other buildings are reachable from " << from << ".\n";
        return;
    }

    // Closest first. If two buildings are the same distance, sort by name.
    mergeSort(found, [&g](const Near& x, const Near& y) {
        if (x.dist != y.dist) return x.dist < y.dist;
        return g.getName(x.id) < g.getName(y.id);
    });

    int shown = ((size_t)k < found.size()) ? k : (int)found.size();
    if (shown < k) {
        std::cout << "Only " << found.size() << (found.size() == 1 ? " building is reachable from " : " buildings are reachable from ")
                  << from << ", showing all of them.\n";
    }
    std::cout << "Nearest to " << from << ":\n";
    for (int i = 0; i < shown; ++i) {
        std::cout << "  " << (i + 1) << ". " << g.getName(found[i].id)
                  << " (" << found[i].dist << " meters)\n";
    }
}

// CLOSURE <building> [<from> <to>]: show the normal route, close the building, re-run the route to find the detour, then restore the graph.
void doClosure(Graph& g, const std::string& building,
               const std::string& from, const std::string& to) {
    int c = findBuilding(g, building);
    int a = findBuilding(g, from);
    int b = findBuilding(g, to);
    if (c == -1 || a == -1 || b == -1) return;
    if (c == a || c == b) {
        std::cout << "Cannot close " << building << ": it is the start or end of the route.\n";
        return;
    }

    std::cout << "Normal route:\n";
    doRoute(g, from, to);

    std::vector<Edge> saved = g.closeVertex(c);
    std::cout << "Route with " << building << " closed:\n";
    doRoute(g, from, to);

    g.reopenVertex(c, saved);
    std::cout << building << " reopened. Map restored ("
              << g.edgeCount() << " paths).\n";
}

int main(int argc, char* argv[]) {
    std::string file = (argc > 1) ? argv[1] : "campus.txt";

    Graph campus;
    if (!loadCampus(file, campus)) {
    std::cerr << "Could not open map file: " << file << "\n";
    return 1;
    }
    std::cout << "Loaded " << campus.size() << " buildings and "
          << campus.edgeCount() << " paths from " << file << "\n";
    std::string lastFrom, lastTo;   // most recent valid ROUTE, used by CLOSURE
    std::cout << "Commands: ROUTE <from> <to>, REACHABLE <from>, NEAREST <from> <k>, CONNECTED, QUIT\n";

    // When commands come from a file, echo each one so the output reads like a transcript.
    bool interactive = isatty(STDIN_FILENO);
    std::string line;
    while (true) {
    if (interactive) std::cout << "> ";
    if (!std::getline(std::cin, line)) break;

    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd)) continue; // blank line
    if (!interactive) std::cout << "> " << line << "\n";

    cmd = toUpper(cmd);
    if (cmd == "QUIT" || cmd == "EXIT") {
        break;
    } else if (cmd == "ROUTE") {
        std::string from, to;
        if (ss >> from >> to) {
        doRoute(campus, from , to);
        if (campus.hasVertex(from) && campus.hasVertex(to)) {
            lastFrom = from;
            lastTo = to;
        }
        } else {
            std::cout << "Usage: ROUTE <from> <to>\n";
        }
    } else if (cmd == "REACHABLE") {
        std::string from;
        if (ss >> from) doReachable(campus, from);
        else std::cout << "Usage: REACHABLE <from>\n";
    } else if (cmd == "CONNECTED") {
        doConnected(campus);
    } else if (cmd == "NEAREST") {
        std::string from;
        int k;
            if (ss >> from >> k) doNearest(campus, from, k);
        else std::cout << "Usage: NEAREST <from> <k>\n";
    } else if (cmd == "CLOSURE") {
        std::string building, from, to;
        if (!(ss >> building)) {
        std::cout << "Usage: CLOSURE <building> [<from> <to>]\n";
        } else {
        if (!(ss >> from >> to)) {
            from = lastFrom;
            to = lastTo;
        }
        if (from.empty()) {
            std::cout << "No route to test. Use CLOSURE <building> <from> <to>, or run ROUTE first.\n";
        } else {
            doClosure(campus, building, from , to);
        }
         }
    } else {
        std::cout << "Unknown command: " << cmd << "\n";
    }
    }
    return 0;
}

