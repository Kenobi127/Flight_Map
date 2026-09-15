# Flight Map

An old university assignment for an Algorithms and Data Structures course.

The program reads a list of cities and flight information from data files and builds a flight map using an adjacency list. It can display the available flights and find a flight path between two cities using a depth-first search.

## Project Structure

```
Flight_Map
├── Makefile
├── README.md
├── .gitignore
├── data/
│   ├── cities.dat
│   ├── flights.dat
│   └── requests.dat
├── include/
│   ├── flightMap.h
│   └── type.h
└── src/
    ├── main.cpp
    ├── flightMap.cpp
    └── type.cpp
```

## Build

Requires g++ and make.
```
make
```
This creates flightMap.exe in the project root.

## Run
```
.\flightMap.exe
```

## Clean
```
make clean
```
The project is kept close to its original form as submitted for the course.
