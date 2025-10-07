#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <iomanip>
#include <string>
#include <limits>
#include <math.h>

using namespace std;

extern double dGlobalTime;

class Vehicle{
public:
    Vehicle();
    Vehicle(const std::string sName);
    Vehicle(const std::string sName, const double dMaxSpeed);
    virtual ~Vehicle();

    virtual void vOutput();
    virtual void vSimulate();
    virtual double dTank(double dQuantity);
    virtual double dSpeed() const;
    virtual std::ostream& ostreamOutput(std::ostream& out) const;
    bool operator < (const Vehicle & fVehicle) const;
    Vehicle & operator = (const Vehicle & fVehicle);
	const static void vKopf();


    protected:
	double p_dMaxSpeed;
	double p_dTime;
	double p_dTotalDistance;

private:						//private Zugriffspezifizierer
	std::string p_sName;
	const int p_iID;
	static int p_iMaxID;
	double p_dTotalTime;
    

};

std::ostream& operator << (std::ostream& out, const Vehicle& fVehicle);