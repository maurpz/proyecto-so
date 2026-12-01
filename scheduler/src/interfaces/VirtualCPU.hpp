#pragma once

#include <optional>
#include "Process.hpp"

class VirtualCPU {
private:
    std::optional<Process> currentProcess;

public:
    void loadProcess(Process process);

    Process removeProcess();

    int64_t execute(int64_t duration);

    bool isIdle() const;

    bool hasFinished() const;

    const Process& getCurrentProcess() const;

    void verifyIfProcessIsLoaded() const;
};