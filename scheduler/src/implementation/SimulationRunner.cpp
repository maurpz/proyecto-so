#include "SimulationRunner.hpp"
#include <stdexcept>
#include <utility>
#include <iostream>

// 01. Constructor.
SimulationRunner::SimulationRunner(
    SimulationCoordinator& coordinator,
    ThreadSafeQueue<CapturedProcess>& inputQueue
) : coordinator(coordinator),
    inputQueue(inputQueue) {}


// 02. Convertir ProcessInfo a Process.
Process SimulationRunner::convertToProcess(
    const ProcessInfo& info
) const {
    Process process{};

    process.pid = info.pid;
    process.name = info.comm;
    process.priority = info.prio;
    process.burstTime = info.cumulativeTime;
    process.remainingTime = info.cumulativeTime;

    return process;
}


// 03. Procesar una nueva llegada.
void SimulationRunner::processArrival(
    const CapturedProcess& capturedProcess
) {
    Process process =
        convertToProcess(capturedProcess.process);

    if (lastCapturedAt.has_value()) {

        int64_t duration =
            std::chrono::duration_cast<
                std::chrono::microseconds
            >(
                capturedProcess.capturedAt -
                lastCapturedAt.value()
            ).count();

        coordinator.advance(duration);
    }

    coordinator.addProcess(std::move(process));
    std::cout
    << "PID: " << capturedProcess.process.pid
    << " | Name: " << capturedProcess.process.comm
    << " | Burst: " << capturedProcess.process.cumulativeTime
    << " us"
    << " | Arrival: " << coordinator.getCurrentTime()
    << " us"
    << '\n';

    lastCapturedAt = capturedProcess.capturedAt;
}


// 04. Ciclo principal.
void SimulationRunner::run() {

    if (running.exchange(true)) {
        throw std::logic_error(
            "SimulationRunner is already running"
        );
    }

    try {
        while (running) {

            auto capturedProcess = inputQueue.waitAndPop(
                std::chrono::milliseconds(100)
            );

            if (capturedProcess.has_value()) {
                processArrival(capturedProcess.value());
            }
        }

        running = false;

    } catch (...) {
        running = false;
        throw;
    }
}


// 05. Detener simulación.
void SimulationRunner::stop() {
    running = false;
}


// 06. Consultar estado.
bool SimulationRunner::isRunning() const {
    return running.load();
}