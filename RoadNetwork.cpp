#include "RoadNetwork.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <unordered_set>
#include <cmath>

// TrafficLight implementation
TrafficLight::TrafficLight(double redDuration, double yellowDuration, double greenDuration)
    : m_state(TrafficLightState::RED), m_timeInCurrentState(0.0),
      m_redDuration(redDuration), m_yellowDuration(yellowDuration), m_greenDuration(greenDuration)
{
}

void TrafficLight::update(double deltaTime)
{
    m_timeInCurrentState += deltaTime;
    
    switch (m_state) {
    case TrafficLightState::RED:
        if (m_timeInCurrentState >= m_redDuration) {
            m_state = TrafficLightState::GREEN;
            m_timeInCurrentState = 0.0;
        }
        break;
    case TrafficLightState::GREEN:
        if (m_timeInCurrentState >= m_greenDuration) {
            m_state = TrafficLightState::YELLOW;
            m_timeInCurrentState = 0.0;
        }
        break;
    case TrafficLightState::YELLOW:
        if (m_timeInCurrentState >= m_yellowDuration) {
            m_state = TrafficLightState::RED;
            m_timeInCurrentState = 0.0;
        }
        break;
    }
}

double TrafficLight::getTimeRemaining() const
{
    switch (m_state) {
    case TrafficLightState::RED:
        return m_redDuration - m_timeInCurrentState;
    case TrafficLightState::GREEN:
        return m_greenDuration - m_timeInCurrentState;
    case TrafficLightState::YELLOW:
        return m_yellowDuration - m_timeInCurrentState;
    }
    return 0.0;
}

// SmartCross implementation
SmartCross::SmartCross(const std::string& sName, double dTankstelle, bool hasLights)
    : Cross(sName, dTankstelle), m_hasTrafficLights(hasLights)
{
    if (m_hasTrafficLights) {
        // Initialize traffic lights for four directions
        m_trafficLights["North"] = TrafficLight(30.0, 3.0, 25.0);
        m_trafficLights["South"] = TrafficLight(30.0, 3.0, 25.0);
        m_trafficLights["East"] = TrafficLight(25.0, 3.0, 30.0);
        m_trafficLights["West"] = TrafficLight(25.0, 3.0, 30.0);
        
        // Set initial state (North-South green, East-West red)
        m_trafficLights["North"].setState(TrafficLightState::GREEN);
        m_trafficLights["South"].setState(TrafficLightState::GREEN);
    }
}

void SmartCross::vSimulate()
{
    if (m_hasTrafficLights) {
        // Update traffic lights
        for (auto& light : m_trafficLights) {
            light.second.update(0.1); // Assume 0.1 second update interval
        }
    }
    
    // Call base class simulation method
    Cross::vSimulate();
}

void SmartCross::addTrafficLight(const std::string& direction, const TrafficLight& light)
{
    m_trafficLights[direction] = light;
}

TrafficLightState SmartCross::getTrafficLightState(const std::string& direction) const
{
    auto it = m_trafficLights.find(direction);
    if (it != m_trafficLights.end()) {
        return it->second.getState();
    }
    return TrafficLightState::GREEN; // Default green light
}

bool SmartCross::canVehiclePass(const std::string& fromDirection) const
{
    if (!m_hasTrafficLights) {
        return true; // No traffic lights, can pass
    }
    
    auto state = getTrafficLightState(fromDirection);
    return state == TrafficLightState::GREEN;
}

// RoadNetwork implementation
RoadNetwork::RoadNetwork()
{
    std::cout << "RoadNetwork created" << std::endl;
}

RoadNetwork::~RoadNetwork()
{
    reset();
}

std::shared_ptr<Cross> RoadNetwork::addCross(const std::string& name, double x, double y, double fuelCapacity)
{
    auto cross = std::make_shared<SmartCross>(name, fuelCapacity);
    m_crosses.push_back(cross);
    std::cout << "Added cross: " << name << " at (" << x << ", " << y << ")" << std::endl;
    return cross;
}

std::shared_ptr<Road> RoadNetwork::addRoad(const std::string& name, 
                                           std::shared_ptr<Cross> startCross, 
                                           std::shared_ptr<Cross> endCross, 
                                           double length)
{
    auto road = std::make_shared<Road>(name, length, startCross, endCross);
    m_roads.push_back(road);
    
    // Connect road to starting intersection
    if (startCross) {
        startCross->vConnect(name, endCross, length);
    }
    
    std::cout << "Added road: " << name << " (Length: " << length << " km)" << std::endl;
    return road;
}

void RoadNetwork::addVehicle(std::shared_ptr<Vehicle> vehicle, std::shared_ptr<Road> startRoad)
{
    if (vehicle && startRoad) {
        m_vehicles.push_back(vehicle);
        startRoad->vGoIn(vehicle);
        std::cout << "Added vehicle " << vehicle->getName() << " to road network" << std::endl;
    }
}

void RoadNetwork::removeVehicle(std::shared_ptr<Vehicle> vehicle)
{
    auto it = std::find(m_vehicles.begin(), m_vehicles.end(), vehicle);
    if (it != m_vehicles.end()) {
        m_vehicles.erase(it);
        std::cout << "Removed vehicle " << vehicle->getName() << " from road network" << std::endl;
    }
}

void RoadNetwork::simulate(double deltaTime)
{
    // Avoid unused parameter warning
    (void)deltaTime;
    
    // Simulate all intersections
    for (auto& cross : m_crosses) {
        cross->vSimulate();
    }
    
    // Simulate all roads
    for (auto& road : m_roads) {
        road->vSimulate();
    }
    
    // Clean up invalid vehicle pointers
    m_vehicles.erase(
        std::remove_if(m_vehicles.begin(), m_vehicles.end(),
            [](const std::shared_ptr<Vehicle>& ptr) { return !ptr; }),
        m_vehicles.end());
}

void RoadNetwork::reset()
{
    m_vehicles.clear();
    m_roads.clear();
    m_crosses.clear();
    std::cout << "Road network reset" << std::endl;
}

void RoadNetwork::loadLayout(const std::string& layoutType)
{
    reset();
    
    if (layoutType == "city") {
        createCityLayout();
    } else if (layoutType == "highway") {
        createHighwayLayout();
    } else if (layoutType == "complex") {
        createComplexLayout();
    } else {
        createCityLayout(); // Default city layout
    }
}

void RoadNetwork::createCityLayout()
{
    std::cout << "Creating city layout..." << std::endl;
    
    // Create a 3x3 city grid
    std::vector<std::vector<std::shared_ptr<Cross>>> grid(3, std::vector<std::shared_ptr<Cross>>(3));
    
    // Create intersections
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::string name = "Cross_" + std::to_string(i) + "_" + std::to_string(j);
            grid[i][j] = addCross(name, i * 200, j * 200, 300.0);
        }
    }
    
    // Create horizontal roads
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j) {
            std::string roadName = "H_Road_" + std::to_string(i) + "_" + std::to_string(j);
            addRoad(roadName, grid[i][j], grid[i][j+1], 1.5);
            
            // Create reverse road
            std::string reverseRoadName = "H_Road_" + std::to_string(i) + "_" + std::to_string(j) + "_Rev";
            addRoad(reverseRoadName, grid[i][j+1], grid[i][j], 1.5);
        }
    }
    
    // Create vertical roads
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::string roadName = "V_Road_" + std::to_string(i) + "_" + std::to_string(j);
            addRoad(roadName, grid[i][j], grid[i+1][j], 1.8);
            
            // Create reverse road
            std::string reverseRoadName = "V_Road_" + std::to_string(i) + "_" + std::to_string(j) + "_Rev";
            addRoad(reverseRoadName, grid[i+1][j], grid[i][j], 1.8);
        }
    }
    
    std::cout << "City layout created with " << m_crosses.size() << " crosses and " << m_roads.size() << " roads" << std::endl;
}

void RoadNetwork::createHighwayLayout()
{
    std::cout << "Creating highway layout..." << std::endl;
    
    // Create highway layout
    auto cross1 = addCross("Highway_Start", 0, 0, 1000.0);
    auto cross2 = addCross("Highway_Junction1", 500, 0, 800.0);
    auto cross3 = addCross("Highway_Junction2", 1000, 0, 800.0);
    auto cross4 = addCross("Highway_End", 1500, 0, 1000.0);
    
    // Main highway
    addRoad("Highway_Main_1", cross1, cross2, 5.0);
    addRoad("Highway_Main_2", cross2, cross3, 5.0);
    addRoad("Highway_Main_3", cross3, cross4, 5.0);
    
    // Side roads
    auto cross5 = addCross("Side_Cross_1", 500, 300, 500.0);
    auto cross6 = addCross("Side_Cross_2", 1000, -300, 500.0);
    
    addRoad("Side_Road_1", cross2, cross5, 3.0);
    addRoad("Side_Road_2", cross3, cross6, 3.0);
    
    std::cout << "Highway layout created" << std::endl;
}

void RoadNetwork::createComplexLayout()
{
    std::cout << "Creating complex layout..." << std::endl;
    
    // Complex layout combining city and highway
    createCityLayout();
    
    // Add additional highway connections
    auto highway_start = addCross("Highway_Entry", -200, 100, 1200.0);
    auto highway_end = addCross("Highway_Exit", 600, 100, 1200.0);
    
    // Connect to city grid
    if (!m_crosses.empty()) {
        addRoad("Highway_Connection_1", highway_start, m_crosses[0], 4.0);
        addRoad("Highway_Connection_2", m_crosses[2], highway_end, 4.0);
    }
    
    std::cout << "Complex layout created" << std::endl;
}

std::vector<std::shared_ptr<Road>> RoadNetwork::findPath(std::shared_ptr<Cross> start, std::shared_ptr<Cross> end)
{
    // Simple BFS path finding algorithm
    std::vector<std::shared_ptr<Road>> path;
    
    if (!start || !end || start == end) {
        return path;
    }
    
    std::queue<std::shared_ptr<Cross>> queue;
    std::unordered_set<std::shared_ptr<Cross>> visited;
    std::map<std::shared_ptr<Cross>, std::shared_ptr<Road>> parentRoad;
    
    queue.push(start);
    visited.insert(start);
    
    while (!queue.empty()) {
        auto current = queue.front();
        queue.pop();
        
        if (current == end) {
            // Reconstruct path
            auto node = end;
            while (parentRoad.find(node) != parentRoad.end()) {
                path.insert(path.begin(), parentRoad[node]);
                // Find the starting intersection of this road
                for (auto& cross : m_crosses) {
                    auto roads = cross->getRoads();
                    for (auto& roadPair : roads) {
                        if (roadPair.second == parentRoad[node]) {
                            node = cross;
                            break;
                        }
                    }
                    if (node != current) break;
                }
            }
            break;
        }
        
        // Explore adjacent intersections
        auto roads = current->getRoads();
        for (auto& roadPair : roads) {
            auto road = roadPair.second;
            auto nextCross = road->getEndCross();
            
            if (nextCross && visited.find(nextCross) == visited.end()) {
                visited.insert(nextCross);
                parentRoad[nextCross] = road;
                queue.push(nextCross);
            }
        }
    }
    
    return path;
}

double RoadNetwork::getAverageSpeed() const
{
    if (m_vehicles.empty()) {
        return 0.0;
    }
    
    double totalSpeed = 0.0;
    for (const auto& vehicle : m_vehicles) {
        totalSpeed += vehicle->dSpeed();
    }
    
    return totalSpeed / m_vehicles.size();
}

int RoadNetwork::getTrafficJamCount() const
{
    int jamCount = 0;
    
    for (const auto& road : m_roads) {
        // Avoid unused variable warning
        (void)road;
        // Simple traffic jam detection: if vehicle density on road is too high
        // Need to access vehicle count on road, may require adding corresponding methods in Road class
    }
    
    return jamCount;
}

void RoadNetwork::printNetworkStatus() const
{
    std::cout << "\n=== Road Network Status ===" << std::endl;
    std::cout << "Crosses: " << m_crosses.size() << std::endl;
    std::cout << "Roads: " << m_roads.size() << std::endl;
    std::cout << "Vehicles: " << m_vehicles.size() << std::endl;
    std::cout << "Average Speed: " << getAverageSpeed() << " km/h" << std::endl;
    
    std::cout << "\nCrosses:" << std::endl;
    for (const auto& cross : m_crosses) {
        cross->vOutput();
        std::cout << std::endl;
    }
    
    std::cout << "Roads:" << std::endl;
    for (const auto& road : m_roads) {
        road->vOutput();
        std::cout << std::endl;
    }
}

// VehicleNavigator implementation
VehicleNavigator::VehicleNavigator(std::shared_ptr<RoadNetwork> network, std::shared_ptr<Vehicle> vehicle)
    : m_network(network), m_vehicle(vehicle), m_currentRoadIndex(0)
{
}

void VehicleNavigator::setDestination(std::shared_ptr<Cross> destination)
{
    // Need to determine vehicle's current position, then plan route
    // Simplified implementation: assume vehicle is at first intersection
    if (!m_network->getCrosses().empty()) {
        auto start = m_network->getCrosses()[0];
        m_currentPath = m_network->findPath(start, destination);
        m_currentRoadIndex = 0;
    }
}

std::shared_ptr<Road> VehicleNavigator::getNextRoad()
{
    if (m_currentRoadIndex < m_currentPath.size()) {
        return m_currentPath[m_currentRoadIndex++];
    }
    return nullptr;
}

bool VehicleNavigator::hasReachedDestination() const
{
    return m_currentRoadIndex >= m_currentPath.size();
}

void VehicleNavigator::updatePosition(double distance)
{
    // Avoid unused parameter warning
    (void)distance;
    
    // Update vehicle position on current path
    // More complex position tracking logic can be added here
}
