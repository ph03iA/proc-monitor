#include "procmon/cpu.hpp"
#include "procmon/dashboard.hpp"
#include "procmon/disk.hpp"
#include "procmon/load.hpp"
#include "procmon/memory.hpp"
#include "procmon/network.hpp"
#include "procmon/process.hpp"

#include <atomic>
#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

namespace {

std::atomic_bool running = true;

struct CliOptions {
    procmon::DashboardOptions dashboard;
    int intervalSeconds = 1;
    bool once = false;
};

void handleSignal(int) {
    running = false;
}

void printHelp() {
    std::cout << "Usage: procmon [options]\n\n"
              << "Options:\n"
              << "  --proc-root <path>     Proc filesystem root (default: /proc)\n"
              << "  --interval <seconds>   Refresh interval (default: 1)\n"
              << "  --once                 Render one snapshot and exit\n"
              << "  --sort <field>         Sort processes by memory, pid, name, or threads\n"
              << "  --filter <text>        Show processes matching text\n"
              << "  --max-procs <count>    Number of processes to show (default: 12)\n"
              << "  --cpu-alert <percent>  CPU alert threshold (default: 90)\n"
              << "  --mem-alert <percent>  Memory alert threshold (default: 90)\n"
              << "  --no-color             Disable ANSI colors\n"
              << "  --help                 Show this help\n";
}

std::string requireValue(int& index, int argc, char* argv[], const std::string& flag) {
    if (index + 1 >= argc) {
        throw std::invalid_argument(flag + " requires a value");
    }
    ++index;
    return argv[index];
}

CliOptions parseArgs(int argc, char* argv[]) {
    CliOptions options;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help") {
            printHelp();
            std::exit(0);
        } else if (arg == "--proc-root") {
            options.dashboard.procRoot = requireValue(i, argc, argv, arg);
        } else if (arg == "--interval") {
            options.intervalSeconds = std::max(1, std::stoi(requireValue(i, argc, argv, arg)));
        } else if (arg == "--once") {
            options.once = true;
        } else if (arg == "--sort") {
            options.dashboard.sortBy = requireValue(i, argc, argv, arg);
        } else if (arg == "--filter") {
            options.dashboard.filter = requireValue(i, argc, argv, arg);
        } else if (arg == "--max-procs") {
            options.dashboard.maxProcesses = std::max(1, std::stoi(requireValue(i, argc, argv, arg)));
        } else if (arg == "--cpu-alert") {
            options.dashboard.cpuAlert = std::stod(requireValue(i, argc, argv, arg));
        } else if (arg == "--mem-alert") {
            options.dashboard.memoryAlert = std::stod(requireValue(i, argc, argv, arg));
        } else if (arg == "--no-color") {
            options.dashboard.color = false;
        } else {
            throw std::invalid_argument("unknown option: " + arg);
        }
    }

    return options;
}

procmon::SystemSnapshot collectSnapshot(const std::filesystem::path& procRoot,
                                        const procmon::CpuSnapshot& previousCpu,
                                        const procmon::CpuSnapshot& currentCpu) {
    procmon::SystemSnapshot snapshot;
    snapshot.cpuPercent = procmon::cpuUsagePercent(previousCpu, currentCpu);
    snapshot.memory = procmon::readMemoryInfo(procRoot);
    snapshot.load = procmon::readLoadAverage(procRoot);
    snapshot.uptimeSeconds = procmon::readUptimeSeconds(procRoot);
    snapshot.network = procmon::readNetworkTotals(procRoot);
    snapshot.disk = procmon::readDiskTotals(procRoot);
    snapshot.processes = procmon::readProcesses(procRoot);
    return snapshot;
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const auto options = parseArgs(argc, argv);
        std::signal(SIGINT, handleSignal);
        std::signal(SIGTERM, handleSignal);

        auto previousCpu = procmon::readCpuSnapshot(options.dashboard.procRoot);

        do {
            std::this_thread::sleep_for(std::chrono::seconds(options.intervalSeconds));
            const auto currentCpu = procmon::readCpuSnapshot(options.dashboard.procRoot);
            const auto snapshot = collectSnapshot(options.dashboard.procRoot, previousCpu, currentCpu);
            procmon::renderDashboard(snapshot, options.dashboard);
            previousCpu = currentCpu;
        } while (!options.once && running);

        std::cout << "\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "procmon: " << error.what() << "\n";
        return 1;
    }
}
