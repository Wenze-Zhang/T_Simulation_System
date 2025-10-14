# 交通仿真系统 (Traffic Simulation System)

**语言**: [English](./README.md) | 中文版

---

## 项目概述

这是一个用C++开发的面向对象交通仿真系统，旨在模拟真实世界中的交通流量、车辆行为和道路网络。该系统采用现代C++特性，支持多种车辆类型、复杂道路网络以及智能交通管理。

## 核心特性

### 🚗 车辆系统
- **多态车辆类型**：支持汽车(Car)和自行车(Bike)
- **智能行为模式**：正常驾驶、激进驾驶、保守驾驶三种行为模式
- **燃料管理**：汽车具有油箱容量和油耗计算功能
- **运算符重载**：支持车辆对象的比较和赋值操作

### 🛣️ 道路网络
- **智能路口**：支持红绿灯控制的智能交叉口
- **多车道道路**：可配置车道数量和限速
- **路径规划**：自动寻找最优路径的导航系统
- **交通密度监控**：实时监测交通拥堵情况

### ⚡ 仿真引擎
- **并行仿真**：支持多线程并行计算，提高仿真性能
- **实时仿真**：基于全局时间的精确仿真
- **状态保存/加载**：支持仿真状态的持久化
- **配置文件支持**：通过配置文件定义复杂的交通网络

### 📊 数据分析
- **交通统计**：车辆数量、平均速度、拥堵统计
- **性能监控**：仿真性能和线程使用情况监控
- **可视化支持**：为图形界面提供数据接口

## 项目结构

```
T_Simulation_System/
├── main.cpp                 # 主程序入口，包含多个演示任务
├── Vehicle.h/cpp           # 车辆基类
├── Car.h/cpp              # 汽车类（继承自Vehicle）
├── Bike.h/cpp             # 自行车类（继承自Vehicle）
├── Road.h/cpp             # 道路类
├── Cross.h/cpp            # 路口类
├── RoadNetwork.h/cpp      # 道路网络管理器
├── RoadEnd.h              # 道路终点类
├── Behavior.h             # 车辆行为策略
├── Simulation.h           # 仿真控制器
└── ParallelSimulation.h   # 并行仿真控制器
```

## 快速开始

### 编译要求
- C++11 或更高版本
- 支持多线程的编译器 (GCC 4.9+, MSVC 2015+, Clang 3.4+)

### 编译方法

在Visual Studio中打开项目并构建



程序启动后会显示交互式菜单，包含以下演示任务：

1. **任务1** - 内存管理演示：展示智能指针的使用
2. **任务1a** - 基础仿真：简单的车辆仿真演示
3. **任务2** - 多态演示：不同车辆类型的多态行为
4. **任务2b** - 交互式仿真：用户自定义车辆参数
5. **任务3** - 运算符重载：车辆对象的比较和赋值

## 核心类说明

### Vehicle（车辆基类）
- 提供车辆的基本属性：名称、最大速度、行驶距离
- 虚函数支持多态：`vSimulate()`, `vOutput()`, `dTank()`
- 运算符重载：`<`, `=`, `<<`

### Car（汽车类）
- 继承自Vehicle，添加燃料系统
- 属性：油耗、油箱容量、当前油量
- 支持加油操作和燃料消耗计算

### Bike（自行车类）
- 继承自Vehicle，无燃料系统
- 默认最大速度25 km/h
- 无油耗，适合短距离出行仿真

### RoadNetwork（道路网络）
- 管理整个交通网络的拓扑结构
- 支持预定义网络布局：城市、高速公路、复杂网络
- 提供路径规划和交通统计功能

### SmartCross（智能路口）
- 继承自Cross，添加红绿灯控制
- 支持多方向交通灯管理
- 智能交通流量控制

## 使用示例

### 创建简单仿真
```cpp
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"

// 创建车辆
auto car = make_unique<Car>("BMW", 120, 8.5, 60);
auto bike = make_unique<Bike>("Mountain Bike", 25);

// 运行仿真
for(double time = 0; time <= 10; time += 0.1) {
    car->vSimulate();
    bike->vSimulate();
    
    car->vOutput();
    bike->vOutput();
}
```

### 创建道路网络
```cpp
#include "RoadNetwork.h"

RoadNetwork network;

// 创建路口
auto cross1 = network.addCross("市中心", 0, 0, 1000);
auto cross2 = network.addCross("商业区", 100, 0, 800);

// 创建道路
auto road = network.addRoad("主干道", cross1, cross2, 5000);

// 添加车辆到网络
auto vehicle = make_shared<Car>("出租车", 80);
network.addVehicle(vehicle, road);

// 运行网络仿真
network.simulate(0.1);
```

## 高级特性

### 并行仿真
```cpp
#include "ParallelSimulation.h"

ParallelSimulation sim(4); // 使用4个线程
sim.startParallelSimulation();
sim.vRun(100.0); // 运行100秒仿真
```

### 自定义行为模式
```cpp
#include "Behavior.h"

// 为车辆设置激进驾驶行为
auto aggressiveBehavior = make_shared<AggressiveBehavior>();
// 应用到车辆仿真逻辑中
```

## 扩展功能

### 支持的网络布局
- **城市布局**：包含多个路口和红绿灯的城市道路网
- **高速公路布局**：长距离、高速度的公路网络
- **复杂布局**：混合城市和高速公路的复杂网络

### 交通统计
- 实时车辆数量统计
- 平均行驶速度计算
- 交通拥堵检测和计数
- 车辆出入口统计

## 技术特点

### 面向对象设计
- 使用继承和多态实现车辆类型扩展
- 策略模式实现不同驾驶行为
- 观察者模式用于交通状态监控

### 现代C++特性
- 智能指针管理内存安全
- STL容器优化数据结构
- 多线程支持并行计算
- RAII原则确保资源管理

### 性能优化
- 多线程并行仿真提高计算效率
- 智能缓存减少重复计算
- 优化的数据结构提高访问速度

## 未来发展

### 计划功能
- [ ] 图形用户界面(Qt)
- [ ] 更多车辆类型（公交车、卡车等）
- [ ] 天气和环境因素仿真
- [ ] 交通事故仿真

