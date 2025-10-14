#include "Car.h"
#include <limits>

Car::Car() : Vehicle(), p_dConsume(10), p_dTankVolumn(55), p_dTankCurrent(27.5){
}

Car::Car(const string sName, const double dMaxSpeed)
    :Vehicle(sName, dMaxSpeed), p_dConsume(10), p_dTankVolumn(55), p_dTankCurrent(27.5){

}

Car::Car(const string sName, const double dMaxSpeed, const double dConsume, const double dTankVolumn)
	:Vehicle(sName, dMaxSpeed), p_dConsume(dConsume), p_dTankVolumn(dTankVolumn), p_dTankCurrent(dTankVolumn/2){

}

Car::Car(const Car& fCar) :					//Copy constructor
	Vehicle(fCar),							//load copy of name, distance, time from vehicle and create new ID
	p_dConsume(fCar.p_dConsume),		    //here vehicle-specific data
	p_dTankVolumn(fCar.p_dTankVolumn),
	p_dTankCurrent(fCar.p_dTankCurrent){
}

double Car::dTank(double dQuantity){
	if (dQuantity == std::numeric_limits<double>::infinity()) {
		// If it's infinity, fill the tank
		double dMaxTank = p_dTankVolumn - p_dTankCurrent;
		p_dTankCurrent = p_dTankVolumn;
		return dMaxTank;
	}
	
	double dMaxTank = p_dTankVolumn - p_dTankCurrent;	
	if (dQuantity <= dMaxTank)							
	{
		p_dTankCurrent += dQuantity;									
		return dQuantity;												
	}
	else															
	{
		p_dTankCurrent += dMaxTank;						
		return dMaxTank;								
	}
}

Car::~Car(){

}

void Car::vSimulate(){
	if (p_dTankCurrent > 0)
	{
		double dTempTotalDist = p_dTotalDistance;
		Vehicle::vSimulate();
		double dDist = p_dTotalDistance - dTempTotalDist;
		p_dTankCurrent -= dDist * p_dConsume / 100;
		if (p_dTankCurrent < 0)
		{
			p_dTankCurrent = 0.0;
		}
	}
	else
	{
		p_dTime = dGlobalTime;
	}
}

void Car::vOutput() const{
	Vehicle::vOutput();							
	cout << resetiosflags(ios::fixed)
		<< setw(11) << setprecision(1) << setiosflags(ios::fixed) << dConsume() << " l"
		<< setw(11) << setprecision(1) << setiosflags(ios::fixed) << p_dTankCurrent << " l";

}

ostream& Car::ostreamOutput(ostream& out) const{
	Vehicle::ostreamOutput(out);
	out << resetiosflags(ios::fixed)				
		<< setw(11) << setprecision(1) << setiosflags(ios::fixed) << dConsume() << " l"
		<< setw(11) << setprecision(1) << setiosflags(ios::fixed) << p_dTankCurrent << " l";
	return out;

}

Car& Car::operator=(const Car& fCar){
	Vehicle::operator=(fCar);            
	p_dConsume = fCar.p_dConsume;     
	p_dTankVolumn = fCar.p_dTankVolumn;
	p_dTankCurrent = fCar.p_dTankCurrent;
	return *this;
}

double Car::dConsume() const{
	return p_dTotalDistance * p_dConsume / 100;
}