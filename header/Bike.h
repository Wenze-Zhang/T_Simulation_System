#pragma once
#include "Vehicle.h"

using namespace std;

class Bike : public Vehicle{
public:
	Bike();
	Bike(const string sName, const double dMaxSpeed);
	Bike(const Bike&);
	Bike& operator=(const Bike&);
	virtual ~Bike();
	virtual double dSpeed() const;
	ostream& ostreamOutput(ostream& out) const;
};

