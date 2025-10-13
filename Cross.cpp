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
    // 创建连接到另一个交叉口的道路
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
        
        // 如果车辆需要加油且交叉口有加油站
        if (p_dTankstelle > 0) {
            // 这里可以添加加油逻辑
            pVehicle->dTank(20.0); // 加20升油
            std::cout << "Vehicle " << pVehicle->getName() << " refueled at " << p_sName << std::endl;
        }
    }
}

void Cross::vSimulate()
{
    // 处理交叉口的车辆
    for (auto it = p_pVehicles.begin(); it != p_pVehicles.end();) {
        auto vehicle = *it;
        if (vehicle) {
            // 选择下一条道路
            auto nextRoad = pNextRoad(nullptr); // 随机选择道路
            if (nextRoad) {
                // 车辆进入下一条道路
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
    
    // 简单的随机选择策略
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
