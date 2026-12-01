#pragma once

#include <memory>
#include <cstdint>

#include "Process.hpp"
#include "IScheduler.hpp"
#include "Dispatcher.hpp"
#include "VirtualCPU.hpp"
#include "MetricsCollector.hpp"

class SimulationEngine {
private:
    std::unique_ptr<IScheduler> scheduler;

    Dispatcher dispatcher;
    VirtualCPU cpu;
    MetricsCollector metrics;

    int64_t currentTime = 0;
    int64_t executedInTurn = 0;
    int64_t executionLimit = 0;

public:
    explicit SimulationEngine(
        std::unique_ptr<IScheduler> scheduler
    );

    void addProcess(Process process);

    void advanceTo(int64_t targetTime);

    bool isIdle() const;

    const MetricsCollector& getMetrics() const;
};