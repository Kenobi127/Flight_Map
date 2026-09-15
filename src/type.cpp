//Implementation of the flightRec struct
#include "type.h"

#include <iomanip>

//the operator < goes by only the destination
bool flightRec::operator < (const flightRec &rhs) const{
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
