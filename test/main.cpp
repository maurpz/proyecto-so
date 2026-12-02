#include "SimulationCoordinator.hpp"
#include "FCFSScheduler.hpp"
#include <memory>
#include <iostream>

int main() {

    SimulationCoordinator coordinator;

    coordinator.addEngine(
        SimulationEngine(
            std::make_unique<FCFSScheduler>()
        )
    );

    Process p1{};
    p1.pid = 1;
    p1.name = "Process 1";
    p1.burstTime = 10;

    coordinator.addProcess(p1);

    coordinator.advance(3);

    Process p2{};
    p2.pid = 2;
    p2.name = "Process 2";
    p2.burstTime = 2;

    coordinator.addProcess(p2);

    coordinator.advance(9);

    const auto& metrics =
    coordinator.getEngines()[0].getMetrics();

    std::cout
        << "\nCompleted: "
        << metrics.getCompletedCount()
        << "\nAverage waiting: "
        << metrics.getAverageWaitingTime()
        << "\nAverage turnaround: "
        << metrics.getAverageTurnaroundTime()
        << "\nAverage response: "
        << metrics.getAverageResponseTime()
        << std::endl;

    return 0;
}