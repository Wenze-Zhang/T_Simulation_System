#include "Bike.h"
#include <cmath>



Bike::Bike(){
}

Bike::Bike(const string sName, const double dMaxSpeed) : Vehicle(sName, dMaxSpeed){

}

Bike::Bike(const Bike& fBike) : Vehicle(fBike){
}

Bike& Bike::operator=(const Bike& fBike){
	if (this != &fBike) {
		Vehicle::operator=(fBike);
	}
	return *this;
}

Bike::~Bike(){
}

double Bike::dSpeed() const{
	double dCurrSpeed = p_dMaxSpeed * pow(0.9, (int)(p_dTotalDistance / 20));

	if (dCurrSpeed < 12){
		return 12;
	}
	else{
		return dCurrSpeed;
	}
}

ostream& Bike::ostreamOutput(ostream& out) const{
	Vehicle::ostreamOutput(out);
	return out;
}