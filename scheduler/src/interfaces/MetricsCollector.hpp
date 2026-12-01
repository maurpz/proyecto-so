#pragma once

#include <vector>
#include "Process.hpp"

class MetricsCollector {
private:
    std::vector<Process> completedProcesses;

public:
    void recordCompletion(const Process& process);

    double getAverageWaitingTime() const;

    double getAverageTurnaroundTime() const;

    double getAverageResponseTime() const;

    int getCompletedCount() const;

    void reset();
};