#include "Road.h"
#include "Cross.h"
#include <iostream>
#include <algorithm>

Road::Road(const std::string& sName, double dLength, std::shared_ptr<Cross> pStartCross, std::shared_ptr<Cross> pEndCross)
    : p_sName(sName), p_dLength(dLength), p_pStartCross(pStartCross), p_pEndCross(pEndCross)
{
    std::cout << "Road '" << p_sName << "' created with length " << p_dLength << " km" << std::endl;
}

void Road::vGoIn(std::shared_ptr<Vehicle> pVehicle)
{
    if (pVehicle) {
        p_pVehicles.push_back(pVehicle);
        std::cout << "Vehicle " << pVehicle->getName() << " entered road " << p_sName << std::endl;
    }
}

void Road::vGoOut(const Vehicle& vehicle)
{
    auto it = std::find_if(p_pVehicles.begin(), p_pVehicles.end(),
        [&vehicle](const std::weak_ptr<Vehicle>& weak_ptr) {
            if (auto shared_ptr = weak_ptr.lock()) {
                return shared_ptr->getID() == vehicle.getID();
            }
            return false;
        });
    
    if (it != p_pVehicles.end()) {
        std::cout << "Vehicle " << vehicle.getName() << " left road " << p_sName << std::endl;
        p_pVehicles.erase(it);
    }
}

void Road::vSimulate()
{
    // 模拟道路上所有车辆的行为
    for (auto& vehicle : p_pVehicles) {
        if (vehicle) {
            vehicle->vSimulate();
            
            // 检查车辆是否到达道路终点
            if (vehicle->getTotalDistance() >= p_dLength) {
                // 车辆到达终点，需要进入下一个交叉口
                if (p_pEndCross) {
                    // 这里可以添加进入交叉口的逻辑
                    std::cout << "Vehicle " << vehicle->getName() 
                              << " reached end of road " << p_sName << std::endl;
                }
            }
        }
    }
    
    // 清理无效的车辆指针
    p_pVehicles.erase(
        std::remove_if(p_pVehicles.begin(), p_pVehicles.end(),
            [](const std::shared_ptr<Vehicle>& ptr) { return !ptr; }),
        p_pVehicles.end());
}

void Road::vOutput() const
{
    std::cout << "Road: " << p_sName << " (Length: " << p_dLength << " km)" << std::endl;
    std::cout << "Vehicles on road: " << p_pVehicles.size() << std::endl;
    
    for (const auto& vehicle : p_pVehicles) {
        if (vehicle) {
            std::cout << "  - " << vehicle->getName() 
                      << " (Distance: " << vehicle->getTotalDistance() << " km)" << std::endl;
        }
    }
}
