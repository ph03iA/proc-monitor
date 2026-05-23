#include "procmon/load.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace procmon {

std::optional<LoadAverage> parseLoadAverageLine(const std::string& line) {
    std::istringstream stream(line);
    LoadAverage load;
    char slash = '\0';

    stream >> load.oneMinute >> load.fiveMinutes >> load.fifteenMinutes >> load.runningTasks >> slash >>
        load.totalTasks >> load.lastPID;

    if (!stream || slash != '/') {
        return std::nullopt;
    }
    return load;
}

LoadAverage readLoadAverage(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "loadavg");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "loadavg").string());
    }

    std::string line;
    std::getline(input, line);
    auto load = parseLoadAverageLine(line);
    if (!load) {
        throw std::runtime_error("could not parse /proc/loadavg");
    }
    return *load;
}

double readUptimeSeconds(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "uptime");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "uptime").string());
    }

    double uptime = 0.0;
    input >> uptime;
    if (!input) {
        throw std::runtime_error("could not parse /proc/uptime");
    }
    return uptime;
}

} // namespace procmon
