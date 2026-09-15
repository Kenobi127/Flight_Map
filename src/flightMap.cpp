//Implementation of the flightMap class
#include "flightMap.h"

using namespace std;

FlightMapClass::FlightMapClass(){
  numCities = 0;
  adjList = nullptr;
}

//set the number of cities and vector equal to the rhs
FlightMapClass::FlightMapClass(const FlightMapClass &rhsFlightMap){
  numCities = rhsFlightMap.numCities;
  cityList = rhsFlightMap.cityList;
  visited = rhsFlightMap.visited;

  //set every list of flight rec fom the adjList equal to the one in the rhsFlightMap
  adjList = new list<flightRec> [numCities];
  for(int i=0; i<numCities; i++){
    adjList[i] = rhsFlightMap.adjList[i]; 
  }
}
  
//delete the allocated memory by the array of lists
FlightMapClass::~FlightMapClass(){
  delete []adjList;
}

void FlightMapClass::ReadCities(ifstream &cityFileIn){
  string newCity;

  //the first line of the file is the number of cities
  cityFileIn >> numCities;
  cityFileIn.ignore(100, '\n');

  //read all cities
  for(int i=0; i<numCities; i++){
    cityFileIn >> newCity;
    cityFileIn.ignore(100, '\n');
    cityList.push_back(newCity);
  }
  
  //sort cities by name
  sort(cityList.begin(), cityList.end());

  //create visited list after cities are sorted
  for(int i=0; i<numCities; i++){
    visited.push_back(false);
  }
}

void FlightMapClass::BuildMap(ifstream &flightFileIn){
  flightRec newFlightRec;

  //create the adjacency list size numCities
  adjList = new list<flightRec> [numCities];

  //read the data from the records and store every record into new record
  while(flightFileIn >> newFlightRec.flightNum){
    flightFileIn >> newFlightRec.origin;
    flightFileIn >> newFlightRec.destination;
    flightFileIn >> newFlightRec.price;
    flightFileIn.ignore(100, '\n');

    //read the vector of cities and find the correct position to insert the
    //flight record into the adjacency list
    for(int i=0; i<numCities; i++){
      if(cityList[i]==newFlightRec.origin){
        adjList[i].push_back(newFlightRec);  
      }
    }
  }
  //sort every one of the records by destination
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
  int cityIndex = 0;
  //loop that looks for the city and sets the index to i, then returns it
  for(int i=0; i<numCities; i++){
    if(cityList[i] == cityName){
      cityIndex = i;
    }
  }
  return cityIndex;
}

string FlightMapClass::GetCityName(int cityNumber) const{
  return cityList[cityNumber];
}

void FlightMapClass::FindPath(string originCity, string destinationCity){
  string topCity, nextCity;
  int indexTopCity, total=0;

  cout << "Request is to fly from "<< originCity << " to " << destinationCity << "."<< endl;
  if(!CheckCity(originCity)){
    cout << "Sorry, BlueSky airline does not serve " << originCity << "." << endl;
    return;
  }
  else if(!CheckCity(destinationCity)){
    cout << "Sorry, BlueSky airline does not serve " << destinationCity << "." << endl;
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
    indexTopCity = GetCityNumber(topCity);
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
  else{
    //reverse the stack 
    while(!pathStack.empty()){
      reversedPathStack.push(pathStack.top());
      pathStack.pop();
    }
    
    cout << "The flight itinerary is:" << endl << endl;
    cout << "Flight #" << setw(15) << "From" << setw(20) << "To" << setw(17) << "Cost" << endl;

    //display the flight path in the correct order
    while(reversedPathStack.top()!= destinationCity){
      //set top to topCity, get its index in the vector, pop it and then set next
      //city to the destination or the city after
      topCity = reversedPathStack.top();
      indexTopCity = GetCityNumber(topCity);
      reversedPathStack.pop();
      nextCity = reversedPathStack.top();
      //find and display the flight recod from the adjList
      list<flightRec>::iterator destIterator;
      //loop that goes through a list of flight records from begining to 
      //the desired flightRec and leaves the iterator pointing at it
      for(destIterator = adjList[indexTopCity].begin(); 
        destIterator != adjList[indexTopCity].end(); destIterator++){
        if(destIterator->destination == nextCity){
          //prints the flight record
          cout << *destIterator << endl;
          total+=destIterator->price;
        }
      }
    }
    cout << setw(46) << "Total:\t\t$" << total << endl;
  }
  
}
