#pragma once
#include "Vehicle.h"
#include <memory>
#include <vector>

class Cross;

class Road{
private:
    std::string p_sName;                             // 道路名称
    double p_dLength;                                // 道路长度
    std::shared_ptr<Cross> p_pStartCross;            // 起点交叉路口
    std::shared_ptr<Cross> p_pEndCross;              // 终点交叉路口
    std::vector<std::shared_ptr<Vehicle>> p_pVehicles; // 道路上的车辆

public:
    Road(const std::string& sName, double dLength, std::shared_ptr<Cross> pStartCross, std::shared_ptr<Cross> pEndCross);
    
    virtual ~Road() = default;
    
    // 车辆进入和离开道路
    void vGoIn(std::shared_ptr<Vehicle> pVehicle);
    void vGoOut(const Vehicle& Vehicle);
    
    // 模拟道路上的车辆行为
    void vSimulate();
    
    // 获取道路信息
    double getLength() const {
        return p_dLength; 
    }
    std::shared_ptr<Cross> getEndCross() const{
        return p_pEndCross;
    }
    
    // 显示道路状态
    void vOutput() const;
};