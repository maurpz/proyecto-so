#pragma once

#include <chrono>
#include "ProcessInfo.hpp"

struct CapturedProcess {
    ProcessInfo process;

    std::chrono::steady_clock::time_point capturedAt;
};