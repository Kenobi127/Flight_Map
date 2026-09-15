#ifndef Type_H
#define Type_H

#include <iostream>
#include <fstream>

struct flightRec{
	std::string origin;
	int flightNum;
	std::string destination;
	int price;

	//this function compares the destinations between two flightRec
	bool operator < (const flightRec &) const;
	
	//this function compares two flight records by origin and destination
	bool operator == (const flightRec &) const;
	
	//this function prints the flight record in a specific format
	friend std::ostream &operator << (std::ostream &, const flightRec &);
};

#endif