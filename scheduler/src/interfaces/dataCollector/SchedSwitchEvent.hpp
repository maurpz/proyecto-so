#pragma once

#include <string>
#include <cstdint>

struct SchedSwitchEvent {
    int cpu;
    int64_t timestamp;

    std::string prevComm;
    int prevPid;
    int prevPrio;
    std::string prevState;

    std::string nextComm;
    int nextPid;
    int nextPrio;
};