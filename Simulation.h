#pragma once
#include "Cross.h"
#include <string>
#include <memory>
#include <map>

class Simulation {
private:
    double dGlobalTime;
    std::map<std::string, std::shared_ptr<Cross>> p_pCrosses;
    
public:
    Simulation() : dGlobalTime(0.0) {
        
    }
    
    // 从配置文件加载交通网络
    void vLoadConfig(const std::string& sFileName);
    
    // 保存和加载模拟状态
    void vSave(const std::string& sFileName);
    void vLoad(const std::string& sFileName);
    
    // 运行模拟
    void vRun(double dEndTime);
    
    // 添加组件到模拟
    void vAddCross(std::shared_ptr<Cross> pCross);
    
    // 获取全局时间
    double getGlobalTime() const{
        return dGlobalTime;
    }
};