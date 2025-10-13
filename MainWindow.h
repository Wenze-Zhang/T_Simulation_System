#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QTextEdit>
#include <QProgressBar>
#include <QGroupBox>
#include <QSplitter>
#include <QStatusBar>
#include <QMenuBar>
#include <QAction>
#include <QTimer>

#include "SimulationWidget.h"
#include "SimulationAdapter.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 仿真控制
    void onStartPauseClicked();
    void onResetClicked();
    void onSpeedChanged(int value);
    void onMissionChanged(int index);
    
    // 车辆管理
    void onAddVehicleClicked();
    void onRemoveVehicleClicked();
    void onClearAllClicked();
    
    // 视图控制
    void onShowTrailsToggled(bool show);
    void onResetViewClicked();
    
    // 仿真事件
    void onSimulationStateChanged(bool isRunning);
    void onVehicleDataUpdated();
    void onSimulationTimeUpdated(double time);
    void onVehicleSelected(int index);
    void onMissionCompleted(const QString& result);
    
    // 菜单动作
    void onAboutClicked();
    void onExitClicked();
    void onSaveScreenshot();

private:
    void setupUI();
    void setupMenuBar();
    void setupControlPanel();
    void setupSimulationView();
    void setupStatusBar();
    void connectSignals();
    void updateVehicleInfo();
    void updateControlStates();
    
    QString formatTime(double seconds) const;
    QString getMissionName(int index) const;

private:
    // 主要组件
    SimulationWidget *m_simulationWidget;
    SimulationAdapter *m_simulationAdapter;
    
    // 布局
    QWidget *m_centralWidget;
    QSplitter *m_mainSplitter;
    QWidget *m_controlPanel;
    
    // 仿真控制组件
    QGroupBox *m_simulationGroup;
    QPushButton *m_startPauseButton;
    QPushButton *m_resetButton;
    QComboBox *m_missionCombo;
    QSlider *m_speedSlider;
    QLabel *m_speedLabel;
    QProgressBar *m_progressBar;
    
    // 车辆管理组件
    QGroupBox *m_vehicleGroup;
    QPushButton *m_addCarButton;
    QPushButton *m_addBikeButton;
    QPushButton *m_removeButton;
    QPushButton *m_clearAllButton;
    QLabel *m_vehicleCountLabel;
    
    // 信息显示组件
    QGroupBox *m_infoGroup;
    QTextEdit *m_vehicleInfoText;
    QTextEdit *m_logText;
    
    // 视图控制组件
    QGroupBox *m_viewGroup;
    QPushButton *m_showTrailsButton;
    QPushButton *m_resetViewButton;
    
    // 状态栏组件
    QLabel *m_timeLabel;
    QLabel *m_statusLabel;
    QLabel *m_vehicleStatusLabel;
    
    // 菜单和动作
    QAction *m_aboutAction;
    QAction *m_exitAction;
    QAction *m_screenshotAction;
    
    // 更新定时器
    QTimer *m_updateTimer;
};

#endif // MAINWINDOW_H
