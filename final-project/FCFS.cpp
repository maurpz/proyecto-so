#include "FCFSScheduler.hpp"

void FCFSScheduler::executeProcess(Process& process,SchedulingResult& result) {
    ExecutionInterval interval;

    interval.pid = process.pid;
    interval.startTime = currentTime;
    currentTime += process.burstTime;
    interval.endTime = currentTime;

    process.firstStartTime = interval.startTime;
    process.remainingTime = 0;
    process.completionTime = currentTime;

    result.completedProcesses.push_back(process);
    result.intervals.push_back(interval);
    
}

SchedulingResult FCFSScheduler::schedule(std::queue<Process> processes) {
    SchedulingResult result;

    while (!processes.empty()) {
        Process process = processes.front();
        processes.pop();

        executeProcess(process, result);
    }
    return result;
}