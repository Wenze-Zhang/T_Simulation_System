#ifndef SIMULATIONADAPTER_H
#define SIMULATIONADAPTER_H

#include <QObject>
#include <QTimer>
#include <QString>
#include <QColor>
#include <vector>
#include <memory>
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"
#include "SimulationWidget.h"
#include "RoadNetwork.h"

class SimulationAdapter : public QObject
{
    Q_OBJECT

public:
    enum class MissionType {
        Mission1,    // 内存管理演示
        Mission1a,   // 基础仿真
        Mission2,    // 多态演示
        Mission2b,   // 交互式仿真
        Mission3,    // 操作符重载
        Mission4,    // 城市道路网络仿真
        Mission5,    // 高速公路网络仿真
        Mission6     // 复杂道路网络仿真
    };

    explicit SimulationAdapter(QObject *parent = nullptr);
    ~SimulationAdapter();

    // 仿真控制
    void startSimulation();
    void pauseSimulation();
    void resetSimulation();
    void setSimulationSpeed(double speed);
    
    // 任务管理
    void setCurrentMission(MissionType mission);
    void initializeMission(MissionType mission);
    
    // 车辆管理
    void addVehicle(const QString& name, const QString& type, double maxSpeed = 100.0);
    void removeLastVehicle();
    void clearAllVehicles();
    
    // 获取状态信息
    bool isRunning() const { return m_isRunning; }
    double getSimulationTime() const { return m_simulationTime; }
    int getVehicleCount() const { return m_vehicles.size(); }
    MissionType getCurrentMission() const { return m_currentMission; }
    
    // 获取车辆显示信息
    std::vector<VehicleDisplayInfo> getVehicleDisplayInfo() const;
    
    // 获取特定车辆信息
    QString getVehicleInfo(int index) const;
    
    // 道路网络相关
    void setNetworkLayout(const QString& layoutType);
    QString getNetworkStatus() const;
    std::shared_ptr<RoadNetwork> getRoadNetwork() const { return m_roadNetwork; }

signals:
    void simulationStateChanged(bool isRunning);
    void vehicleDataUpdated();
    void simulationTimeUpdated(double time);
    void missionCompleted(const QString& result);

private slots:
    void updateSimulation();

private:
    // 初始化不同任务
    void initializeMission1();   // 内存管理演示
    void initializeMission1a();  // 基础仿真
    void initializeMission2();   // 多态演示
    void initializeMission2b();  // 交互式仿真
    void initializeMission3();   // 操作符重载
    void initializeMission4();   // 城市道路网络仿真
    void initializeMission5();   // 高速公路网络仿真
    void initializeMission6();   // 复杂道路网络仿真
    
    // 辅助函数
    QColor getVehicleColor(const QString& type, int index) const;
    void updateVehiclePositions();
    void checkMissionCompletion();
    
    // 随机生成车辆名称
    QString generateVehicleName(const QString& type) const;

private:
    // 仿真状态
    bool m_isRunning;
    double m_simulationTime;
    double m_simulationSpeed;
    MissionType m_currentMission;
    
    // 车辆管理
    std::vector<std::unique_ptr<Vehicle>> m_vehicles;
    std::vector<double> m_vehiclePositions; // 车辆在道路上的位置
    
    // 道路网络
    std::shared_ptr<RoadNetwork> m_roadNetwork;
    bool m_useRoadNetwork; // 是否使用道路网络模式
    
    // 定时器
    QTimer *m_simulationTimer;
    
    // 仿真参数
    static constexpr double SIMULATION_STEP = 0.1; // 仿真步长（秒）
    static constexpr double ROAD_LENGTH = 1000.0;  // 道路长度（米）
    
    // 车辆计数器（用于生成名称）
    int m_carCounter;
    int m_bikeCounter;
};

#endif // SIMULATIONADAPTER_H
