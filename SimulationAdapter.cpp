#include "SimulationAdapter.h"
#include <QRandomGenerator>
#include <QDebug>
#include <algorithm>
#include <cmath>

SimulationAdapter::SimulationAdapter(QObject *parent)
    : QObject(parent)
    , m_isRunning(false)
    , m_simulationTime(0.0)
    , m_simulationSpeed(1.0)
    , m_currentMission(MissionType::Mission1a)
    , m_roadNetwork(std::make_shared<RoadNetwork>())
    , m_useRoadNetwork(false)
    , m_simulationTimer(new QTimer(this))
    , m_carCounter(0)
    , m_bikeCounter(0)
{
    // 连接仿真定时器
    connect(m_simulationTimer, &QTimer::timeout, this, &SimulationAdapter::updateSimulation);
    
    // 设置定时器间隔（毫秒）
    m_simulationTimer->setInterval(static_cast<int>(SIMULATION_STEP * 1000));
    
    // 初始化默认任务
    initializeMission(m_currentMission);
}

SimulationAdapter::~SimulationAdapter()
{
    clearAllVehicles();
}

void SimulationAdapter::startSimulation()
{
    if (!m_isRunning) {
        m_isRunning = true;
        m_simulationTimer->start();
        emit simulationStateChanged(true);
        qDebug() << "仿真已启动";
    }
}

void SimulationAdapter::pauseSimulation()
{
    if (m_isRunning) {
        m_isRunning = false;
        m_simulationTimer->stop();
        emit simulationStateChanged(false);
        qDebug() << "仿真已暂停";
    }
}

void SimulationAdapter::resetSimulation()
{
    pauseSimulation();
    m_simulationTime = 0.0;
    
    // 重置所有车辆状态
    for (auto& vehicle : m_vehicles) {
        (void)vehicle; // 避免未使用变量警告
        // 这里可以添加重置车辆状态的逻辑
    }
    
    // 重置车辆位置
    for (size_t i = 0; i < m_vehiclePositions.size(); ++i) {
        m_vehiclePositions[i] = -ROAD_LENGTH / 2.0 + (i * 100.0);
    }
    
    emit simulationTimeUpdated(m_simulationTime);
    emit vehicleDataUpdated();
    qDebug() << "仿真已重置";
}

void SimulationAdapter::setSimulationSpeed(double speed)
{
    m_simulationSpeed = qBound(0.1, speed, 10.0);
    
    // 更新定时器间隔
    int newInterval = static_cast<int>(SIMULATION_STEP * 1000 / m_simulationSpeed);
    m_simulationTimer->setInterval(newInterval);
    
    qDebug() << "仿真速度设置为:" << m_simulationSpeed << "x";
}

void SimulationAdapter::setCurrentMission(MissionType mission)
{
    if (m_currentMission != mission) {
        pauseSimulation();
        m_currentMission = mission;
        initializeMission(mission);
    }
}

void SimulationAdapter::initializeMission(MissionType mission)
{
    clearAllVehicles();
    m_simulationTime = 0.0;
    
    switch (mission) {
    case MissionType::Mission1:
        initializeMission1();
        break;
    case MissionType::Mission1a:
        initializeMission1a();
        break;
    case MissionType::Mission2:
        initializeMission2();
        break;
    case MissionType::Mission2b:
        initializeMission2b();
        break;
    case MissionType::Mission3:
        initializeMission3();
        break;
    case MissionType::Mission4:
        initializeMission4();
        break;
    case MissionType::Mission5:
        initializeMission5();
        break;
    case MissionType::Mission6:
        initializeMission6();
        break;
    }
    
    emit vehicleDataUpdated();
    emit simulationTimeUpdated(m_simulationTime);
}

void SimulationAdapter::addVehicle(const QString& name, const QString& type, double maxSpeed)
{
    std::unique_ptr<Vehicle> vehicle;
    
    if (type == "Car") {
        vehicle = std::make_unique<Car>(name.toStdString(), maxSpeed);
        m_carCounter++;
    } else if (type == "Bike") {
        vehicle = std::make_unique<Bike>(name.toStdString(), maxSpeed);
        m_bikeCounter++;
    } else {
        qWarning() << "未知的车辆类型:" << type;
        return;
    }
    
    if (vehicle) {
        m_vehicles.push_back(std::move(vehicle));
        
        // 为新车辆设置初始位置
        double initialPos = -ROAD_LENGTH / 2.0 + (m_vehicles.size() - 1) * 80.0;
        m_vehiclePositions.push_back(initialPos);
        
        emit vehicleDataUpdated();
        qDebug() << "添加了车辆:" << name << "类型:" << type;
    }
}

void SimulationAdapter::removeLastVehicle()
{
    if (!m_vehicles.empty()) {
        QString name = QString::fromStdString(m_vehicles.back()->getName());
        m_vehicles.pop_back();
        m_vehiclePositions.pop_back();
        
        emit vehicleDataUpdated();
        qDebug() << "移除了车辆:" << name;
    }
}

void SimulationAdapter::clearAllVehicles()
{
    m_vehicles.clear();
    m_vehiclePositions.clear();
    m_carCounter = 0;
    m_bikeCounter = 0;
    emit vehicleDataUpdated();
}

std::vector<VehicleDisplayInfo> SimulationAdapter::getVehicleDisplayInfo() const
{
    std::vector<VehicleDisplayInfo> displayInfo;
    
    for (size_t i = 0; i < m_vehicles.size(); ++i) {
        const auto& vehicle = m_vehicles[i];
        VehicleDisplayInfo info;
        
        info.name = QString::fromStdString(vehicle->getName());
        
        // 确定车辆类型
        if (dynamic_cast<const Car*>(vehicle.get())) {
            info.type = "Car";
        } else if (dynamic_cast<const Bike*>(vehicle.get())) {
            info.type = "Bike";
        } else {
            info.type = "Vehicle";
        }
        
        // 设置位置（如果有位置信息）
        if (i < m_vehiclePositions.size()) {
            info.x = m_vehiclePositions[i];
            info.y = 0; // 在道路中心线上
        } else {
            info.x = 0;
            info.y = 0;
        }
        
        info.speed = vehicle->dSpeed();
        info.distance = vehicle->getTotalDistance();
        info.fuel = 100.0; // 默认燃料百分比，可以根据实际情况调整
        info.isSelected = false;
        info.color = getVehicleColor(info.type, static_cast<int>(i));
        
        displayInfo.push_back(info);
    }
    
    return displayInfo;
}

QString SimulationAdapter::getVehicleInfo(int index) const
{
    if (index < 0 || index >= static_cast<int>(m_vehicles.size())) {
        return QString();
    }
    
    const auto& vehicle = m_vehicles[index];
    QString type = dynamic_cast<const Car*>(vehicle.get()) ? "汽车" : "自行车";
    
    return QString("名称: %1\n类型: %2\n速度: %3 km/h\n总距离: %4 km")
           .arg(QString::fromStdString(vehicle->getName()))
           .arg(type)
           .arg(vehicle->dSpeed(), 0, 'f', 1)
           .arg(vehicle->getTotalDistance() / 1000.0, 0, 'f', 2);
}

void SimulationAdapter::updateSimulation()
{
    if (!m_isRunning) return;
    
    m_simulationTime += SIMULATION_STEP;
    
    if (m_useRoadNetwork) {
        // 使用道路网络仿真
        m_roadNetwork->simulate(SIMULATION_STEP);
    } else {
        // 传统单道路仿真
        // 更新所有车辆
        for (size_t i = 0; i < m_vehicles.size(); ++i) {
            auto& vehicle = m_vehicles[i];
            
            // 调用车辆的仿真方法
            vehicle->vSimulate();
            
            // 更新车辆位置
            if (i < m_vehiclePositions.size()) {
                double speed = vehicle->dSpeed(); // km/h
                double speedMs = speed / 3.6;     // 转换为 m/s
                m_vehiclePositions[i] += speedMs * SIMULATION_STEP;
                
                // 如果车辆到达道路末端，重新开始
                if (m_vehiclePositions[i] > ROAD_LENGTH / 2.0) {
                    m_vehiclePositions[i] = -ROAD_LENGTH / 2.0;
                }
            }
        }
    }
    
    // 检查任务完成条件
    checkMissionCompletion();
    
    emit simulationTimeUpdated(m_simulationTime);
    emit vehicleDataUpdated();
}

void SimulationAdapter::initializeMission1()
{
    // Mission 1: 内存管理演示
    addVehicle("智能汽车1", "Car", 80.0);
    addVehicle("智能汽车2", "Car", 90.0);
    qDebug() << "初始化任务1: 内存管理演示";
}

void SimulationAdapter::initializeMission1a()
{
    // Mission 1a: 基础仿真
    addVehicle("汽车A", "Car", 85.0);
    addVehicle("自行车B", "Bike", 25.0);
    addVehicle("汽车C", "Car", 75.0);
    qDebug() << "初始化任务1a: 基础仿真";
}

void SimulationAdapter::initializeMission2()
{
    // Mission 2: 多态演示
    addVehicle("多态汽车1", "Car", 100.0);
    addVehicle("多态自行车1", "Bike", 30.0);
    addVehicle("多态汽车2", "Car", 95.0);
    addVehicle("多态自行车2", "Bike", 28.0);
    qDebug() << "初始化任务2: 多态演示";
}

void SimulationAdapter::initializeMission2b()
{
    // Mission 2b: 交互式仿真
    addVehicle("交互汽车", "Car", 70.0);
    addVehicle("交互自行车", "Bike", 20.0);
    qDebug() << "初始化任务2b: 交互式仿真 - 可以动态添加车辆";
}

void SimulationAdapter::initializeMission3()
{
    // Mission 3: 操作符重载演示
    addVehicle("操作符汽车1", "Car", 80.0);
    addVehicle("操作符汽车2", "Car", 85.0);
    addVehicle("操作符自行车", "Bike", 25.0);
    qDebug() << "初始化任务3: 操作符重载演示";
}

QColor SimulationAdapter::getVehicleColor(const QString& type, int index) const
{
    QList<QColor> carColors = {
        QColor(255, 100, 100),  // 红色
        QColor(100, 100, 255),  // 蓝色
        QColor(100, 255, 100),  // 绿色
        QColor(255, 255, 100),  // 黄色
        QColor(255, 100, 255),  // 紫色
    };
    
    QList<QColor> bikeColors = {
        QColor(255, 150, 50),   // 橙色
        QColor(50, 255, 150),   // 青绿色
        QColor(150, 50, 255),   // 紫蓝色
        QColor(255, 50, 150),   // 粉红色
        QColor(150, 255, 50),   // 黄绿色
    };
    
    if (type == "Car") {
        return carColors[index % carColors.size()];
    } else if (type == "Bike") {
        return bikeColors[index % bikeColors.size()];
    }
    
    return QColor(128, 128, 128); // 默认灰色
}

void SimulationAdapter::updateVehiclePositions()
{
    // 这个方法可以用于更复杂的位置更新逻辑
    // 目前在updateSimulation()中处理
}

void SimulationAdapter::checkMissionCompletion()
{
    // 检查任务完成条件
    if (m_simulationTime > 60.0) { // 60秒后完成
        QString result = QString("任务完成！仿真时间: %1 秒，车辆数量: %2")
                         .arg(m_simulationTime, 0, 'f', 1)
                         .arg(m_vehicles.size());
        emit missionCompleted(result);
    }
}

void SimulationAdapter::initializeMission4()
{
    // Mission 4: 城市道路网络仿真
    m_useRoadNetwork = true;
    m_roadNetwork->loadLayout("city");
    
    // 在网络中添加一些车辆
    auto roads = m_roadNetwork->getRoads();
    if (!roads.empty()) {
        for (int i = 0; i < 8; ++i) {
            auto vehicle = std::make_unique<Car>(QString("城市汽车%1").arg(i+1).toStdString(), 60.0 + i * 5);
            auto sharedVehicle = std::shared_ptr<Vehicle>(vehicle.release());
            m_roadNetwork->addVehicle(sharedVehicle, roads[i % roads.size()]);
        }
        
        for (int i = 0; i < 4; ++i) {
            auto vehicle = std::make_unique<Bike>(QString("城市自行车%1").arg(i+1).toStdString(), 20.0 + i * 3);
            auto sharedVehicle = std::shared_ptr<Vehicle>(vehicle.release());
            m_roadNetwork->addVehicle(sharedVehicle, roads[i % roads.size()]);
        }
    }
    
    qDebug() << "初始化任务4: 城市道路网络仿真";
}

void SimulationAdapter::initializeMission5()
{
    // Mission 5: 高速公路网络仿真
    m_useRoadNetwork = true;
    m_roadNetwork->loadLayout("highway");
    
    // 在高速公路网络中添加车辆
    auto roads = m_roadNetwork->getRoads();
    if (!roads.empty()) {
        for (int i = 0; i < 10; ++i) {
            auto vehicle = std::make_unique<Car>(QString("高速汽车%1").arg(i+1).toStdString(), 100.0 + i * 10);
            auto sharedVehicle = std::shared_ptr<Vehicle>(vehicle.release());
            m_roadNetwork->addVehicle(sharedVehicle, roads[i % roads.size()]);
        }
    }
    
    qDebug() << "初始化任务5: 高速公路网络仿真";
}

void SimulationAdapter::initializeMission6()
{
    // Mission 6: 复杂道路网络仿真
    m_useRoadNetwork = true;
    m_roadNetwork->loadLayout("complex");
    
    // 在复杂网络中添加各种车辆
    auto roads = m_roadNetwork->getRoads();
    if (!roads.empty()) {
        for (int i = 0; i < 15; ++i) {
            auto vehicle = std::make_unique<Car>(QString("复杂网络汽车%1").arg(i+1).toStdString(), 70.0 + i * 8);
            auto sharedVehicle = std::shared_ptr<Vehicle>(vehicle.release());
            m_roadNetwork->addVehicle(sharedVehicle, roads[i % roads.size()]);
        }
        
        for (int i = 0; i < 8; ++i) {
            auto vehicle = std::make_unique<Bike>(QString("复杂网络自行车%1").arg(i+1).toStdString(), 25.0 + i * 2);
            auto sharedVehicle = std::shared_ptr<Vehicle>(vehicle.release());
            m_roadNetwork->addVehicle(sharedVehicle, roads[i % roads.size()]);
        }
    }
    
    qDebug() << "初始化任务6: 复杂道路网络仿真";
}

void SimulationAdapter::setNetworkLayout(const QString& layoutType)
{
    if (m_roadNetwork) {
        m_roadNetwork->loadLayout(layoutType.toStdString());
        emit vehicleDataUpdated();
    }
}

QString SimulationAdapter::getNetworkStatus() const
{
    if (!m_roadNetwork) {
        return "道路网络未初始化";
    }
    
    return QString("道路网络状态:\n交叉口: %1\n道路: %2\n车辆: %3\n平均速度: %4 km/h")
           .arg(m_roadNetwork->getCrosses().size())
           .arg(m_roadNetwork->getRoads().size())
           .arg(m_roadNetwork->getTotalVehicles())
           .arg(m_roadNetwork->getAverageSpeed(), 0, 'f', 1);
}

QString SimulationAdapter::generateVehicleName(const QString& type) const
{
    if (type == "Car") {
        return QString("汽车%1").arg(m_carCounter + 1);
    } else if (type == "Bike") {
        return QString("自行车%1").arg(m_bikeCounter + 1);
    }
    return QString("车辆%1").arg(m_vehicles.size() + 1);
}
