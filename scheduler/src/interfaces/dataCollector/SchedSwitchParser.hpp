#pragma once

#include <string>
#include <optional>
#include "SchedSwitchEvent.hpp"

class SchedSwitchParser {
private:
    std::string extractField(
        const std::string& line,
        const std::string& fieldName
    ) const;

    int extractCpu(
        const std::string& line
    ) const;

    int64_t extractTimestamp(
        const std::string& line
    ) const;

public:
    std::optional<SchedSwitchEvent> parseEvent(
        const std::string& line
    ) const;
};