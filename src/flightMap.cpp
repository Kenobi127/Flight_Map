//Implementation of the flightMap class
#include "flightMap.h"

using namespace std;

//adjList is a vector now, so the default copy and destructor handle the memory
FlightMapClass::FlightMapClass(){
  numCities = 0;
}

bool FlightMapClass::ReadCities(ifstream &cityFileIn){
  string newCity;

  //the first line of the file is the number of cities
  if(!(cityFileIn >> numCities) || numCities < 0){
    cerr << "Error: the cities file must start with the number of cities" << endl;
    return false;
  }
  cityFileIn.ignore(100, '\n');

  //read all cities
  for(int i=0; i<numCities; i++){
    if(!(cityFileIn >> newCity)){
      cerr << "Error: the cities file says " << numCities << " cities but only has " << i << endl;
      return false;
    }
    cityFileIn.ignore(100, '\n');
    cityList.push_back(newCity);
  }
  
  //sort cities by name
  sort(cityList.begin(), cityList.end());

  //create visited list after cities are sorted
  for(int i=0; i<numCities; i++){
    visited.push_back(false);
  }
  return true;
}

void FlightMapClass::BuildMap(ifstream &flightFileIn){
  flightRec newFlightRec;
  string line;
  int lineNumber = 0;

  //create the adjacency list size numCities
  adjList.resize(numCities);

  //read the file one line at a time, so a bad line can be skipped instead
  //of stopping the whole read
  while(getline(flightFileIn, line)){
    lineNumber++;
    if(line.find_first_not_of(" \t\r") == string::npos){
      continue;  //empty line
    }

    stringstream lineStream(line);
    if(!(lineStream >> newFlightRec.flightNum >> newFlightRec.origin
                    >> newFlightRec.destination >> newFlightRec.price)){
      cerr << "Warning: could not read line " << lineNumber
           << " of the flights file, skipping it" << endl;
      continue;
    }
    if(newFlightRec.price < 0){
      cerr << "Warning: flight " << newFlightRec.flightNum
           << " has a negative price, skipping it" << endl;
      continue;
    }

    //find the position of the origin city and insert the flight record there.
    //skip flights that use a city that is not in the city list
    int originIndex = GetCityNumber(newFlightRec.origin);
    if(originIndex == -1 || GetCityNumber(newFlightRec.destination) == -1){
      cerr << "Warning: skipping flight " << newFlightRec.flightNum
           << " because a city is not served" << endl;
      continue;
    }
    adjList[originIndex].push_back(newFlightRec);
  }
  //sort every one of the records by destination (cheapest first if there
  //are two flights to the same city)
  for(int i=0; i<numCities; i++){
    adjList[i].sort();
  }
}
		
//display the table
void FlightMapClass::DisplayMap(){
  cout << "Available flights:" << endl;
  cout << "Origin" << setw(27) << "Destination" << setw(21) << "Flight #" << setw(15) << "Price" << endl;
  cout << "==========================================================================" << endl;

  //go through all the adjacency list and if the size of the list is 
  //not 0, print all the elements form that specific list
  for(int i=0; i<numCities; i++){
    if(adjList[i].size()!=0){
      cout << "From " << cityList[i] << " to:" << endl;
      for(flightRec listRecords : adjList[i]){
        cout << setw(33) << right << listRecords.destination << "\t\t" << setw(6) << right << listRecords.flightNum << "\t\t$" << listRecords.price << endl;
      }
      cout << endl;
    }
  }
}

bool FlightMapClass::CheckCity(string cityName) const{
  //if the city is in the vector cityList return true, else false
  for(int i=0; i<numCities; i++){
    if(cityList[i] == cityName){
      return true;
    }
  }
  return false;
}

void FlightMapClass::DisplayAllCities() const{
  //display all cities in the vector cityList
  cout << "Cities served by BlueSky airline:" << endl << endl;
  for(int i=0; i<numCities; i++){
    cout << cityList[i] << endl;
  }
  cout << endl;
}

void FlightMapClass::MarkVisited(int city){
  visited[city] = true; 
}

void FlightMapClass::UnvisitAll(){
  //set all the marks of the vector to false
  for(int i=0; i<numCities; i++){
    visited[i] = false;
  }
}

bool FlightMapClass::IsVisited(int city) const{
  if(visited[city] == true){
    return true;
  }
  return false;
}

bool FlightMapClass::GetNextCity(string fromCity, string &nextCity){
  //find the index of the origen city from the vector and declare an 
  //iterator for the destinations of the flight map
  int indexOrigenCity = GetCityNumber(fromCity);
  list<flightRec>::iterator destIterator;

  //for loop that goes through a list of flight records from begining to 
  //end and looks if there is destiation not visited.
  for(destIterator = adjList[indexOrigenCity].begin(); 
    destIterator != adjList[indexOrigenCity].end(); destIterator++){
    if(!IsVisited(GetCityNumber(destIterator->destination))){
      nextCity = destIterator->destination;
      return true;
    }
  }
  return false;
}

int FlightMapClass::GetCityNumber(string cityName) const{
  //loop that looks for the city and returns its index
  for(int i=0; i<numCities; i++){
    if(cityList[i] == cityName){
      return i;
    }
  }
  //city not found
  return -1;
}

string FlightMapClass::GetCityName(int cityNumber) const{
  return cityList[cityNumber];
}

bool FlightMapClass::CheckRequest(string originCity, string destinationCity) const{
  cout << "Request is to fly from "<< originCity << " to " << destinationCity << "."<< endl;
  if(!CheckCity(originCity)){
    cout << "Sorry, BlueSky airline does not serve " << originCity << "." << endl;
    return false;
  }
  else if(!CheckCity(destinationCity)){
    cout << "Sorry, BlueSky airline does not serve " << destinationCity << "." << endl;
    return false;
  }
  else if(originCity == destinationCity){
    cout << "You are already in " << originCity << "." << endl;
    return false;
  }
  return true;
}

void FlightMapClass::FindPath(string originCity, string destinationCity){
  string topCity, nextCity;

  if(!CheckRequest(originCity, destinationCity)){
    return;
  }
      
  //create the stack, reverse stack and set all visited cities to false
  stack <string> pathStack, reversedPathStack;
  UnvisitAll();

  //push the origin city to the stack and set it to visited in the visited array
  pathStack.push(originCity);
  MarkVisited(GetCityNumber(originCity));

  //while the stack is not empty and the destination is not on top of the stack
  while(!pathStack.empty() && pathStack.top() != destinationCity){
    topCity = pathStack.top();
    //if there is a not visited flight from topCity, set it equal to nextCity, push it to the stack,
    //and mark it as visited. else pop the top of the stack
    if(GetNextCity(topCity, nextCity)){
      pathStack.push(nextCity);
      MarkVisited(GetCityNumber(nextCity));
    }
    else{
      pathStack.pop();
    }
  }
  
  //if the stack is empty then the flight don't exists, else print the flight path
  if(pathStack.empty()){
    cout << "Sorry, BlueSky airline does not fly from "<< originCity <<" to "<< destinationCity << "." << endl;
    return;
  }

  //reverse the stack 
  while(!pathStack.empty()){
    reversedPathStack.push(pathStack.top());
    pathStack.pop();
  }
  PrintPath(reversedPathStack);
}

void FlightMapClass::FindCheapestPath(string originCity, string destinationCity){
  if(!CheckRequest(originCity, destinationCity)){
    return;
  }

  int originIndex = GetCityNumber(originCity);
  int destinationIndex = GetCityNumber(destinationCity);

  //cheapest cost found so far to get to every city (-1 means no route found yet)
  //and the city we came from to get that cost
  vector<int> cost(numCities, -1);
  vector<int> previousCity(numCities, -1);
  UnvisitAll();
  cost[originIndex] = 0;

  while(!IsVisited(destinationIndex)){
    //find the cheapest city that was reached but not visited
    int currentCity = -1;
    for(int i=0; i<numCities; i++){
      if(!IsVisited(i) && cost[i] != -1){
        if(currentCity == -1 || cost[i] < cost[currentCity]){
          currentCity = i;
        }
      }
    }

    //if there are no more cities to visit then the destination can't be reached
    if(currentCity == -1){
      cout << "Sorry, BlueSky airline does not fly from "<< originCity <<" to "<< destinationCity << "." << endl;
      return;
    }
    MarkVisited(currentCity);

    //check if going through the current city is a cheaper way to get to its destinations
    for(flightRec flight : adjList[currentCity]){
      int nextCity = GetCityNumber(flight.destination);
      int newCost = cost[currentCity] + flight.price;
      if(cost[nextCity] == -1 || newCost < cost[nextCity]){
        cost[nextCity] = newCost;
        previousCity[nextCity] = currentCity;
      }
    }
  }

  //go back from the destination to the origin, so the origin ends on top of the stack
  stack <string> path;
  for(int city = destinationIndex; city != -1; city = previousCity[city]){
    path.push(GetCityName(city));
  }
  PrintPath(path);
}

void FlightMapClass::PrintPath(stack<string> path){
  string topCity, nextCity;
  int indexTopCity, total=0;

  cout << "The flight itinerary is:" << endl << endl;
  cout << "Flight #" << setw(15) << "From" << setw(20) << "To" << setw(17) << "Cost" << endl;

  //display the flight path in the correct order, until only the destination is left
  while(path.size() > 1){
    //set top to topCity, get its index in the vector, pop it and then set next
    //city to the destination or the city after
    topCity = path.top();
    indexTopCity = GetCityNumber(topCity);
    path.pop();
    nextCity = path.top();
    //find and display the flight recod from the adjList
    list<flightRec>::iterator destIterator;
    //loop that goes through a list of flight records from begining to 
    //the desired flightRec and leaves the iterator pointing at it
    for(destIterator = adjList[indexTopCity].begin(); 
      destIterator != adjList[indexTopCity].end(); destIterator++){
      if(destIterator->destination == nextCity){
        //prints the flight record. stop at the first match so a route with
        //two flights is only printed and charged once (the list is sorted
        //so the first one is the cheapest)
        cout << *destIterator << endl;
        total+=destIterator->price;
        break;
      }
    }
  }
  cout << setw(46) << "Total:\t\t$" << total << endl;
}
