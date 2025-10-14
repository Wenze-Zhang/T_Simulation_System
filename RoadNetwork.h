#pragma once

#include "Road.h"
#include "Cross.h"
#include "Vehicle.h"
#include <memory>
#include <vector>
#include <map>
#include <string>

// Traffic light states
enum class TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

// Traffic light class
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

// Smart intersection class (with traffic lights)
class SmartCross : public Cross {
private:
    std::map<std::string, TrafficLight> m_trafficLights; // Traffic lights for each direction
    bool m_hasTrafficLights;

public:
    SmartCross(const std::string& sName, double dTankstelle = 500.0, bool hasLights = true);
    
    void vSimulate() override;
    void addTrafficLight(const std::string& direction, const TrafficLight& light);
    TrafficLightState getTrafficLightState(const std::string& direction) const;
    bool canVehiclePass(const std::string& fromDirection) const;
};

// Road network manager
class RoadNetwork {
private:
    std::vector<std::shared_ptr<Cross>> m_crosses;
    std::vector<std::shared_ptr<Road>> m_roads;
    std::vector<std::shared_ptr<Vehicle>> m_vehicles;
    
    // Predefined network layouts
    void createCityLayout();
    void createHighwayLayout();
    void createComplexLayout();

public:
    RoadNetwork();
    ~RoadNetwork();
    
    // Network construction
    std::shared_ptr<Cross> addCross(const std::string& name, double x, double y, double fuelCapacity = 500.0);
    std::shared_ptr<Road> addRoad(const std::string& name, 
                                  std::shared_ptr<Cross> startCross, 
                                  std::shared_ptr<Cross> endCross, 
                                  double length);
    
    // Vehicle management
    void addVehicle(std::shared_ptr<Vehicle> vehicle, std::shared_ptr<Road> startRoad);
    void removeVehicle(std::shared_ptr<Vehicle> vehicle);
    
    // Simulation control
    void simulate(double deltaTime);
    void reset();
    
    // Network layout
    void loadLayout(const std::string& layoutType);
    
    // Get network information
    const std::vector<std::shared_ptr<Cross>>& getCrosses() const { return m_crosses; }
    const std::vector<std::shared_ptr<Road>>& getRoads() const { return m_roads; }
    const std::vector<std::shared_ptr<Vehicle>>& getVehicles() const { return m_vehicles; }
    
    // Path planning
    std::vector<std::shared_ptr<Road>> findPath(std::shared_ptr<Cross> start, std::shared_ptr<Cross> end);
    
    // Statistical information
    int getTotalVehicles() const { return m_vehicles.size(); }
    double getAverageSpeed() const;
    int getTrafficJamCount() const;
    
    // Output network status
    void printNetworkStatus() const;
};

// Vehicle navigation system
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
