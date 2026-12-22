//  Mateo Lopez Moncaleano
//  Program Description:    
//   This program produces a functional flight map which can read cities served, flights available
//   organize them in alphabetical order by origin and handle requests from one destination to another
//   and say the flight path if available.
//   Input files are: cities.dat, flights.dat, and requests.dat.
//   The output is the cities served by the airline, the flights available, and the information
//   from the requests done with their respective flight path and total price.
//   The program asks which search to use: DFS (any path) or Dijkstra (cheapest path).
//   It can also be given when running it ("dfs" or "dijkstra"), then it doesn't ask.

#include "flightMap.h"
#include "type.h" 

#include <iostream>

using namespace std;

const string CITY_FILE_NAME = "data/cities.dat";
const string FLIGHTS_FILE_NAME = "data/flights.dat";
const string REQUESTS_FILE_NAME = "data/requests.dat";

//ask the user which search to use until the option is valid
string AskAlgorithm(){
  string option;

  cout << "Choose the search:" << endl;
  cout << "1. DFS (finds any route)" << endl;
  cout << "2. Dijkstra (finds the cheapest route)" << endl;
  cout << "Option: ";
  while(cin >> option){
    if(option == "1"){
      return "dfs";
    }
    else if(option == "2"){
      return "dijkstra";
    }
    cout << "Please type 1 or 2: ";
  }
  //there is no more input to read, so use dfs
  return "dfs";
}

int main(int argc, char *argv[]) {
  string origin, destination, algorithm;
  FlightMapClass flightMap;

  //if the search was given when running the program use it, else ask for it
  if(argc > 1){
    algorithm = argv[1];
  }
  else{
    algorithm = AskAlgorithm();
    cout << endl;
  }
  if(algorithm != "dfs" && algorithm != "dijkstra"){
    cerr << "Error: unknown option " << algorithm << ". Use dfs or dijkstra." << endl;
    return 1;
  }

  //open the file with the name of cities, flight records, and requests.
  //(assert was used before, but it does nothing when compiled with NDEBUG)
  ifstream cityFileIn(CITY_FILE_NAME);
  ifstream flightFileIn(FLIGHTS_FILE_NAME);
  ifstream requestFileIn(REQUESTS_FILE_NAME);
  if(!cityFileIn || !flightFileIn || !requestFileIn){
    cerr << "Error: could not open the data files. Run the program from the project folder." << endl;
    return 1;
  }

  //read the cities and the flight records
  if(!flightMap.ReadCities(cityFileIn)){
    return 1;
  }
  flightMap.BuildMap(flightFileIn);

  //display available cities
  flightMap.DisplayAllCities();
  
  //display the table
  flightMap.DisplayMap();

  while(requestFileIn >> origin >> destination){
    if(algorithm == "dijkstra"){
      flightMap.FindCheapestPath(origin, destination);
    }
    else{
      flightMap.FindPath(origin, destination);
    }
    cout << endl;
  }
  
  //close the files
  cityFileIn.close();
  flightFileIn.close();
  requestFileIn.close();

  return 0;
}