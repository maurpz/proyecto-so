#include "TraceReader.hpp"

bool TraceReader::open(const std::string& path) {
    if (file.is_open()) {
        return false;
    }

    file.clear();
    file.open(path);

    return file.is_open();
}

bool TraceReader::readLine(std::string& line) {
    return static_cast<bool>(
        std::getline(file, line)
    );
}

bool TraceReader::isOpen() const {
    return file.is_open();
}

void TraceReader::close() {
    if (file.is_open()) {
        file.close();
    }
}