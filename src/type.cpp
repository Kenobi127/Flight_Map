//Implementation of the flightRec struct
#include "type.h"

#include <iomanip>

//the operator < goes by destination, and by price when the destination is the same
bool flightRec::operator < (const flightRec &rhs) const{
  if(destination == rhs.destination){
    return price < rhs.price;
  }
  return destination < rhs.destination; 
}

//the operator == goes by origin and destination
bool flightRec::operator == (const flightRec &rhs) const{
  return (origin == rhs.origin && destination == rhs.destination);   
}

//the output only prints the destination, flight number and price
std::ostream &operator << (std::ostream &stream, const flightRec &flightRec){
  stream  << std::setw(8) << std::right << flightRec.flightNum << std::setw(15) 
        << std::right << flightRec.origin << std::setw(20) << std::right 
        << flightRec.destination << "\t\t$" << flightRec.price;
  
  return stream;    
}
