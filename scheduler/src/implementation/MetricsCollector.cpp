#include "MetricsCollector.hpp"

void MetricsCollector::recordCompletion(
    const Process& process
) {
    completedProcesses.push_back(process);
}

double MetricsCollector::getAverageWaitingTime() const {
    if (completedProcesses.empty()) {
        return 0.0;
    }

    double total = 0;

    for (const auto& process : completedProcesses) {
        total += process.completionTime
               - process.arrivalTime
               - process.burstTime;
    }

    return total / completedProcesses.size();
}

double MetricsCollector::getAverageTurnaroundTime() const {
    if (completedProcesses.empty()) {
        return 0.0;
    }

    double total = 0;

    for (const auto& process : completedProcesses) {
        total += process.completionTime
               - process.arrivalTime;
    }

    return total / completedProcesses.size();
}

double MetricsCollector::getAverageResponseTime() const {
    if (completedProcesses.empty()) {
        return 0.0;
    }

    double total = 0;

    for (const auto& process : completedProcesses) {
        total += process.firstStartTime
               - process.arrivalTime;
    }

    return total / completedProcesses.size();
}

void MetricsCollector::reset() {
    completedProcesses.clear();
}

int MetricsCollector::getCompletedCount() const {
    return static_cast<int>(completedProcesses.size());
}