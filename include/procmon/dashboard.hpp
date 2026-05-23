#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "procmon/disk.hpp"
#include "procmon/load.hpp"
#include "procmon/memory.hpp"
#include "procmon/network.hpp"
#include "procmon/process.hpp"

namespace procmon {

struct SystemSnapshot {
    double cpuPercent = 0.0;
    MemoryInfo memory;
    LoadAverage load;
    double uptimeSeconds = 0.0;
    NetworkTotals network;
    DiskTotals disk;
    std::vector<ProcessInfo> processes;
};

struct DashboardOptions {
    std::filesystem::path procRoot = "/proc";
    std::string sortBy = "memory";
    std::string filter;
    int maxProcesses = 12;
    double cpuAlert = 90.0;
    double memoryAlert = 90.0;
    bool color = true;
};

void renderDashboard(const SystemSnapshot& snapshot, const DashboardOptions& options);

} // namespace procmon
