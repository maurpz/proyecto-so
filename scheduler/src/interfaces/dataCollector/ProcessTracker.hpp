#pragma once

#include <unordered_map>
#include <optional>

#include "ProcessInfo.hpp"
#include "SchedSwitchEvent.hpp"

class ProcessTracker {
private:
    std::unordered_map<int, ProcessInfo> processMap;

public:
    std::optional<ProcessInfo> track(
        const SchedSwitchEvent& event
    );

    void reset();
};