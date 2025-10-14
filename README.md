# Traffic Simulation System

**Language**: English | [中文版 (Chinese)](./README_zh.md)

---

## Project Overview

This is an object-oriented traffic simulation system developed in C++, designed to simulate real-world traffic flow, vehicle behavior, and road networks. The system leverages modern C++ features and supports multiple vehicle types, complex road networks, and intelligent traffic management.

## Core Features

### 🚗 Vehicle System
- **Polymorphic Vehicle Types**: Supports Cars and Bikes with distinct behaviors
- **Intelligent Behavior Patterns**: Normal, aggressive, and conservative driving modes
- **Fuel Management**: Cars feature tank capacity and fuel consumption calculations
- **Operator Overloading**: Support for vehicle object comparison and assignment operations

### 🛣️ Road Network
- **Smart Intersections**: Intelligent crossroads with traffic light control
- **Multi-lane Roads**: Configurable lane count and speed limits
- **Path Planning**: Automatic optimal route finding navigation system
- **Traffic Density Monitoring**: Real-time traffic congestion detection

### ⚡ Simulation Engine
- **Parallel Simulation**: Multi-threaded parallel computing for enhanced performance
- **Real-time Simulation**: Precise simulation based on global time
- **State Persistence**: Save/load simulation states
- **Configuration File Support**: Define complex traffic networks through configuration files

### 📊 Data Analytics
- **Traffic Statistics**: Vehicle count, average speed, congestion statistics
- **Performance Monitoring**: Simulation performance and thread usage monitoring
- **Visualization Support**: Data interfaces for graphical user interfaces

## Project Structure

```
T_Simulation_System/
├── main.cpp                 # Main program entry with multiple demo tasks
├── Vehicle.h/cpp           # Base vehicle class
├── Car.h/cpp              # Car class (inherits from Vehicle)
├── Bike.h/cpp             # Bike class (inherits from Vehicle)
├── Road.h/cpp             # Road class
├── Cross.h/cpp            # Intersection class
├── RoadNetwork.h/cpp      # Road network manager
├── RoadEnd.h              # Road endpoint class
├── Behavior.h             # Vehicle behavior strategies
├── Simulation.h           # Simulation controller
└── ParallelSimulation.h   # Parallel simulation controller
```

## Quick Start

### Compilation Requirements
- C++11 or higher
- Multi-threading capable compiler (GCC 4.9+, MSVC 2015+, Clang 3.4+)

### Build Instructions
```bash
# Using g++
g++ -std=c++11 -pthread *.cpp -o traffic_simulation

# Or using Visual Studio
# Open project in Visual Studio and build
```

### Running the Program
```bash
./traffic_simulation
```

The program displays an interactive menu with the following demo tasks:

1. **Mission 1** - Memory Management Demo: Showcases smart pointer usage
2. **Mission 1a** - Basic Simulation: Simple vehicle simulation demonstration
3. **Mission 2** - Polymorphism Demo: Polymorphic behavior of different vehicle types
4. **Mission 2b** - Interactive Simulation: User-defined vehicle parameters
5. **Mission 3** - Operator Overloading: Vehicle object comparison and assignment

## Core Classes

### Vehicle (Base Vehicle Class)
- Provides basic vehicle attributes: name, maximum speed, travel distance
- Virtual functions for polymorphism: `vSimulate()`, `vOutput()`, `dTank()`
- Operator overloading: `<`, `=`, `<<`

### Car (Car Class)
- Inherits from Vehicle, adds fuel system
- Properties: fuel consumption, tank capacity, current fuel level
- Supports refueling operations and fuel consumption calculations

### Bike (Bike Class)
- Inherits from Vehicle, no fuel system
- Default maximum speed of 25 km/h
- No fuel consumption, suitable for short-distance travel simulation

### RoadNetwork (Road Network)
- Manages the topology of the entire traffic network
- Supports predefined network layouts: city, highway, complex networks
- Provides path planning and traffic statistics functionality

### SmartCross (Smart Intersection)
- Inherits from Cross, adds traffic light control
- Supports multi-directional traffic light management
- Intelligent traffic flow control

## Usage Examples

### Creating Simple Simulation
```cpp
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"

// Create vehicles
auto car = make_unique<Car>("BMW", 120, 8.5, 60);
auto bike = make_unique<Bike>("Mountain Bike", 25);

// Run simulation
for(double time = 0; time <= 10; time += 0.1) {
    car->vSimulate();
    bike->vSimulate();
    
    car->vOutput();
    bike->vOutput();
}
```

### Creating Road Network
```cpp
#include "RoadNetwork.h"

RoadNetwork network;

// Create intersections
auto cross1 = network.addCross("Downtown", 0, 0, 1000);
auto cross2 = network.addCross("Business District", 100, 0, 800);

// Create road
auto road = network.addRoad("Main Street", cross1, cross2, 5000);

// Add vehicle to network
auto vehicle = make_shared<Car>("Taxi", 80);
network.addVehicle(vehicle, road);

// Run network simulation
network.simulate(0.1);
```

## Advanced Features

### Parallel Simulation
```cpp
#include "ParallelSimulation.h"

ParallelSimulation sim(4); // Use 4 threads
sim.startParallelSimulation();
sim.vRun(100.0); // Run 100-second simulation
```

### Custom Behavior Patterns
```cpp
#include "Behavior.h"

// Set aggressive driving behavior for vehicle
auto aggressiveBehavior = make_shared<AggressiveBehavior>();
// Apply to vehicle simulation logic
```

## Extended Functionality

### Supported Network Layouts
- **City Layout**: Urban road networks with multiple intersections and traffic lights
- **Highway Layout**: Long-distance, high-speed highway networks
- **Complex Layout**: Mixed urban and highway complex networks

### Traffic Statistics
- Real-time vehicle count statistics
- Average driving speed calculations
- Traffic congestion detection and counting
- Vehicle entry/exit statistics

## Technical Features

### Object-Oriented Design
- Uses inheritance and polymorphism for vehicle type extension
- Strategy pattern for different driving behaviors
- Observer pattern for traffic state monitoring

### Modern C++ Features
- Smart pointers for memory safety
- STL containers for optimized data structures
- Multi-threading support for parallel computing
- RAII principles for resource management

### Performance Optimization
- Multi-threaded parallel simulation for improved computational efficiency
- Intelligent caching to reduce redundant calculations
- Optimized data structures for faster access

## Future Development

### Planned Features
- [ ] Graphical User Interface (GUI)
- [ ] Real-time 3D visualization
- [ ] Machine learning-driven intelligent traffic optimization
- [ ] Network communication for distributed simulation
- [ ] More vehicle types (buses, trucks, etc.)
- [ ] Weather and environmental factor simulation
- [ ] Traffic accident simulation

### Extension Directions
- **Intelligent Transportation Systems**: Integrate AI algorithms for traffic flow optimization
- **Big Data Analytics**: Support large-scale traffic data processing
- **Cloud Computing**: Support cloud-based distributed simulation
- **IoT Integration**: Connect with real traffic equipment

## Contributing

Issues and Pull Requests are welcome to improve the project!

### Development Environment Setup
1. Clone the project locally
2. Ensure C++11 compilation environment
3. Run tests to ensure functionality
4. Maintain consistent code style before submitting

### Code Standards
- Use camelCase naming convention
- Add appropriate comments
- Follow RAII principles
- Prefer smart pointers

## License

This project is licensed under the MIT License. See LICENSE file for details.

## Contact

For questions or suggestions, please contact via:
- Submit GitHub Issues
- Email project maintainers

---

*This project is a traffic simulation system for educational and research purposes, demonstrating the application of modern C++ in complex system modeling.*