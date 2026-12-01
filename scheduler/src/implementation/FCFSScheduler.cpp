#include "FCFSScheduler.hpp"

void FCFSScheduler::addProcess(Process process) {
    readyQueue.push(std::move(process));
}

Process FCFSScheduler::selectNext() {
    if (!hasProcesses()) {
        throw std::runtime_error("Ready queue is empty.");
    }

    Process process = std::move(readyQueue.front());
    readyQueue.pop();

    return process;
}

bool FCFSScheduler::hasProcesses() const {
    return !readyQueue.empty();
}

int64_t FCFSScheduler::getExecutionLimit(
    const Process& process
) const {
    return process.remainingTime;
}

bool FCFSScheduler::shouldPreempt(
    const Process& runningProcess
) const {
    return false;
}