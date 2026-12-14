#pragma once

#include <queue>
#include "Process.hpp"
#include "SchedulingResult.hpp"

class IScheduler {
public:

    virtual SchedulingResult schedule(
        std::queue<Process> processes
    ) = 0;

    virtual ~IScheduler() = default;
};