#include "Vehicle.h"

//Initialisierung der statische Variable iMaxID
int Vehicle::p_iMaxID = 1;


Vehicle::Vehicle() 				//Implementierung der Default Konstruktor == Initialisierungsliste mit Elemente
	:p_sName(""), p_iID(p_iMaxID++){

}

Vehicle::Vehicle(const std::string sName) 			//Konstruktor mit string als Parameter
	:p_sName(sName), p_iID(p_iMaxID++){
	std::cout << "Vehicle: " << p_sName << " with ID:  " << p_iID << " is generated." << endl;
}

Vehicle::Vehicle(const string sName, const double dMaxSpeed)
	:p_sName(sName), p_dMaxSpeed((dMaxSpeed > 0.0) ? dMaxSpeed : 0.0), 
    p_iID(p_iMaxID++), p_dTotalDistance(p_dTotalDistance = 0.0), 
    p_dTotalTime(p_dTotalTime = 0.0), p_dTime(p_dTime = 0.0){

}

Vehicle::Vehicle(const Vehicle & fVehicle):
	p_dTotalDistance(fVehicle.p_dTotalDistance),
	p_dTime(fVehicle.p_dTime),
	p_dMaxSpeed(fVehicle.p_dMaxSpeed),
	p_dTotalTime(fVehicle.p_dTotalTime),
	p_sName(fVehicle.p_sName),
	p_iID(p_iMaxID++){

}

Vehicle::~Vehicle(){

}


void Vehicle::vOutput(){
	cout << resetiosflags(ios::left)
		<< setw(5) << setiosflags(ios::left) << p_iID
		<< setw(10) << p_sName
		<< setw(3) << ":"
		<< resetiosflags(ios::left)
		<< setw(8) << setprecision(2) << setiosflags(ios::fixed) << p_dMaxSpeed << " km/h"
		<< setw(10) << setprecision(2) << setiosflags(ios::fixed) << p_dTotalDistance << " km"
		<< setw(8) << setprecision(2) << setiosflags(ios::fixed) << dSpeed() << " km/h" 
		<< resetiosflags(ios::fixed);
}



void Vehicle::vSimulate(){
	if (p_dTime == dGlobalTime) return; 
	double dTimeIntervall = dGlobalTime - p_dTime; 			//falls nein, berechne vergange Zeit
	double dDist = dTimeIntervall * dSpeed(); 				// s = v_max * t
	p_dTotalTime += dTimeIntervall; 		
	p_dTotalDistance += dDist;
	p_dTime = dGlobalTime; 									// synchronisiere Systembordzeit p_dTime
}

double Vehicle::dTank(double dQuantity){
	return 0.0;
}

double Vehicle::dSpeed() const{
	return p_dMaxSpeed;
}


ostream& Vehicle::ostreamOutput(ostream& out) const{
	out << resetiosflags(ios::left) 						
		<< setw(5) << setiosflags(ios::left) << p_iID
		<< setw(10) << p_sName
		<< setw(3) << ":"
		<< resetiosflags(ios::left)
		<< setw(8) << setprecision(2) << setiosflags(ios::fixed) << p_dMaxSpeed << " km/h"
		<< setw(10) << setprecision(2) << setiosflags(ios::fixed) << p_dTotalDistance << " km"
		<< setw(8) << setprecision(2) << setiosflags(ios::fixed) << dSpeed() << " km/h"
		<< resetiosflags(ios::fixed);
	return out;
}

bool Vehicle::operator < (const Vehicle & fVehicle) const{
	if (this->p_dTotalDistance < fVehicle.p_dTotalDistance) 
		return true; 
	return false;
}

Vehicle& Vehicle::operator = (const Vehicle & fVehicle){
	p_dTotalDistance = fVehicle.p_dTotalDistance;
	p_dTime = fVehicle.p_dTime;
	p_dMaxSpeed = fVehicle.p_dMaxSpeed;
	p_dTotalTime = fVehicle.p_dTotalTime;
	p_sName = fVehicle.p_sName;
	return *this; 
}

const void Vehicle::vKopf(){
	cout << setiosflags(ios::left) << setw(5) << "ID" << setw(10) << "Name" << setw(3) << ":"
		<< setw(13) << "Max km/h" << setw(13) << "Total Distance"
		<< setw(13) << "Akk Speed" << setw(13) << "GesVerbrauch" << setw(13) << "Tankinhalt" << endl;
	cout << "------------------------------------------------------------------------------------" << endl;
}

ostream& operator << (ostream & out, const Vehicle & fVehicle){
	return fVehicle.ostreamOutput(out);
}