#include "procmon/dashboard.hpp"

#include "procmon/format.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>

namespace procmon {

namespace {

constexpr const char* reset = "\033[0m";
constexpr const char* red = "\033[31m";
constexpr const char* yellow = "\033[33m";
constexpr const char* green = "\033[32m";
constexpr const char* cyan = "\033[36m";
constexpr const char* dim = "\033[2m";

const char* colorForPercent(double percent, const DashboardOptions& options) {
    if (!options.color) {
        return "";
    }
    if (percent >= 85.0) {
        return red;
    }
    if (percent >= 65.0) {
        return yellow;
    }
    return green;
}

const char* maybeReset(const DashboardOptions& options) {
    return options.color ? reset : "";
}

std::vector<ProcessInfo> filteredProcesses(const std::vector<ProcessInfo>& processes, const DashboardOptions& options) {
    std::vector<ProcessInfo> filtered;
    const auto needle = toLower(options.filter);

    for (const auto& process : processes) {
        const auto haystack = toLower(process.name + " " + process.state + " " + std::to_string(process.pid));
        if (needle.empty() || haystack.find(needle) != std::string::npos) {
            filtered.push_back(process);
        }
    }

    if (options.sortBy == "pid") {
        std::sort(filtered.begin(), filtered.end(), [](const auto& left, const auto& right) {
            return left.pid < right.pid;
        });
    } else if (options.sortBy == "name") {
        std::sort(filtered.begin(), filtered.end(), [](const auto& left, const auto& right) {
            return left.name < right.name;
        });
    } else if (options.sortBy == "threads") {
        std::sort(filtered.begin(), filtered.end(), [](const auto& left, const auto& right) {
            return left.threads > right.threads;
        });
    } else {
        std::sort(filtered.begin(), filtered.end(), [](const auto& left, const auto& right) {
            return left.vmRSSKB > right.vmRSSKB;
        });
    }

    if (static_cast<int>(filtered.size()) > options.maxProcesses) {
        filtered.resize(static_cast<std::size_t>(options.maxProcesses));
    }

    return filtered;
}

} // namespace

void renderDashboard(const SystemSnapshot& snapshot, const DashboardOptions& options) {
    const auto memoryPercent = snapshot.memory.usedPercent();
    const auto shownProcesses = filteredProcesses(snapshot.processes, options);
    const auto diskReadBytes = snapshot.disk.readSectors * 512;
    const auto diskWriteBytes = snapshot.disk.writtenSectors * 512;

    std::cout << "\033[2J\033[H";
    if (options.color) {
        std::cout << cyan;
    }
    std::cout << "PROC MONITOR";
    if (options.color) {
        std::cout << reset;
    }
    std::cout << "  ";
    if (options.color) {
        std::cout << dim;
    }
    std::cout << "root=" << options.procRoot.string() << " sort=" << options.sortBy;
    if (!options.filter.empty()) {
        std::cout << " filter=\"" << options.filter << "\"";
    }
    std::cout << maybeReset(options) << "\n\n";

    std::cout << "CPU    " << colorForPercent(snapshot.cpuPercent, options) << '[' << percentBar(snapshot.cpuPercent, 30)
              << "] " << std::fixed << std::setprecision(1) << snapshot.cpuPercent << '%' << maybeReset(options);
    if (snapshot.cpuPercent >= options.cpuAlert) {
        std::cout << "  ALERT";
    }
    std::cout << '\n';

    std::cout << "Memory " << colorForPercent(memoryPercent, options) << '[' << percentBar(memoryPercent, 30) << "] "
              << std::fixed << std::setprecision(1) << memoryPercent << '%' << maybeReset(options) << "  "
              << formatBytesFromKB(snapshot.memory.usedKB()) << " used / "
              << formatBytesFromKB(snapshot.memory.totalKB) << " total";
    if (memoryPercent >= options.memoryAlert) {
        std::cout << "  ALERT";
    }
    std::cout << "\n\n";

    std::cout << "Load   " << snapshot.load.oneMinute << " " << snapshot.load.fiveMinutes << " "
              << snapshot.load.fifteenMinutes << "  tasks " << snapshot.load.runningTasks << '/'
              << snapshot.load.totalTasks << "  uptime " << formatDuration(snapshot.uptimeSeconds) << '\n';

    std::cout << "Net    RX " << formatBytes(snapshot.network.rxBytes) << "  TX "
              << formatBytes(snapshot.network.txBytes) << "  interfaces "
              << snapshot.network.interfaces.size() << '\n';

    std::cout << "Disk   Read " << formatBytes(diskReadBytes) << "  Written "
              << formatBytes(diskWriteBytes) << "  devices " << snapshot.disk.devices << "\n\n";

    std::cout << std::left << std::setw(8) << "PID" << std::setw(24) << "NAME" << std::setw(18) << "STATE"
              << std::right << std::setw(12) << "RSS" << std::setw(12) << "VSZ" << std::setw(9) << "THR"
              << '\n';
    std::cout << std::string(83, '-') << '\n';

    for (const auto& process : shownProcesses) {
        std::cout << std::left << std::setw(8) << process.pid
                  << std::setw(24) << process.name.substr(0, 23)
                  << std::setw(18) << process.state.substr(0, 17)
                  << std::right << std::setw(12) << formatBytesFromKB(process.vmRSSKB)
                  << std::setw(12) << formatBytesFromKB(process.vmSizeKB)
                  << std::setw(9) << process.threads << '\n';
    }

    std::cout << "\nPress Ctrl+C to quit.\n" << std::flush;
}

} // namespace procmon
