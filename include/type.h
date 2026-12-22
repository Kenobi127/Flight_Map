#ifndef Type_H
#define Type_H

#include <iostream>
#include <fstream>
#include <string>

struct flightRec{
	std::string origin;
	int flightNum;
	std::string destination;
	int price;

	//this function compares two flightRec by destination, then by price
	bool operator < (const flightRec &) const;
	
	//this function compares two flight records by origin and destination
	bool operator == (const flightRec &) const;
	
	//this function prints the flight record in a specific format
	friend std::ostream &operator << (std::ostream &, const flightRec &);
};

#endif