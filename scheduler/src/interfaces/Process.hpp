#pragma once

#include <string>
#include <cstdint>
#include <stdexcept>

struct Process {
    int pid;
    std::string name;
    int priority;

    int64_t arrivalTime;
    int64_t burstTime;
    int64_t remainingTime;

    int64_t firstStartTime = -1;
    int64_t completionTime = -1;
    
    bool hasStarted() const {
        return firstStartTime != -1;
    }
};