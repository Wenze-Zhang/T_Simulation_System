#pragma once
#include "Cross.h"
#include <string>
#include <memory>
#include <map>

class Simulation {
private:
    double dGlobalTime;
    std::map<std::string, std::shared_ptr<Cross>> p_pCrosses;
    
public:
    Simulation() : dGlobalTime(0.0) {
        
    }
    
    // Load traffic network from configuration file
    void vLoadConfig(const std::string& sFileName);
    
    // Save and load simulation state
    void vSave(const std::string& sFileName);
    void vLoad(const std::string& sFileName);
    
    // Run simulation
    void vRun(double dEndTime);
    
    // Add components to simulation
    void vAddCross(std::shared_ptr<Cross> pCross);
    
    // Get global time
    double getGlobalTime() const{
        return dGlobalTime;
    }
};