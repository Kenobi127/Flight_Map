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


class FlightMapClass {
public:
  // Constructor
  FlightMapClass();

  // Copy constructor
  FlightMapClass(const FlightMapClass &f);

  // Destructor
  ~FlightMapClass();

  // Read city data
  void ReadCities(std::ifstream &myCities);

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

  // Get city index
  int GetCityNumber(std::string cityName) const;

  // Get city name
  std::string GetCityName(int cityNumber) const;

  // Find a path between two cities
  void FindPath(std::string originCity, std::string destinationCity);

private:
  int numCities;              // Number of cities
  std::vector<std::string> cityList;    // List of cities
  std::list<flightRec> *adjList;   // Adjacency list
  std::vector<bool> visited;       // Visited cities
};

#endif