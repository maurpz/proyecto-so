#pragma once

#include <fstream>
#include <string>

class TraceReader {
private:
    std::ifstream file;

public:
    bool open(const std::string& path);

    bool readLine(std::string& line);

    bool isOpen() const;

    void close();
};