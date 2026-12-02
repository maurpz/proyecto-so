#pragma once

#include <chrono>
#include <optional>
#include <atomic>

#include "SimulationCoordinator.hpp"
#include "ThreadSafeQueue.hpp"
#include "CapturedProcess.hpp"

class SimulationRunner {
private:
    SimulationCoordinator& coordinator;

    ThreadSafeQueue<CapturedProcess>& inputQueue;

    std::optional<std::chrono::steady_clock::time_point>
        lastCapturedAt;

    std::atomic<bool> running{false};

    Process convertToProcess(
        const ProcessInfo& info
    ) const;

    void processArrival(
        const CapturedProcess& capturedProcess
    );

public:
    SimulationRunner(
        SimulationCoordinator& coordinator,
        ThreadSafeQueue<CapturedProcess>& inputQueue
    );

    void run();

    void stop();

    bool isRunning() const;
};