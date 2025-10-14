#pragma once
#include "Simulation.h"
#include <thread>
#include <mutex>
#include <condition_variable>

class ParallelSimulation {
private:
    Simulation& p_rSimulation;
    std::vector<std::thread> p_threads;
    std::mutex p_mutex;
    std::condition_variable p_cv;
    bool p_bBeendet;
    size_t p_iThreadCount;
    
    // Worker thread function
    void workerThread(size_t startIdx, size_t endIdx);
    
public:
    ParallelSimulation(Simulation& simulation, size_t threadCount = 4);
    
    ~ParallelSimulation();
    
    // Start parallel simulation
    void vStart(double dEndzeit);
    
    // Wait for simulation completion
    void vWaitForCompletion();
};