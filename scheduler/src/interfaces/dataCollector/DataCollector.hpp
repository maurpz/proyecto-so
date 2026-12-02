#pragma once

#include <atomic>

#include "TraceReader.hpp"
#include "SchedSwitchParser.hpp"
#include "ProcessTracker.hpp"
#include "CapturedProcess.hpp"
#include "ThreadSafeQueue.hpp"

class DataCollector {
private:
    TraceReader reader;
    SchedSwitchParser parser;
    ProcessTracker tracker;

    ThreadSafeQueue<CapturedProcess>& outputQueue;

    std::atomic<bool> running{false};

public:
    explicit DataCollector(
        ThreadSafeQueue<CapturedProcess>& outputQueue
    );

    void run();

    void stop();

    bool isRunning() const;
};