#pragma once

#include <vector>
#include "Process.hpp"
#include "ExecutionInterval.hpp"

struct SchedulingResult {
    std::vector<Process> completedProcesses;
    std::vector<ExecutionInterval> intervals;
};