#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

namespace procmon {

struct LoadAverage {
    double oneMinute = 0.0;
    double fiveMinutes = 0.0;
    double fifteenMinutes = 0.0;
    int runningTasks = 0;
    int totalTasks = 0;
    int lastPID = 0;
};

std::optional<LoadAverage> parseLoadAverageLine(const std::string& line);
LoadAverage readLoadAverage(const std::filesystem::path& procRoot);
double readUptimeSeconds(const std::filesystem::path& procRoot);

} // namespace procmon
