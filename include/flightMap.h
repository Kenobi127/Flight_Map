#ifndef FLIGHTMAPCLASS_H
#define FLIGHTMAPCLASS_H

#include "type.h"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>
#include <list>
#include <stack>
#include <sstream>
#include <string>


class FlightMapClass {
public:
  // Constructor
  FlightMapClass();

  // Read city data (returns false if the file is not in the right format)
  bool ReadCities(std::ifstream &myCities);

  // Build the flight map
  void BuildMap(std::ifstream &myFlights);

  // Display available flights
  void DisplayMap();

  // Check if a city exists
  bool CheckCity(std::string cityName) const;

  // Display all cities
  void DisplayAllCities() const;

  // Mark a city as visited
  void MarkVisited(int city);

  // Unvisit all cities
  void UnvisitAll();

  // Check if a city was visited
  bool IsVisited(int city) const;

  // Get the next unvisited city
  bool GetNextCity(std::string fromCity, std::string &nextCity);

  // Get city index (returns -1 if the city is not in the list)
  int GetCityNumber(std::string cityName) const;

  // Get city name
  std::string GetCityName(int cityNumber) const;

  // Print the request and check that both cities can be used
  bool CheckRequest(std::string originCity, std::string destinationCity) const;

  // Find a path between two cities (depth-first search)
  void FindPath(std::string originCity, std::string destinationCity);

  // Find the cheapest path between two cities (Dijkstra's algorithm)
  void FindCheapestPath(std::string originCity, std::string destinationCity);

  // Print the flights of a path and the total (the origin is on top of the stack)
  void PrintPath(std::stack<std::string> path);

private:
  int numCities;              // Number of cities
  std::vector<std::string> cityList;    // List of cities
  std::vector<std::list<flightRec>> adjList;   // Adjacency list (one list per city)
  std::vector<bool> visited;       // Visited cities
};

#endif