# Portfolio 4B: Campus Navigation System

## What was built
A command-line campus navigation program for UVA Wise. It uses my Part A `Graph`, `MinHeap`, and `Sort.h` (included from `../Portfolio4A`), so there is only one copy of that code in the repo.

- `campus.txt`: the map file. It has 20 buildings and 29 paths, with distances in meters. The building names I used from the official UVA Wise campus map. The distances are my own estimates from how the buildings sit on that map, since the UVA wise map that I found in website has no scale.
- `Campus.h`: reads the map file into a `Graph`. It prints a warning for bad lines and for paths that use a building that was never declared.
- `main.cpp`: the command loop. It reads commands from the keyboard, or from a file when we redirect input.
- `commands.txt`: a test script that runs every command, including the error cases.
- `expected_output.txt`: the output I checked by hand for `commands.txt`. `make test` compares against it.

## Commands
- `ROUTE <from> <to>` : shortest path and total distance, using Dijkstra. The path is rebuilt from the predecessor list.
- `REACHABLE <from>`: every building that we can walk to, found with BFS.
- `CONNECTED`: says whether every building can reach every other one. If not, it lists the separate groups.
- `NEAREST <from> <k>`: the k closest buildings by walking distance, sorted with my merge sort from Part A. Ties in distance are sorted by name.
- `CLOSURE <building> [<from> <to>]`: shows the normal route, closes the building, shows the detour, then restores the graph. If no route is given, it uses the most recent `ROUTE`. (This is the optional bonus given.)
- `QUIT`

Building names use underscores, like `Science_Center`. Commands are not case sensitive, but building names are.

## How to complie and run on ludwig.mcs.uvawise.edu
	cd ~/ds-portfolio/Portfolio4B
	make
	./campus		(type commands, then QUIT)
	./campus < commands.txt (runs the whole test script)
	make test		(runs commands.txt and checks the output)

`make test` runs every command in `commands.txt` and compares the output with `expected_output.txt`. It prints "All command output matches expected_output.txt" if they are the same.
Or complie by hand:

	g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o campus

The `-I../Portfolio4A` flag is needed so the Part A headers are found.

## Known limitations
- The distances are estimates, not measured walking distances.
- Observatory and Cross_Country_Area are only connected to each other. I did this on purpose so `CONNECTED` and the no-path message can be tested. The real campus has roads to both.
- Building names cannot contain spaces.
- `CLOSURE` removes a building's paths and then puts them back at the end of each neighbor's list. Distances and routes come out the same, but BFS visit order can change slightly after a closure.
- The output says "1 buildings" when there is only one result.
- Only one building can be closed at a time.
