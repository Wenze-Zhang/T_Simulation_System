#pragma once
#include "Road.h"
#include <memory>
#include <map>

class Cross{
private:
    std::string p_sName; // 交叉路口名称
    std::map<std::string, std::shared_ptr<Road>> p_pWege; // 连接的道路
    std::vector<std::shared_ptr<Vehicle>> p_pVehicles;    // 交叉路口的车辆
    double p_dTankstelle;               // 加油站容量

public:
    Cross(const std::string& sName, double dTankstelle = 500.0);
    
    virtual ~Cross() = default;
    
    // 连接道路到交叉路口
    void vConnect(const std::string& sName, std::shared_ptr<Cross> pEndCross, double dLength);
    
    // 处理车辆到达
    void vGoIn(std::shared_ptr<Cross> pVehicle, double dStartTime);
    
    // 模拟交叉路口行为
    void vSimulate();
    
    // 选择下一条路
    std::shared_ptr<Road> pNextRoad(std::shared_ptr<Road> pCurrRoad);
    
    // 显示交叉路口状态
    void vOutput() const;
};