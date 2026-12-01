#pragma once

#include <queue>
#include "IScheduler.hpp"

class FCFSScheduler : public IScheduler {
private:
    std::queue<Process> readyQueue;

public:
    void addProcess(Process process) override;

    Process selectNext() override;

    bool hasProcesses() const override;

    int64_t getExecutionLimit(
        const Process& process
    ) const override;

    bool shouldPreempt(
        const Process& runningProcess
    ) const override;
};