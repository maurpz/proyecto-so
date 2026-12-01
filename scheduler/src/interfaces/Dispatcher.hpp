#pragma once

#include <cstdint>
#include "Process.hpp"
#include "VirtualCPU.hpp"

class Dispatcher {
public:
    void dispatch(
        VirtualCPU& cpu,
        Process process,
        int64_t currentTime
    );

    Process preempt(VirtualCPU& cpu);

    Process complete(
        VirtualCPU& cpu,
        int64_t currentTime
    );
};