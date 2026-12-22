# Flight Map

A C++ program I wrote for my Algorithms and Data Structures course. It reads
the cities an airline serves and its list of flights, stores them as a graph,
and finds a route between two cities. You can choose between a depth-first
search (DFS), which finds any route, and Dijkstra's algorithm, which finds the
cheapest one.

## How it works

- **Cities** are read from `data/cities.dat` and sorted alphabetically.
- **Flights** are read from `data/flights.dat` and stored in an adjacency list.
  Each city has a `std::list` of the flights leaving it, sorted by
  destination.
- **Requests** are read from `data/requests.dat`, and the program looks for a
  route for each one.

### DFS (`FindPath`)

It uses a stack:

1. Push the origin city and mark it as visited.
2. Look at the city on top of the stack. If it has a flight to a city that
   hasn't been visited yet, push that city and mark it as visited.
3. If it doesn't, pop it (backtrack).
4. Stop when the destination is on top of the stack (route found) or the
   stack is empty (no route).

When a route is found, the stack holds the path in reverse, so it gets
reversed and printed with each flight number, the price and the total cost.

DFS finds *a* route, but not necessarily the cheapest one or the one with the
fewest stops.

### Dijkstra (`FindCheapestPath`)

It keeps the cheapest cost found so far to get to each city, and the city it
came from:

1. The origin costs 0 and the other cities have no cost yet.
2. Visit the cheapest city that was reached but not visited.
3. For each flight leaving it, check if going through this city is cheaper than
   the cost saved for the destination. If it is, save the new cost.
4. Repeat until the destination is visited (route found) or there are no more
   cities to visit (no route).

With the sample data, Nashville to Seattle costs $1677 with DFS and $839 with
Dijkstra.

## Example output

```
Request is to fly from Chicago to San-Diego.
The flight itinerary is:

Flight #           From                  To             Cost
     290        Chicago             Atlanta		$175
    1172        Atlanta             Memphis		$47
     891        Memphis              Dallas		$140
     829         Dallas       San-Francisco		$250
    8322  San-Francisco           San-Diego		$120
                                     Total:		$732

Request is to fly from Nashville to Coruscant.
Sorry, BlueSky airline does not serve Coruscant.
```

## Building and running

You need `g++` and `make`. On Windows I used MinGW. `make` compiles the program
and `make clean` deletes the compiled files.

| | Windows | Linux/macOS |
|---|---------|-------------|
| Compile | `make` | `make` |
| Run | `.\flightMap.exe` | `./flightMap` |
| Clean | `make clean` | `make clean` |

Run it from the project folder, because it looks for the files in `data/`.

When it starts, the program asks which search to use:

```
Choose the search:
1. DFS (finds any route)
2. Dijkstra (finds the cheapest route)
Option:
```

To skip the question, write the search when running it: `./flightMap dfs` or
`./flightMap dijkstra`.

## Data files

| File | Format |
|------|--------|
| `cities.dat` | The number of cities, then one city per line |
| `flights.dat` | `flightNumber origin destination price` on each line |
| `requests.dat` | `origin destination` on each line |

City names can't have spaces, so they use hyphens (`New-York-City`).

## Project structure

```
include/
  flightMap.h    FlightMapClass: the graph and the two searches
  type.h         flightRec struct (one flight)
src/
  main.cpp       opens the files and handles the requests
  flightMap.cpp
  type.cpp
data/            sample cities, flights and requests
```

## License

MIT
