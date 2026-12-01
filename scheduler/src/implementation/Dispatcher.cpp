#include "Dispatcher.hpp"

void Dispatcher::dispatch(
    VirtualCPU& cpu,
    Process process,
    int64_t currentTime
) {
    if(!process.hasStarted()) {
        process.firstStartTime = currentTime;
    }
    cpu.loadProcess(process);
    cpu.execute(currentTime);
}

Process Dispatcher::preempt(VirtualCPU& cpu) {
    return cpu.removeProcess();
}

Process Dispatcher::complete(
    VirtualCPU& cpu,
    int64_t currentTime
) {
    Process process = cpu.removeProcess();
    process.completionTime = currentTime;
    return process;
}