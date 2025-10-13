#include "MainWindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QPixmap>
#include <QDateTime>
#include <QDebug>
#include <QRandomGenerator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_simulationWidget(nullptr)
    , m_simulationAdapter(nullptr)
    , m_centralWidget(nullptr)
    , m_mainSplitter(nullptr)
    , m_controlPanel(nullptr)
    , m_updateTimer(new QTimer(this))
{
    setWindowTitle("交通仿真系统 - Qt可视化版本");
    setMinimumSize(1200, 800);
    resize(1400, 900);
    
    // 创建仿真适配器
    m_simulationAdapter = new SimulationAdapter(this);
    
    // 设置UI
    setupUI();
    setupMenuBar();
    setupStatusBar();
    connectSignals();
    
    // 启动更新定时器
    m_updateTimer->setInterval(100); // 10 FPS UI更新
    connect(m_updateTimer, &QTimer::timeout, this, &MainWindow::updateVehicleInfo);
    m_updateTimer->start();
    
    // 初始化状态
    updateControlStates();
    
    qDebug() << "MainWindow 初始化完成";
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget;
    setCentralWidget(m_centralWidget);
    
    // 创建主分割器
    m_mainSplitter = new QSplitter(Qt::Horizontal);
    
    // 设置仿真视图
    setupSimulationView();
    
    // 设置控制面板
    setupControlPanel();
    
    // 添加到分割器
    m_mainSplitter->addWidget(m_simulationWidget);
    m_mainSplitter->addWidget(m_controlPanel);
    
    // 设置分割比例 (70% 仿真视图, 30% 控制面板)
    m_mainSplitter->setSizes({1000, 400});
    
    // 设置主布局
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_mainSplitter);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    
    m_centralWidget->setLayout(mainLayout);
}

void MainWindow::setupMenuBar()
{
    // 文件菜单
    QMenu *fileMenu = menuBar()->addMenu("文件(&F)");
    
    m_screenshotAction = new QAction("保存截图(&S)", this);
    m_screenshotAction->setShortcut(QKeySequence("Ctrl+S"));
    fileMenu->addAction(m_screenshotAction);
    
    fileMenu->addSeparator();
    
    m_exitAction = new QAction("退出(&X)", this);
    m_exitAction->setShortcut(QKeySequence("Ctrl+Q"));
    fileMenu->addAction(m_exitAction);
    
    // 帮助菜单
    QMenu *helpMenu = menuBar()->addMenu("帮助(&H)");
    
    m_aboutAction = new QAction("关于(&A)", this);
    helpMenu->addAction(m_aboutAction);
}

void MainWindow::setupControlPanel()
{
    m_controlPanel = new QWidget;
    m_controlPanel->setMinimumWidth(350);
    m_controlPanel->setMaximumWidth(400);
    
    QVBoxLayout *panelLayout = new QVBoxLayout(m_controlPanel);
    
    // 仿真控制组
    m_simulationGroup = new QGroupBox("仿真控制");
    QVBoxLayout *simLayout = new QVBoxLayout(m_simulationGroup);
    
    // 任务选择
    QLabel *missionLabel = new QLabel("选择任务:");
    m_missionCombo = new QComboBox;
    m_missionCombo->addItem("Mission 1 - 内存管理演示");
    m_missionCombo->addItem("Mission 1a - 基础仿真");
    m_missionCombo->addItem("Mission 2 - 多态演示");
    m_missionCombo->addItem("Mission 2b - 交互式仿真");
    m_missionCombo->addItem("Mission 3 - 操作符重载");
    m_missionCombo->addItem("Mission 4 - 城市道路网络");
    m_missionCombo->addItem("Mission 5 - 高速公路网络");
    m_missionCombo->addItem("Mission 6 - 复杂道路网络");
    m_missionCombo->setCurrentIndex(1); // 默认选择Mission 1a
    
    // 控制按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    m_startPauseButton = new QPushButton("开始");
    m_resetButton = new QPushButton("重置");
    m_startPauseButton->setMinimumHeight(35);
    m_resetButton->setMinimumHeight(35);
    buttonLayout->addWidget(m_startPauseButton);
    buttonLayout->addWidget(m_resetButton);
    
    // 速度控制
    QLabel *speedLabel = new QLabel("仿真速度:");
    m_speedSlider = new QSlider(Qt::Horizontal);
    m_speedSlider->setRange(1, 100); // 0.1x 到 10x
    m_speedSlider->setValue(10); // 默认1x
    m_speedLabel = new QLabel("1.0x");
    
    QHBoxLayout *speedLayout = new QHBoxLayout;
    speedLayout->addWidget(speedLabel);
    speedLayout->addWidget(m_speedSlider);
    speedLayout->addWidget(m_speedLabel);
    
    // 进度条
    m_progressBar = new QProgressBar;
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    
    simLayout->addWidget(missionLabel);
    simLayout->addWidget(m_missionCombo);
    simLayout->addLayout(buttonLayout);
    simLayout->addLayout(speedLayout);
    simLayout->addWidget(m_progressBar);
    
    // 车辆管理组
    m_vehicleGroup = new QGroupBox("车辆管理");
    QVBoxLayout *vehicleLayout = new QVBoxLayout(m_vehicleGroup);
    
    QHBoxLayout *addButtonLayout = new QHBoxLayout;
    m_addCarButton = new QPushButton("添加汽车");
    m_addBikeButton = new QPushButton("添加自行车");
    addButtonLayout->addWidget(m_addCarButton);
    addButtonLayout->addWidget(m_addBikeButton);
    
    QHBoxLayout *manageButtonLayout = new QHBoxLayout;
    m_removeButton = new QPushButton("移除车辆");
    m_clearAllButton = new QPushButton("清空所有");
    manageButtonLayout->addWidget(m_removeButton);
    manageButtonLayout->addWidget(m_clearAllButton);
    
    m_vehicleCountLabel = new QLabel("车辆数量: 0");
    
    vehicleLayout->addLayout(addButtonLayout);
    vehicleLayout->addLayout(manageButtonLayout);
    vehicleLayout->addWidget(m_vehicleCountLabel);
    
    // 视图控制组
    m_viewGroup = new QGroupBox("视图控制");
    QVBoxLayout *viewLayout = new QVBoxLayout(m_viewGroup);
    
    m_showTrailsButton = new QPushButton("显示轨迹");
    m_showTrailsButton->setCheckable(true);
    m_showTrailsButton->setChecked(true);
    
    m_resetViewButton = new QPushButton("重置视图");
    
    viewLayout->addWidget(m_showTrailsButton);
    viewLayout->addWidget(m_resetViewButton);
    
    // 信息显示组
    m_infoGroup = new QGroupBox("车辆信息");
    QVBoxLayout *infoLayout = new QVBoxLayout(m_infoGroup);
    
    m_vehicleInfoText = new QTextEdit;
    m_vehicleInfoText->setMaximumHeight(150);
    m_vehicleInfoText->setReadOnly(true);
    
    m_logText = new QTextEdit;
    m_logText->setMaximumHeight(100);
    m_logText->setReadOnly(true);
    m_logText->setPlaceholderText("系统日志...");
    
    infoLayout->addWidget(new QLabel("选中车辆详情:"));
    infoLayout->addWidget(m_vehicleInfoText);
    infoLayout->addWidget(new QLabel("系统日志:"));
    infoLayout->addWidget(m_logText);
    
    // 添加所有组到面板
    panelLayout->addWidget(m_simulationGroup);
    panelLayout->addWidget(m_vehicleGroup);
    panelLayout->addWidget(m_viewGroup);
    panelLayout->addWidget(m_infoGroup);
    panelLayout->addStretch(); // 添加弹性空间
}

void MainWindow::setupSimulationView()
{
    m_simulationWidget = new SimulationWidget;
    m_simulationWidget->setMinimumSize(800, 600);
}

void MainWindow::setupStatusBar()
{
    m_timeLabel = new QLabel("仿真时间: 0.0s");
    m_statusLabel = new QLabel("就绪");
    m_vehicleStatusLabel = new QLabel("车辆: 0");
    
    statusBar()->addWidget(m_statusLabel);
    statusBar()->addPermanentWidget(m_vehicleStatusLabel);
    statusBar()->addPermanentWidget(m_timeLabel);
}

void MainWindow::connectSignals()
{
    // 仿真控制信号
    connect(m_startPauseButton, &QPushButton::clicked, this, &MainWindow::onStartPauseClicked);
    connect(m_resetButton, &QPushButton::clicked, this, &MainWindow::onResetClicked);
    connect(m_speedSlider, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);
    connect(m_missionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onMissionChanged);
    
    // 车辆管理信号
    connect(m_addCarButton, &QPushButton::clicked, this, &MainWindow::onAddVehicleClicked);
    connect(m_addBikeButton, &QPushButton::clicked, this, &MainWindow::onAddVehicleClicked);
    connect(m_removeButton, &QPushButton::clicked, this, &MainWindow::onRemoveVehicleClicked);
    connect(m_clearAllButton, &QPushButton::clicked, this, &MainWindow::onClearAllClicked);
    
    // 视图控制信号
    connect(m_showTrailsButton, &QPushButton::toggled, this, &MainWindow::onShowTrailsToggled);
    connect(m_resetViewButton, &QPushButton::clicked, this, &MainWindow::onResetViewClicked);
    
    // 仿真适配器信号
    connect(m_simulationAdapter, &SimulationAdapter::simulationStateChanged,
            this, &MainWindow::onSimulationStateChanged);
    connect(m_simulationAdapter, &SimulationAdapter::vehicleDataUpdated,
            this, &MainWindow::onVehicleDataUpdated);
    connect(m_simulationAdapter, &SimulationAdapter::simulationTimeUpdated,
            this, &MainWindow::onSimulationTimeUpdated);
    connect(m_simulationAdapter, &SimulationAdapter::missionCompleted,
            this, &MainWindow::onMissionCompleted);
    
    // 仿真视图信号
    connect(m_simulationWidget, &SimulationWidget::vehicleSelected,
            this, &MainWindow::onVehicleSelected);
    
    // 菜单信号
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAboutClicked);
    connect(m_exitAction, &QAction::triggered, this, &MainWindow::onExitClicked);
    connect(m_screenshotAction, &QAction::triggered, this, &MainWindow::onSaveScreenshot);
}

// 槽函数实现
void MainWindow::onStartPauseClicked()
{
    if (m_simulationAdapter->isRunning()) {
        m_simulationAdapter->pauseSimulation();
    } else {
        m_simulationAdapter->startSimulation();
    }
}

void MainWindow::onResetClicked()
{
    m_simulationAdapter->resetSimulation();
    m_simulationWidget->clearTrails();
}

void MainWindow::onSpeedChanged(int value)
{
    double speed = value / 10.0; // 转换为0.1x到10x
    m_simulationAdapter->setSimulationSpeed(speed);
    m_speedLabel->setText(QString("%1x").arg(speed, 0, 'f', 1));
}

void MainWindow::onMissionChanged(int index)
{
    auto mission = static_cast<SimulationAdapter::MissionType>(index);
    m_simulationAdapter->setCurrentMission(mission);
    m_logText->append(QString("切换到任务: %1").arg(getMissionName(index)));
}

void MainWindow::onAddVehicleClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    QString type = (button == m_addCarButton) ? "Car" : "Bike";
    QString name = (type == "Car") ? 
                   QString("汽车%1").arg(m_simulationAdapter->getVehicleCount() + 1) :
                   QString("自行车%1").arg(m_simulationAdapter->getVehicleCount() + 1);
    
    double maxSpeed = (type == "Car") ? 
                      80.0 + (QRandomGenerator::global()->bounded(40)) : 
                      20.0 + (QRandomGenerator::global()->bounded(20));
    m_simulationAdapter->addVehicle(name, type, maxSpeed);
    
    m_logText->append(QString("添加了%1: %2").arg(type == "Car" ? "汽车" : "自行车").arg(name));
}

void MainWindow::onRemoveVehicleClicked()
{
    if (m_simulationAdapter->getVehicleCount() > 0) {
        m_simulationAdapter->removeLastVehicle();
        m_logText->append("移除了最后一个车辆");
    }
}

void MainWindow::onClearAllClicked()
{
    m_simulationAdapter->clearAllVehicles();
    m_simulationWidget->clearTrails();
    m_logText->append("清空了所有车辆");
}

void MainWindow::onShowTrailsToggled(bool show)
{
    m_simulationWidget->setShowTrails(show);
    m_showTrailsButton->setText(show ? "隐藏轨迹" : "显示轨迹");
}

void MainWindow::onResetViewClicked()
{
    // 这里可以添加重置视图的逻辑
    m_logText->append("视图已重置");
}

void MainWindow::onSimulationStateChanged(bool isRunning)
{
    m_startPauseButton->setText(isRunning ? "暂停" : "开始");
    m_statusLabel->setText(isRunning ? "仿真运行中..." : "仿真已暂停");
    updateControlStates();
}

void MainWindow::onVehicleDataUpdated()
{
    auto vehicleInfo = m_simulationAdapter->getVehicleDisplayInfo();
    m_simulationWidget->updateVehicles(vehicleInfo);
    
    m_vehicleCountLabel->setText(QString("车辆数量: %1").arg(vehicleInfo.size()));
    m_vehicleStatusLabel->setText(QString("车辆: %1").arg(vehicleInfo.size()));
}

void MainWindow::onSimulationTimeUpdated(double time)
{
    m_timeLabel->setText(QString("仿真时间: %1").arg(formatTime(time)));
    
    // 更新进度条（假设60秒为100%）
    int progress = qMin(100, static_cast<int>(time / 60.0 * 100));
    m_progressBar->setValue(progress);
}

void MainWindow::onVehicleSelected(int index)
{
    QString info = m_simulationAdapter->getVehicleInfo(index);
    m_vehicleInfoText->setText(info);
}

void MainWindow::onMissionCompleted(const QString& result)
{
    QMessageBox::information(this, "任务完成", result);
    m_logText->append("任务完成: " + result);
}

void MainWindow::onAboutClicked()
{
    QString aboutText = 
        "交通仿真系统 Qt可视化版本\n\n"
        "版本: 1.0\n"
        "基于Qt框架开发的交通仿真可视化系统\n\n"
        "功能特性:\n"
        "• 实时车辆仿真显示\n"
        "• 多种仿真任务模式\n"
        "• 交互式车辆管理\n"
        "• 可视化轨迹显示\n\n"
        "操作说明:\n"
        "• 鼠标拖拽: 平移视图\n"
        "• 鼠标滚轮: 缩放视图\n"
        "• 点击车辆: 查看详细信息";
    
    QMessageBox::about(this, "关于", aboutText);
}

void MainWindow::onExitClicked()
{
    close();
}

void MainWindow::onSaveScreenshot()
{
    QString fileName = QFileDialog::getSaveFileName(
        this, "保存截图", 
        QString("simulation_%1.png").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")),
        "PNG Files (*.png)");
    
    if (!fileName.isEmpty()) {
        QPixmap screenshot = m_simulationWidget->grab();
        if (screenshot.save(fileName)) {
            m_logText->append("截图已保存: " + fileName);
        } else {
            m_logText->append("截图保存失败");
        }
    }
}

void MainWindow::updateVehicleInfo()
{
    // 定期更新车辆信息显示
    int selectedIndex = m_simulationWidget->getSelectedVehicleIndex();
    if (selectedIndex >= 0) {
        QString info = m_simulationAdapter->getVehicleInfo(selectedIndex);
        if (!info.isEmpty() && info != m_vehicleInfoText->toPlainText()) {
            m_vehicleInfoText->setText(info);
        }
    }
}

void MainWindow::updateControlStates()
{
    bool isRunning = m_simulationAdapter->isRunning();
    
    // 仿真运行时禁用某些控件
    m_missionCombo->setEnabled(!isRunning);
    m_resetButton->setEnabled(!isRunning);
}

QString MainWindow::formatTime(double seconds) const
{
    int minutes = static_cast<int>(seconds) / 60;
    int secs = static_cast<int>(seconds) % 60;
    int msecs = static_cast<int>((seconds - static_cast<int>(seconds)) * 10);
    
    return QString("%1:%2.%3")
           .arg(minutes, 2, 10, QChar('0'))
           .arg(secs, 2, 10, QChar('0'))
           .arg(msecs);
}

QString MainWindow::getMissionName(int index) const
{
    QStringList names = {
        "Mission 1 - 内存管理演示",
        "Mission 1a - 基础仿真", 
        "Mission 2 - 多态演示",
        "Mission 2b - 交互式仿真",
        "Mission 3 - 操作符重载",
        "Mission 4 - 城市道路网络",
        "Mission 5 - 高速公路网络",
        "Mission 6 - 复杂道路网络"
    };
    
    return (index >= 0 && index < names.size()) ? names[index] : "未知任务";
}
