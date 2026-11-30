# Reflection: Portfolio 4A (Graph Class)

## What I built
I built a weighted, undirected graph using an adjacency list. It has BFS, DFS, Dijkstra's algorithm, and an isConnected check. I also wrote a merge sort from scratch, and I used my MinHeap from Portfolio 3 as the priority queue for Dijkstra.

## What went well
Building it in small steps helped a lot. I added one piece at a time (vertices and edges, then BFS and DFS, then isConnected, then the sort, then Dijkstra) and wrote tests after each one. Because of that, when something broke I knew it was in the newest piece.

## What was hard
Dijkstra was the hardest part. My MinHeap has no decrease-key, so I could not just update a distance that was already in the heap. What I did was push a new entry every time I found a shorter route, and skip the old entry when it comes out later. It was easy to pick up once I saw why it works: the old entry always has a bigger distance than the one already saved, so it gets ignored.

I also hit a few bugs along the way. The one I remember most is in addVertex, where I used the lenght of the name instead of the number of vertices as the new id. Every one-letter building got the same id, so edges ended up on the wrong lists. The tests caught it because one neighbor count was wrong while the others looked fine. Other problems were smaller, like a missing include and a function I defined twice.


## What I learned 
- BFS uses a queue and DFS uses recursion, and they only differ in the order they visit things.
- A stable sort keeps equal items in their original order. This matters when two buildings are the same distance away.
- A build that fails leaves the old program in place, so I should read the compiler output first and not trust the old test results.
- Writing tests as I go saves time. Small PASS/FAIl checks pointed me to the bug much faster than reading the code.

## What I would improve

I would add a check so the same edge cannot be added twice. Right now it makes two edges, which is a known limitation in my README. I would also make DFS use a stack of my own instead of recursion, so a very long chain of vertices cannot overflow the stack.

