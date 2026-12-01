#pragma once

#include <cstdint>

class SimulationClock {
private:
    int64_t currentTime = 0;

public:
    int64_t now() const;

    void advance(int64_t duration);

    void reset();
};