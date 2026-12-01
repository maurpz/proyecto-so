#pragma once

#include <vector>
#include <cstdint>

#include "Process.hpp"
#include "SimulationClock.hpp"
#include "SimulationEngine.hpp"

class SimulationCoordinator {
private:
    SimulationClock clock;

    std::vector<SimulationEngine> engines;

public:
    void addEngine(SimulationEngine engine);

    void addProcess(Process process);

    void advance(int64_t duration);

    int64_t getCurrentTime() const;

    const std::vector<SimulationEngine>& getEngines() const;
};