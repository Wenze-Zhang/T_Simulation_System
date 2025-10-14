#pragma once
#include "Vehicle.h"
#include "Road.h"

class Behavior{
protected:
    Road* p_pRoad;
    
public:
    Behavior(Road* pRoad) : p_pRoad(pRoad) {

    }
    
    virtual ~Behavior() = default;
    
    virtual double dRoad(Vehicle* pVehicle, double dTimeIntervall) = 0;
    Road* getRoad() const {
        return p_pRoad;
    }
};

class Run : public Behavior {
public:
    Run(Road* pRoad) : Behavior(pRoad) {

    }
    
    double dRoad(Vehicle* pVehicle, double dTimeIntervall) override;
};

class Park : public Behavior {
private:
    double p_dStartTime;
    
public:
    Park(Road* pRoad, double dStartTime) : Behavior(pRoad), p_dStartTime(dStartTime) {

    }
    
    double dRoad(Vehicle* pVehicle, double dTimeIntervall) override;
};