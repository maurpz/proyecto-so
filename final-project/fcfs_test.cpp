#include "FCFSScheduler.hpp"
#include <iostream>

int main() {
    FCFSScheduler scheduler;
    std::queue<Process> processes;
    processes.push({1, "P1", 3, 0, 8, 8});
    processes.push({2, "P2", 1, 2, 4, 4});
    processes.push({3, "P3", 2, 4, 9, 9});
    processes.push({4, "P4", 4, 5, 3, 3});
    processes.push({5, "P5", 2, 7, 6, 6});
    processes.push({6, "P6", 1, 9, 2, 2});
    processes.push({7, "P7", 3, 12, 5, 5});
    processes.push({8, "P8", 2, 15, 4, 4});

    SchedulingResult result = scheduler.schedule(processes);

    // 01. Imprimir procesos finalizados.
    std::cout << "\n--- PROCESOS FINALIZADOS ---\n";

    for (const auto& process : result.completedProcesses) {
        std::cout
            << "PID: " << process.pid
            << " | Name: " << process.name
            << " | Arrival: " << process.arrivalTime
            << " | Burst: " << process.burstTime
            << " | Start: " << process.firstStartTime
            << " | Completion: " << process.completionTime
            << '\n';
    }

    // 02. Imprimir intervalos de ejecución.
    std::cout << "\n--- INTERVALOS DE EJECUCION ---\n";

    for (const auto& interval : result.intervals) {
        std::cout
        << "PID: " << interval.pid
        << " | From: " << interval.startTime
        << " | To: " << interval.endTime
        << '\n';
}

}