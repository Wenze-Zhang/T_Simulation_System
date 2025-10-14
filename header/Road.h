#pragma once
#include "Vehicle.h"
#include <memory>
#include <vector>

class Cross;

class Road{
private:
    std::string p_sName;                                   // road name
    double p_dLength;                                      // road length
    std::shared_ptr<Cross> p_pStartCross;                  // cross start
    std::shared_ptr<Cross> p_pEndCross;                   // cross end
    std::vector<std::shared_ptr<Vehicle>> p_pVehicles;     // vehicls on the road

public:
    Road(const std::string& sName, double dLength, std::shared_ptr<Cross> pStartCross, std::shared_ptr<Cross> pEndCross);
    
    virtual ~Road() = default;
    
    // The vehicles enter and leave the road
    void vGoIn(std::shared_ptr<Vehicle> pVehicle);
    void vGoOut(const Vehicle& Vehicle);
    
    // simulate the behavior of vehicles
    void vSimulate();
    
    double getLength() const {
        return p_dLength; 
    }
    std::shared_ptr<Cross> getEndCross() const{
        return p_pEndCross;
    }
    
    // return the current state of road
    void vOutput() const;
};