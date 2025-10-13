#pragma once

#include "Road.h"
#include "Cross.h"
#include "Vehicle.h"
#include <memory>
#include <vector>
#include <map>
#include <string>

// 交通信号灯状态
enum class TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

// 交通信号灯类
class TrafficLight {
private:
    TrafficLightState m_state;
    double m_timeInCurrentState;
    double m_redDuration;
    double m_yellowDuration;
    double m_greenDuration;

public:
    TrafficLight(double redDuration = 30.0, double yellowDuration = 3.0, double greenDuration = 25.0);
    
    void update(double deltaTime);
    TrafficLightState getState() const { return m_state; }
    double getTimeRemaining() const;
    void setState(TrafficLightState state) { m_state = state; m_timeInCurrentState = 0.0; }
};

// 智能交叉口类（带交通信号灯）
class SmartCross : public Cross {
private:
    std::map<std::string, TrafficLight> m_trafficLights; // 每个方向的信号灯
    bool m_hasTrafficLights;

public:
    SmartCross(const std::string& sName, double dTankstelle = 500.0, bool hasLights = true);
    
    void vSimulate() override;
    void addTrafficLight(const std::string& direction, const TrafficLight& light);
    TrafficLightState getTrafficLightState(const std::string& direction) const;
    bool canVehiclePass(const std::string& fromDirection) const;
};

// 道路网络管理器
class RoadNetwork {
private:
    std::vector<std::shared_ptr<Cross>> m_crosses;
    std::vector<std::shared_ptr<Road>> m_roads;
    std::vector<std::shared_ptr<Vehicle>> m_vehicles;
    
    // 预定义的网络布局
    void createCityLayout();
    void createHighwayLayout();
    void createComplexLayout();

public:
    RoadNetwork();
    ~RoadNetwork();
    
    // 网络构建
    std::shared_ptr<Cross> addCross(const std::string& name, double x, double y, double fuelCapacity = 500.0);
    std::shared_ptr<Road> addRoad(const std::string& name, 
                                  std::shared_ptr<Cross> startCross, 
                                  std::shared_ptr<Cross> endCross, 
                                  double length);
    
    // 车辆管理
    void addVehicle(std::shared_ptr<Vehicle> vehicle, std::shared_ptr<Road> startRoad);
    void removeVehicle(std::shared_ptr<Vehicle> vehicle);
    
    // 仿真控制
    void simulate(double deltaTime);
    void reset();
    
    // 网络布局
    void loadLayout(const std::string& layoutType);
    
    // 获取网络信息
    const std::vector<std::shared_ptr<Cross>>& getCrosses() const { return m_crosses; }
    const std::vector<std::shared_ptr<Road>>& getRoads() const { return m_roads; }
    const std::vector<std::shared_ptr<Vehicle>>& getVehicles() const { return m_vehicles; }
    
    // 路径规划
    std::vector<std::shared_ptr<Road>> findPath(std::shared_ptr<Cross> start, std::shared_ptr<Cross> end);
    
    // 统计信息
    int getTotalVehicles() const { return m_vehicles.size(); }
    double getAverageSpeed() const;
    int getTrafficJamCount() const;
    
    // 输出网络状态
    void printNetworkStatus() const;
};

// 车辆导航系统
class VehicleNavigator {
private:
    std::shared_ptr<RoadNetwork> m_network;
    std::shared_ptr<Vehicle> m_vehicle;
    std::vector<std::shared_ptr<Road>> m_currentPath;
    size_t m_currentRoadIndex;

public:
    VehicleNavigator(std::shared_ptr<RoadNetwork> network, std::shared_ptr<Vehicle> vehicle);
    
    void setDestination(std::shared_ptr<Cross> destination);
    std::shared_ptr<Road> getNextRoad();
    bool hasReachedDestination() const;
    void updatePosition(double distance);
};
