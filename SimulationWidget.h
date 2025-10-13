#ifndef SIMULATIONWIDGET_H
#define SIMULATIONWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QTimer>
#include <QMouseEvent>
#include <QWheelEvent>
#include <vector>
#include <memory>

// 前向声明
class RoadNetwork;
class Road;
class Cross;

// 车辆显示信息结构
struct VehicleDisplayInfo {
    QString name;
    QString type;
    double x, y;          // 位置
    double speed;         // 速度
    double distance;      // 总距离
    double fuel;          // 燃料百分比
    bool isSelected;      // 是否被选中
    QColor color;         // 显示颜色
};

class SimulationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SimulationWidget(QWidget *parent = nullptr);
    ~SimulationWidget();

    // 更新车辆信息
    void updateVehicles(const std::vector<VehicleDisplayInfo>& vehicles);
    
    // 设置道路网络
    void setRoadNetwork(std::shared_ptr<RoadNetwork> network);
    
    // 设置仿真参数
    void setSimulationSpeed(double speed);
    void setShowTrails(bool show);
    void clearTrails();
    
    // 获取选中的车辆
    int getSelectedVehicleIndex() const { return m_selectedVehicle; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

signals:
    void vehicleSelected(int index);
    void viewChanged();

private slots:
    void updateAnimation();

private:
    // 绘制函数
    void drawBackground(QPainter &painter);
    void drawRoad(QPainter &painter);
    void drawRoadNetwork(QPainter &painter);
    void drawCross(QPainter &painter, std::shared_ptr<Cross> cross, const QPointF& position);
    void drawRoadSegment(QPainter &painter, std::shared_ptr<Road> road, const QPointF& start, const QPointF& end);
    void drawTrafficLight(QPainter &painter, const QPointF& position, int state);
    void drawVehicle(QPainter &painter, const VehicleDisplayInfo &vehicle, int index);
    void drawTrails(QPainter &painter);
    void drawGrid(QPainter &painter);
    void drawInfo(QPainter &painter);
    
    // 坐标转换
    QPointF worldToScreen(double x, double y) const;
    QPointF screenToWorld(const QPointF &screenPos) const;
    
    // 车辆检测
    int findVehicleAt(const QPointF &pos) const;

private:
    // 车辆数据
    std::vector<VehicleDisplayInfo> m_vehicles;
    std::vector<std::vector<QPointF>> m_vehicleTrails; // 每个车辆的轨迹
    
    // 道路网络
    std::shared_ptr<RoadNetwork> m_roadNetwork;
    
    // 动画和定时器
    QTimer *m_animationTimer;
    double m_simulationSpeed;
    qint64 m_lastUpdateTime;
    
    // 视图控制
    double m_scale;           // 缩放比例
    QPointF m_offset;         // 视图偏移
    QPointF m_lastPanPoint;   // 上次拖拽点
    bool m_isPanning;         // 是否正在拖拽
    
    // 显示选项
    bool m_showTrails;
    bool m_showGrid;
    int m_selectedVehicle;
    
    // 道路参数
    static constexpr double ROAD_WIDTH = 100.0;
    static constexpr double ROAD_LENGTH = 1000.0;
    static constexpr int MAX_TRAIL_POINTS = 100;
};

#endif // SIMULATIONWIDGET_H
