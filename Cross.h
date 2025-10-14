#pragma once
#include "Road.h"
#include <memory>
#include <map>

class Cross{
private:
    std::string p_sName; // intersection name
    std::map<std::string, std::shared_ptr<Road>> p_pWege; // connected roads
    std::vector<std::shared_ptr<Vehicle>> p_pVehicles;    // vehicles at intersection
    double p_dTankstelle;               // gas station capacity

public:
    Cross(const std::string& sName, double dTankstelle = 500.0);
    
    virtual ~Cross() = default;
    
    // Connect road to intersection
    void vConnect(const std::string& sName, std::shared_ptr<Cross> pEndCross, double dLength);
    
    // Handle vehicle arrival
    void vGoIn(std::shared_ptr<Vehicle> pVehicle, double dStartTime);
    
    // Simulate intersection behavior
    virtual void vSimulate();
    
    // Select next road
    std::shared_ptr<Road> pNextRoad(std::shared_ptr<Road> pCurrRoad);
    
    // Display intersection status
    void vOutput() const;
    
    // Get intersection name
    std::string getName() const;
    
    // Get all connected roads
    const std::map<std::string, std::shared_ptr<Road>>& getRoads() const;
    
    // Get specific road by name
    std::shared_ptr<Road> getRoad(const std::string& roadName) const;
};