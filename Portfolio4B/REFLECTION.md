# Reflection: Portfolio 4B (Campus Navigation System)

## What I built
I built a command-line program that models the UVA Wise campus as a graph. It loads 20 buildings and 29 paths from a text file. It supports ROUTE, REACHABLE, CONNECTED, and NEAREST, and I also added the CLOSURE bonus command.

## What went well
Using my own Graph from Part A made this part feel easy to put together. Most commands were short because the hard work was already done in the graph class. ROUTE is just Dijkstra plus rebuilding the path. REACHABLE is BFS. NEAREST runs Dijkstra, sorts the results with my merge sort, and prints the first k.

I also liked the test file. I put every command, including the bad ones, into commands.txt, so I could rerun everything after each change and compare thr output with what I worked out by hand.

## What was hard
CLOSURE was the trickiest. It needs to remove a building, find the detour, and then put everything back exactly as it was. I had to go back and add closeVertex and reopenVertex to the Graph class in Part A. Testing it taught me that restoring the edges changes the order of the neighbor lists, so BFS can visit buildings in a different order afterward. The distances and routes stay the same, and I wrote that in the README as a limitation.

Making the map was also harder than I expected. The campus map has no scale, so the distances are my own estimates. I wrote that down in the README so it is clear they are not measured.

## What I learned
- A graph is a good fit for real problems like finding walking routes.
- Handling bad input matters. Unknown buildings, missing arguments, and no-path cases each need a clear message,so the program does not crash or print something confusing.
- I made the Observatory and Cross Country Area a separate group on purpose, so I could test the no-path and not-connected cases with real data.
- Keeping one copy of the Part A code and including it from Part B stops the two parts from drifting apart.

## What I would improve
I would measure real walking distances instead of estimating them. I would also let building names have spaces, allow more than one closure at a time, and fix the small wording issue where it says "1 buildings".

