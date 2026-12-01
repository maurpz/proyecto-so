#include "VirtualCPU.hpp"

void VirtualCPU::loadProcess(Process process) {
    if (!isIdle()) {
        throw std::runtime_error("CPU is already occupied.");
    }

    currentProcess = std::move(process);
}

void VirtualCPU::verifyIfProcessIsLoaded() const {
    if (!currentProcess.has_value()) {
        throw std::runtime_error("No process is currently loaded.");
    }
}

Process VirtualCPU::removeProcess() {
    verifyIfProcessIsLoaded();
    Process removedProcess = std::move(currentProcess.value());
    currentProcess.reset();
    return removedProcess;
}

int64_t VirtualCPU::execute(int64_t duration) {
    verifyIfProcessIsLoaded();

    Process& process = currentProcess.value();
    int64_t timeExecuted = std::min(duration, process.remainingTime);
    process.remainingTime -= timeExecuted;

    return timeExecuted;
}

bool VirtualCPU::isIdle() const {
    return !currentProcess.has_value();
}

bool VirtualCPU::hasFinished() const {
    verifyIfProcessIsLoaded();
    return currentProcess->remainingTime <= 0;
}

const Process& VirtualCPU::getCurrentProcess() const {
    verifyIfProcessIsLoaded();
    return currentProcess.value();
}