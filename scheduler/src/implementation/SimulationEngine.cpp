#include "SimulationEngine.hpp"
#include <algorithm>
#include <iostream>

SimulationEngine::SimulationEngine(
    std::unique_ptr<IScheduler> scheduler
) : scheduler(std::move(scheduler)) {
    if (!this->scheduler) {
        throw std::invalid_argument(
            "Scheduler cannot be null."
        );
    }
}

void SimulationEngine::addProcess(Process process) {
    scheduler->addProcess(std::move(process));
}

bool SimulationEngine::isIdle() const {
    return cpu.isIdle() && !scheduler->hasProcesses();
}

const MetricsCollector& SimulationEngine::getMetrics() const {
    return metrics;
}

void SimulationEngine::advanceTo(int64_t targetTime) {

    // 01. Validar el tiempo objetivo.
    if (targetTime < currentTime) {
        throw std::invalid_argument(
            "Target time cannot be in the past."
        );
    }

    // 02. Ciclo principal de simulación.
    while (currentTime < targetTime) {

        // 03. Verificar si la CPU está libre.
        if (cpu.isIdle()) {

            // 04. Verificar si existen procesos listos.
            if (!scheduler->hasProcesses()) {
                currentTime = targetTime;
                break;
            }

            // 05. Seleccionar el siguiente proceso.
            Process process = scheduler->selectNext();

            executionLimit =
                scheduler->getExecutionLimit(process);

            executedInTurn = 0;

            dispatcher.dispatch(
                cpu,
                std::move(process),
                currentTime
            );
        }

        // 06. Evaluar expropiación anticipada.
        if (scheduler->shouldPreempt(
            cpu.getCurrentProcess()
        )) {
            Process process = dispatcher.preempt(cpu);

            scheduler->addProcess(std::move(process));

            continue;
        }

        // 07. Calcular duración de ejecución.
        int64_t duration = std::min<int64_t>({
            targetTime - currentTime,
            executionLimit - executedInTurn,
            cpu.getCurrentProcess().remainingTime
        });
        std::cout
            << "[DEBUG]"
            << " | Process: " << cpu.getCurrentProcess().name
            << " | PID: " << cpu.getCurrentProcess().pid
            << " | currentTime: " << currentTime
            << " | targetTime: " << targetTime
            << " | executionLimit: " << executionLimit
            << " | executedInTurn: " << executedInTurn
            << " | remainingTime: "
            << cpu.getCurrentProcess().remainingTime
            << " | duration: " << duration
            << std::endl;

        if (duration <= 0) {
            throw std::logic_error(
                "Invalid execution duration."
            );
        }

        std::cout
            << "[CPU] "
            << cpu.getCurrentProcess().name
            << " | From: " << currentTime
            << " | To: " << currentTime + duration
            << " | Duration: " << duration
            << '\n';

        // 08. Ejecutar el proceso.
        int64_t timeExecuted = cpu.execute(duration);

        currentTime += timeExecuted;
        executedInTurn += timeExecuted;

        // 09. Verificar si el proceso finalizó.
        if (cpu.hasFinished()) {

            Process completedProcess =
                dispatcher.complete(cpu, currentTime);

            metrics.recordCompletion(completedProcess);

            continue;
        }

        // 10. Verificar si agotó su turno.
        if (executedInTurn >= executionLimit) {

            Process process = dispatcher.preempt(cpu);

            scheduler->addProcess(std::move(process));
        }
    }
}