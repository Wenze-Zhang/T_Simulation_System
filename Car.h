#pragma once
#include "Vehicle.h"

using namespace std;

class Car : public Vehicle{

public:
    Car();
    Car(const string sName, const double dMaxSpeed);
    Car(const string sName, const double dMaxSpeed, const double dConsume, const double dTankVolumn = 55);
    Car(const Car& fCar);
    virtual ~Car();

    void vSimulate();
    void vOutput() const;
    ostream& ostreamOutput(ostream& out) const;
	Car& operator=(const Car& fCar);
	double dTank(double dQuantity = numeric_limits<double>::infinity());

private:
	double dConsume() const;
	double p_dConsume;
	double p_dTankVolumn;
	double p_dTankCurrent;
};