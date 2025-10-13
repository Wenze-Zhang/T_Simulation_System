#pragma once
#include "Vehicle.h"
#include "Road.h"

class RoadEnd : public std::exception{
private:
    Vehicle* p_pVehicle;
    Road* p_pRoad;
public:
    RoadEnd(Vehicle* Vehicle, Road* Road) : p_pVehicle(Vehicle), p_pRoad(Road){
        
    }
    
    const char* what() const noexcept override{
        return "The vehicle has reached the end of the road.";
    }
    

    // read-only access to the private members
    Vehicle* getVehicle() const{
        return p_pVehicle;
    }

    Road* getRoad() const{
        return p_pRoad;
    }
};