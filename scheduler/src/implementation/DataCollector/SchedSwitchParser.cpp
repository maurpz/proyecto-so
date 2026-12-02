#include "SchedSwitchParser.hpp"
#include <stdexcept>

std::string SchedSwitchParser::extractField(
    const std::string& line,
    const std::string& fieldName
) const {
    size_t start = line.find(fieldName);

    if (start == std::string::npos) {
        throw std::invalid_argument("Field not found");
    }

    start += fieldName.length();

    size_t end = line.find(' ', start);

    return line.substr(start, end - start);
}

int SchedSwitchParser::extractCpu(
    const std::string& line
) const {
    size_t start = line.find('[');
    size_t end = line.find(']', start);

    if (start == std::string::npos ||
        end == std::string::npos) {
        throw std::invalid_argument("Invalid CPU field");
    }

    return std::stoi(
        line.substr(start + 1, end - start - 1)
    );
}

int64_t SchedSwitchParser::extractTimestamp(
    const std::string& line
) const {
    size_t end = line.find(": sched_switch:");

    if (end == std::string::npos) {
        throw std::invalid_argument("Invalid event");
    }

    size_t start = line.rfind(' ', end) + 1;

    std::string timestamp =
        line.substr(start, end - start);

    size_t dot = timestamp.find('.');

    if (dot == std::string::npos) {
        throw std::invalid_argument("Invalid timestamp");
    }

    int64_t seconds =
        std::stoll(timestamp.substr(0, dot));

    std::string fraction = timestamp.substr(dot + 1);

    fraction.resize(6, '0');

    int64_t microseconds = std::stoll(fraction);

    return seconds * 1000000 + microseconds;
}

std::optional<SchedSwitchEvent>
SchedSwitchParser::parseEvent(
    const std::string& line
) const {
    try {
        SchedSwitchEvent event;

        event.cpu = extractCpu(line);
        event.timestamp = extractTimestamp(line);

        event.prevComm = extractField(line, "prev_comm=");
        event.prevPid = std::stoi(extractField(line, "prev_pid="));
        event.prevPrio = std::stoi(extractField(line, "prev_prio="));
        event.prevState = extractField(line, "prev_state=");

        event.nextComm = extractField(line, "next_comm=");
        event.nextPid = std::stoi(extractField(line, "next_pid="));
        event.nextPrio = std::stoi(extractField(line, "next_prio="));

        return event;

    } catch (const std::invalid_argument&) {
        return std::nullopt;
    } catch (const std::out_of_range&) {
        return std::nullopt;
    }
}