#pragma once

#include "IScheduler.hpp"
#include "SchedulingResult.hpp"

class FCFSScheduler : public IScheduler {
private:
    int64_t currentTime = 0;
    void sortByArrival(
        std::vector<Process>& processes
    );

    void executeProcess(
        Process& process,
        int64_t& currentTime,
        SchedulingResult& result
    );

public:

    SchedulingResult schedule(
        std::queue<Process> processes
    ) override;
};