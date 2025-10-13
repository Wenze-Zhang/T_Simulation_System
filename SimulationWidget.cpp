#include "SimulationWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QDateTime>
#include <QApplication>
#include <QToolTip>
#include <cmath>

SimulationWidget::SimulationWidget(QWidget *parent)
    : QWidget(parent)
    , m_animationTimer(new QTimer(this))
    , m_simulationSpeed(1.0)
    , m_lastUpdateTime(0)
    , m_scale(1.0)
    , m_offset(0, 0)
    , m_isPanning(false)
    , m_showTrails(true)
    , m_showGrid(true)
    , m_selectedVehicle(-1)
{
    setMinimumSize(600, 400);
    setMouseTracking(true);
    
    // 设置背景色
    setStyleSheet("background-color: #f0f0f0;");
    
    // 连接动画定时器
    connect(m_animationTimer, &QTimer::timeout, this, &SimulationWidget::updateAnimation);
    m_animationTimer->start(50); // 20 FPS
    
    m_lastUpdateTime = QDateTime::currentMSecsSinceEpoch();
}

SimulationWidget::~SimulationWidget()
{
}

void SimulationWidget::updateVehicles(const std::vector<VehicleDisplayInfo>& vehicles)
{
    // 更新车辆轨迹
    if (m_vehicleTrails.size() != vehicles.size()) {
        m_vehicleTrails.resize(vehicles.size());
    }
    
    for (size_t i = 0; i < vehicles.size(); ++i) {
        const auto& vehicle = vehicles[i];
        
        // 添加新的轨迹点
        if (m_showTrails) {
            auto& trail = m_vehicleTrails[i];
            trail.push_back(QPointF(vehicle.x, vehicle.y));
            
            // 限制轨迹点数量
            if (trail.size() > MAX_TRAIL_POINTS) {
                trail.erase(trail.begin());
            }
        }
    }
    
    m_vehicles = vehicles;
    update(); // 触发重绘
}

void SimulationWidget::setSimulationSpeed(double speed)
{
    m_simulationSpeed = speed;
}

void SimulationWidget::setShowTrails(bool show)
{
    m_showTrails = show;
    if (!show) {
        clearTrails();
    }
    update();
}

void SimulationWidget::clearTrails()
{
    for (auto& trail : m_vehicleTrails) {
        trail.clear();
    }
    update();
}

void SimulationWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 应用视图变换
    painter.translate(width() / 2.0 + m_offset.x(), height() / 2.0 + m_offset.y());
    painter.scale(m_scale, m_scale);
    
    // 绘制各个组件
    drawBackground(painter);
    if (m_showGrid) {
        drawGrid(painter);
    }
    drawRoad(painter);
    drawTrails(painter);
    
    // 绘制车辆
    for (size_t i = 0; i < m_vehicles.size(); ++i) {
        drawVehicle(painter, m_vehicles[i], static_cast<int>(i));
    }
    
    // 重置变换绘制UI信息
    painter.resetTransform();
    drawInfo(painter);
}

void SimulationWidget::drawBackground(QPainter &painter)
{
    // 绘制天空背景
    QLinearGradient skyGradient(0, -200, 0, 200);
    skyGradient.setColorAt(0, QColor(135, 206, 235)); // 天蓝色
    skyGradient.setColorAt(1, QColor(176, 224, 230)); // 浅蓝色
    
    painter.fillRect(-ROAD_LENGTH, -300, ROAD_LENGTH * 2, 600, skyGradient);
}

void SimulationWidget::drawGrid(QPainter &painter)
{
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    
    // 绘制网格线
    for (int x = -static_cast<int>(ROAD_LENGTH); x <= ROAD_LENGTH; x += 100) {
        painter.drawLine(x, -300, x, 300);
    }
    for (int y = -300; y <= 300; y += 100) {
        painter.drawLine(-ROAD_LENGTH, y, ROAD_LENGTH, y);
    }
}

void SimulationWidget::drawRoad(QPainter &painter)
{
    // 绘制道路
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(64, 64, 64)); // 深灰色道路
    
    QRectF roadRect(-ROAD_LENGTH, -ROAD_WIDTH/2, ROAD_LENGTH * 2, ROAD_WIDTH);
    painter.drawRect(roadRect);
    
    // 绘制道路中心线
    painter.setPen(QPen(Qt::yellow, 3, Qt::DashLine));
    painter.drawLine(-ROAD_LENGTH, 0, ROAD_LENGTH, 0);
    
    // 绘制道路边线
    painter.setPen(QPen(Qt::white, 2));
    painter.drawLine(-ROAD_LENGTH, -ROAD_WIDTH/2, ROAD_LENGTH, -ROAD_WIDTH/2);
    painter.drawLine(-ROAD_LENGTH, ROAD_WIDTH/2, ROAD_LENGTH, ROAD_WIDTH/2);
}

void SimulationWidget::drawVehicle(QPainter &painter, const VehicleDisplayInfo &vehicle, int index)
{
    painter.save();
    
    // 移动到车辆位置
    painter.translate(vehicle.x, vehicle.y);
    
    // 设置车辆颜色
    QColor vehicleColor = vehicle.color;
    if (index == m_selectedVehicle) {
        vehicleColor = vehicleColor.lighter(150); // 选中时变亮
    }
    
    painter.setBrush(vehicleColor);
    painter.setPen(QPen(Qt::black, 2));
    
    // 根据车辆类型绘制不同形状
    if (vehicle.type == "Car") {
        // 绘制汽车（矩形）
        QRectF carRect(-15, -8, 30, 16);
        painter.drawRoundedRect(carRect, 3, 3);
        
        // 绘制车窗
        painter.setBrush(QColor(100, 150, 255, 150));
        QRectF windowRect(-10, -5, 20, 10);
        painter.drawRoundedRect(windowRect, 2, 2);
        
        // 绘制车轮
        painter.setBrush(Qt::black);
        painter.drawEllipse(-12, -10, 6, 4);
        painter.drawEllipse(-12, 6, 6, 4);
        painter.drawEllipse(6, -10, 6, 4);
        painter.drawEllipse(6, 6, 6, 4);
        
    } else if (vehicle.type == "Bike") {
        // 绘制自行车（圆形）
        QRectF bikeRect(-8, -8, 16, 16);
        painter.drawEllipse(bikeRect);
        
        // 绘制车轮
        painter.setBrush(Qt::black);
        painter.drawEllipse(-6, -3, 6, 6);
        painter.drawEllipse(0, -3, 6, 6);
    }
    
    // 绘制车辆名称
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 8));
    painter.drawText(-20, -25, vehicle.name);
    
    // 绘制速度指示器
    if (vehicle.speed > 0) {
        painter.setPen(QPen(Qt::red, 2));
        double speedLength = vehicle.speed / 10.0; // 缩放速度显示
        painter.drawLine(20, 0, 20 + speedLength, 0);
        painter.drawText(25 + speedLength, 5, QString("%1 km/h").arg(vehicle.speed, 0, 'f', 1));
    }
    
    painter.restore();
}

void SimulationWidget::drawTrails(QPainter &painter)
{
    if (!m_showTrails) return;
    
    for (size_t i = 0; i < m_vehicleTrails.size(); ++i) {
        const auto& trail = m_vehicleTrails[i];
        if (trail.size() < 2) continue;
        
        // 设置轨迹颜色（半透明）
        QColor trailColor = (i < m_vehicles.size()) ? m_vehicles[i].color : Qt::blue;
        trailColor.setAlpha(100);
        painter.setPen(QPen(trailColor, 2));
        
        // 绘制轨迹线
        for (size_t j = 1; j < trail.size(); ++j) {
            painter.drawLine(trail[j-1], trail[j]);
        }
    }
}

void SimulationWidget::drawInfo(QPainter &painter)
{
    // 绘制控制信息
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10));
    
    QString info = QString("缩放: %1x | 车辆数量: %2 | 仿真速度: %3x")
                   .arg(m_scale, 0, 'f', 2)
                   .arg(m_vehicles.size())
                   .arg(m_simulationSpeed, 0, 'f', 1);
    
    painter.drawText(10, height() - 20, info);
    
    // 绘制操作提示
    painter.drawText(10, 20, "操作: 鼠标拖拽平移 | 滚轮缩放 | 点击选择车辆");
    
    // 显示选中车辆信息
    if (m_selectedVehicle >= 0 && m_selectedVehicle < static_cast<int>(m_vehicles.size())) {
        const auto& vehicle = m_vehicles[m_selectedVehicle];
        QString vehicleInfo = QString("选中车辆: %1 | 类型: %2 | 速度: %3 km/h | 距离: %4 km | 燃料: %5%")
                              .arg(vehicle.name)
                              .arg(vehicle.type)
                              .arg(vehicle.speed, 0, 'f', 1)
                              .arg(vehicle.distance / 1000.0, 0, 'f', 2)
                              .arg(vehicle.fuel, 0, 'f', 1);
        
        painter.fillRect(10, 40, vehicleInfo.length() * 7 + 10, 20, QColor(255, 255, 255, 200));
        painter.drawText(15, 55, vehicleInfo);
    }
}

void SimulationWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF worldPos = screenToWorld(event->position());
        int vehicleIndex = findVehicleAt(worldPos);
        
        if (vehicleIndex >= 0) {
            m_selectedVehicle = vehicleIndex;
            emit vehicleSelected(vehicleIndex);
        } else {
            // 开始拖拽
            m_isPanning = true;
            m_lastPanPoint = event->position();
        }
        update();
    }
}

void SimulationWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isPanning && (event->buttons() & Qt::LeftButton)) {
        QPointF delta = event->position() - m_lastPanPoint;
        m_offset += delta;
        m_lastPanPoint = event->position();
        emit viewChanged();
        update();
    }
}

void SimulationWidget::wheelEvent(QWheelEvent *event)
{
    // 缩放
    double scaleFactor = 1.15;
    if (event->angleDelta().y() < 0) {
        scaleFactor = 1.0 / scaleFactor;
    }
    
    m_scale *= scaleFactor;
    m_scale = qBound(0.1, m_scale, 5.0); // 限制缩放范围
    
    emit viewChanged();
    update();
}

void SimulationWidget::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event)
    update();
}

void SimulationWidget::updateAnimation()
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    double deltaTime = (currentTime - m_lastUpdateTime) / 1000.0 * m_simulationSpeed;
    (void)deltaTime; // 避免未使用变量警告
    
    // 这里可以添加动画逻辑，比如车辆移动动画
    
    m_lastUpdateTime = currentTime;
    update();
}

QPointF SimulationWidget::worldToScreen(double x, double y) const
{
    QPointF worldPos(x, y);
    QPointF screenPos = worldPos * m_scale;
    screenPos += QPointF(width() / 2.0 + m_offset.x(), height() / 2.0 + m_offset.y());
    return screenPos;
}

QPointF SimulationWidget::screenToWorld(const QPointF &screenPos) const
{
    QPointF adjustedPos = screenPos - QPointF(width() / 2.0 + m_offset.x(), height() / 2.0 + m_offset.y());
    return adjustedPos / m_scale;
}

int SimulationWidget::findVehicleAt(const QPointF &pos) const
{
    for (size_t i = 0; i < m_vehicles.size(); ++i) {
        const auto& vehicle = m_vehicles[i];
        QPointF vehiclePos(vehicle.x, vehicle.y);
        double distance = QPointF(pos - vehiclePos).manhattanLength();
        
        if (distance < 30.0) { // 30像素的点击范围
            return static_cast<int>(i);
        }
    }
    return -1;
}
