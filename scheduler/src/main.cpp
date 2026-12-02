#include <iostream>
#include <thread>
#include <memory>

#include "DataCollector.hpp"
#include "SimulationRunner.hpp"
#include "SimulationCoordinator.hpp"
#include "SimulationEngine.hpp"
#include "FCFSScheduler.hpp"
#include "ThreadSafeQueue.hpp"
#include "CapturedProcess.hpp"

int main() {

    // 01. Crear la cola compartida.
    ThreadSafeQueue<CapturedProcess> queue;

    // 02. Crear el Coordinator.
    SimulationCoordinator coordinator;

    // 03. Registrar los motores de simulación.
    coordinator.addEngine(
        SimulationEngine(
            std::make_unique<FCFSScheduler>()
        )
    );

    // 04. Crear el productor.
    DataCollector collector(queue);

    // 05. Crear el consumidor.
    SimulationRunner runner(coordinator, queue);

    // 06. Ejecutar DataCollector.
    std::thread collectorThread([&collector]() {
        collector.run();
    });

    // 07. Ejecutar SimulationRunner.
    std::thread runnerThread([&runner]() {
        runner.run();
    });

    // 08. Esperar a los hilos.
    collectorThread.join();
    runnerThread.join();

    return 0;
}