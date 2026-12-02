#include "ProcessTracker.hpp"

std::optional<ProcessInfo> ProcessTracker::track(
    const SchedSwitchEvent& event
) {
    std::optional<ProcessInfo> terminatedProcess;

    // 01. Buscar el proceso que abandona la CPU.
    auto itPrev = processMap.find(event.prevPid);

    if (itPrev != processMap.end()) {

        ProcessInfo& process = itPrev->second;

        // 02. Acumular tiempo de ejecución.
        if (process.lastTimestamp != -1 &&
            event.timestamp >= process.lastTimestamp) {

            process.cumulativeTime +=
                event.timestamp - process.lastTimestamp;
        }

        process.lastTimestamp = -1;

        // 03. Verificar si terminó.
        if (event.prevState == "X" ||
            event.prevState == "Z") {

            if (process.cumulativeTime > 0) {
                terminatedProcess = process;
            }

            processMap.erase(itPrev);
        }
    }

    // 04. Ignorar el proceso Idle.
    if (event.nextPid == 0) {
        return terminatedProcess;
    }

    // 05. Buscar el proceso que ingresa a la CPU.
    auto itNext = processMap.find(event.nextPid);

    if (itNext != processMap.end()) {

        itNext->second.lastTimestamp = event.timestamp;

    } else {

        ProcessInfo process;

        process.comm = event.nextComm;
        process.pid = event.nextPid;
        process.prio = event.nextPrio;
        process.lastTimestamp = event.timestamp;
        process.cumulativeTime = 0;

        processMap.emplace(event.nextPid, process);
    }

    // 06. Devolver el proceso terminado, si existe.
    return terminatedProcess;
}

void ProcessTracker::reset() {
    processMap.clear();
}