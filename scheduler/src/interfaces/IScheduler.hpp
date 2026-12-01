#pragma once

#include <cstdint>
#include "Process.hpp"

class IScheduler {
public:
    virtual void addProcess(Process process) = 0;

    virtual Process selectNext() = 0;

    virtual bool hasProcesses() const = 0;

    virtual int64_t getExecutionLimit(
        const Process& process
    ) const = 0;

    virtual bool shouldPreempt(
        const Process& runningProcess
    ) const = 0;

    virtual ~IScheduler() = default;
};