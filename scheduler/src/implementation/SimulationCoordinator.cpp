#include "SimulationCoordinator.hpp"
#include <utility>
#include <stdexcept>

// 01. Registrar un motor.
void SimulationCoordinator::addEngine(
    SimulationEngine engine
) {
    if (clock.now() != 0) {
        throw std::logic_error(
            "Cannot add engines after simulation starts."
        );
    }

    engines.push_back(std::move(engine));
}

// 02. Distribuir un proceso.
void SimulationCoordinator::addProcess(Process process) {

    process.arrivalTime = clock.now();
    process.remainingTime = process.burstTime;

    process.firstStartTime = -1;
    process.completionTime = -1;

    for (auto& engine : engines) {
        engine.addProcess(process);
    }
}

// 03. Avanzar todas las simulaciones.
void SimulationCoordinator::advance(int64_t duration) {

    if (duration < 0) {
        throw std::invalid_argument(
            "Duration cannot be negative."
        );
    }

    int64_t targetTime = clock.now() + duration;

    for (auto& engine : engines) {
        engine.advanceTo(targetTime);
    }

    clock.advance(duration);
}

// 04. Consultar el reloj global.
int64_t SimulationCoordinator::getCurrentTime() const {
    return clock.now();
}

// 05. Consultar los motores.
const std::vector<SimulationEngine>&
SimulationCoordinator::getEngines() const {
    return engines;
}