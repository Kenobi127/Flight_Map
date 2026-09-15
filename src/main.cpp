//  Mateo Lopez Moncaleano
//  Program Description:    
//   This program produces a functional flight map which can read cities served, flights available
//   organize them in alphabetical order by origin and handle requests from one destination to another
//   and say the flight path if avaiable.
//   Input files are: cities.dat, flights.dat, and requests.dat.
//   The output is the cities served by the airline, the flights available, and the information
//   from the requests done with their respective flight path and total price.

#include "flightMap.h"
#include "type.h" 

#include <iostream>
#include <cassert>

using namespace std;

const string CITY_FILE_NAME = "data/cities.dat";
const string FLIGHTS_FILE_NAME = "data/flights.dat";
const string REQUESTS_FILE_NAME = "data/requests.dat";

int main() {
  string origin, destination;
  FlightMapClass flightMap;

  //open the file with the name of cities, flight records, and requests
  ifstream cityFileIn(CITY_FILE_NAME);
  assert(cityFileIn);
  ifstream flightFileIn(FLIGHTS_FILE_NAME);
  assert(flightFileIn);
  ifstream requestFileIn(REQUESTS_FILE_NAME);
  assert(requestFileIn);

  //read the cities and the flight records
  flightMap.ReadCities(cityFileIn);
  flightMap.BuildMap(flightFileIn);

  //display available cities
  flightMap.DisplayAllCities();
  
  //display the table
  flightMap.DisplayMap();

  while(requestFileIn >> origin >> destination){
    flightMap.FindPath(origin, destination);
    cout << endl;
  }
  
  //close the files
  cityFileIn.close();
  flightFileIn.close();
  requestFileIn.close();

  return 0;
}