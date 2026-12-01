#include "SimulationClock.hpp"

int64_t SimulationClock::now() const {
    return currentTime;
}

void SimulationClock::advance(int64_t duration) {
    currentTime += duration;
}

void SimulationClock::reset() {
    currentTime = 0;
}