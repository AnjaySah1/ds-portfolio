# Portfolio 4A: Graph Class with BFS, DFS, and Dijkstra

## What was I built
- `Graph.h`: a weighted, undirected graph stored as an adjacency list.
  - `addVertex(name)` and `addEdge(u, v, weight)` (by id or by name)
  - `bfs(start)` and `dfs(start)`, each returning the vertex ids in visit order
  - `dijkstra(start)`, returning the shortest distance to every vertex. Vertices that cannot be reached from the start get an infinite distance.
  - `dijkstra(start, prev)`, which also fills in the predecessor of each vertex
  - `shortestPath(from, to, totalDistance)`, which rebuilds the path from the predecessors
  - `isConnected()`, which returns true for an empty graph or a single vertex. For larger graphs it runs BFS from vertex 0 and checks that every vertex was reached.
  - `closeVertex(v)` and `reopenVertex(v, saved)`, which temporarily remove a vertex's edges and put them back. Part B's CLOSURE command uses these.
- `MinHeap.h`: my MinHeap from Portfolio 3, used as the priority queue in Dijkstra.
- `Sort.h`: a merge sort written from scratch. It is stable and takes a custom comparison function. Part B uses it to sort buildings for the NEAREST command.
- `main.cpp`: a test driver that prints PASS or FAIL for each check (45 checks).

## How to compile and run on ludwig.mcs.uvawise.edu
	cd ~/ds-portfolio/Portfolio4A
	make
	./graph_test

Or compile by hand:

	g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o graph_test

## Known limitations
- Edge weights cannot be negative. `addEdge` throws if we try, since Dijkstra does not work with them.
- My MinHeap has no decrease-key, so Dijkstra pushes a new entry when it finds a shorter route and skips the old one when it comes out. The heap can briefly hold more than one entry for the same vertex.
- Adding the same edge twice creates two parallel edges. Dijkstra still gives the right answer, but `edgeCount()` counts both.
- `bfs` and `dfs` only visit vertices reachable from the start, so they do not cover a discounted graph.
- DFS is recursive, so a very long chain of vertices could overflow the stack.
