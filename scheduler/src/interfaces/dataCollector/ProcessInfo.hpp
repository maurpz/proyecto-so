#pragma once

#include <string>
#include <cstdint>

struct ProcessInfo {
    std::string comm;
    int pid;
    int prio;

    int64_t lastTimestamp = -1;
    int64_t cumulativeTime = 0;
};