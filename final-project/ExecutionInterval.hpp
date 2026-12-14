#pragma once

#include <cstdint>

struct ExecutionInterval {
    int pid;
    int64_t startTime;
    int64_t endTime;
};