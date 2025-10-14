#include "Cross.h"
#include "Road.h"
#include <iostream>
#include <random>
#include <algorithm>

Cross::Cross(const std::string& sName, double dTankstelle)
    : p_sName(sName), p_dTankstelle(dTankstelle)
{
    std::cout << "Cross '" << p_sName << "' created with fuel capacity " << p_dTankstelle << " L" << std::endl;
}

void Cross::vConnect(const std::string& sRoadName, std::shared_ptr<Cross> pEndCross, double dLength)
{
    // Create road connecting to another intersection
    auto road = std::make_shared<Road>(sRoadName, dLength, 
                                       std::shared_ptr<Cross>(this), pEndCross);
    p_pWege[sRoadName] = road;
    
    std::cout << "Connected road '" << sRoadName << "' from " << p_sName 
              << " to " << (pEndCross ? pEndCross->getName() : "unknown") << std::endl;
}

void Cross::vGoIn(std::shared_ptr<Vehicle> pVehicle, double dStartTime)
{
    if (pVehicle) {
        p_pVehicles.push_back(pVehicle);
        std::cout << "Vehicle " << pVehicle->getName() 
                  << " arrived at cross " << p_sName 
                  << " at time " << dStartTime << std::endl;
        
        // If vehicle needs refueling and intersection has gas station
        if (p_dTankstelle > 0) {
            // Refueling logic can be added here
            pVehicle->dTank(20.0); // Refuel 20 liters
            std::cout << "Vehicle " << pVehicle->getName() << " refueled at " << p_sName << std::endl;
        }
    }
}

void Cross::vSimulate()
{
    // Handle vehicles at intersection
    for (auto it = p_pVehicles.begin(); it != p_pVehicles.end();) {
        auto vehicle = *it;
        if (vehicle) {
            // Select next road
            auto nextRoad = pNextRoad(nullptr); // Randomly select road
            if (nextRoad) {
                // Vehicle enters next road
                nextRoad->vGoIn(vehicle);
                it = p_pVehicles.erase(it);
                std::cout << "Vehicle " << vehicle->getName() 
                          << " left cross " << p_sName << " via road" << std::endl;
            } else {
                ++it;
            }
        } else {
            it = p_pVehicles.erase(it);
        }
    }
}

std::shared_ptr<Road> Cross::pNextRoad(std::shared_ptr<Road> /* pCurrRoad */)
{
    if (p_pWege.empty()) {
        return nullptr;
    }
    
    // Simple random selection strategy
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, p_pWege.size() - 1);
    
    auto it = p_pWege.begin();
    std::advance(it, dis(gen));
    
    return it->second;
}

void Cross::vOutput() const
{
    std::cout << "Cross: " << p_sName << std::endl;
    std::cout << "Connected roads: " << p_pWege.size() << std::endl;
    for (const auto& road : p_pWege) {
        std::cout << "  - " << road.first << " (Length: " << road.second->getLength() << " km)" << std::endl;
    }
    std::cout << "Vehicles at cross: " << p_pVehicles.size() << std::endl;
    std::cout << "Fuel station capacity: " << p_dTankstelle << " L" << std::endl;
}

std::string Cross::getName() const
{
    return p_sName;
}

const std::map<std::string, std::shared_ptr<Road>>& Cross::getRoads() const
{
    return p_pWege;
}

std::shared_ptr<Road> Cross::getRoad(const std::string& roadName) const
{
    auto it = p_pWege.find(roadName);
    return (it != p_pWege.end()) ? it->second : nullptr;
}
