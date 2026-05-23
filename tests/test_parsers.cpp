#include "procmon/cpu.hpp"
#include "procmon/disk.hpp"
#include "procmon/load.hpp"
#include "procmon/memory.hpp"
#include "procmon/network.hpp"
#include "procmon/process.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <sstream>
#include <string>

namespace {

bool closeEnough(double left, double right) {
    return std::fabs(left - right) < 0.01;
}

} // namespace

int main() {
    {
        const auto previous = procmon::parseCpuSnapshotLine("cpu  100 0 50 850 0 0 0 0 0 0");
        const auto current = procmon::parseCpuSnapshotLine("cpu  150 0 100 900 0 0 0 0 0 0");
        assert(previous.has_value());
        assert(current.has_value());
        assert(closeEnough(procmon::cpuUsagePercent(*previous, *current), 66.666));
    }

    {
        std::istringstream input(
            "MemTotal: 1000 kB\n"
            "MemFree: 100 kB\n"
            "MemAvailable: 250 kB\n"
            "Buffers: 20 kB\n"
            "Cached: 80 kB\n");
        const auto memory = procmon::parseMeminfo(input);
        assert(memory.totalKB == 1000);
        assert(memory.usedKB() == 750);
        assert(closeEnough(memory.usedPercent(), 75.0));
    }

    {
        const auto load = procmon::parseLoadAverageLine("0.42 0.31 0.20 2/512 4567");
        assert(load.has_value());
        assert(closeEnough(load->oneMinute, 0.42));
        assert(load->runningTasks == 2);
        assert(load->totalTasks == 512);
    }

    {
        std::istringstream input(
            "Inter-|   Receive                                                |  Transmit\n"
            " face |bytes    packets errs drop fifo frame compressed multicast|bytes    packets errs drop fifo colls carrier compressed\n"
            "  eth0: 2048 10 0 0 0 0 0 0 4096 20 0 0 0 0 0 0\n"
            "    lo: 1024 5 0 0 0 0 0 0 1024 5 0 0 0 0 0 0\n");
        const auto network = procmon::parseNetDev(input);
        assert(network.rxBytes == 3072);
        assert(network.txBytes == 5120);
        assert(network.interfaces.size() == 2);
    }

    {
        std::istringstream input(
            "8 0 sda 100 0 2000 0 80 0 3000 0 0 0 0 0 0 0 0 0 0\n"
            "7 0 loop0 1 0 10 0 1 0 10 0 0 0 0 0 0 0 0 0 0\n");
        const auto disk = procmon::parseDiskstats(input);
        assert(disk.readSectors == 2000);
        assert(disk.writtenSectors == 3000);
        assert(disk.devices == 1);
    }

    {
        const std::string status =
            "Name:\tprocmon\n"
            "State:\tR (running)\n"
            "VmSize:\t  120000 kB\n"
            "VmRSS:\t    4096 kB\n"
            "Threads:\t4\n";
        const auto process = procmon::parseProcessStatus(123, status);
        assert(process.has_value());
        assert(process->pid == 123);
        assert(process->name == "procmon");
        assert(process->vmRSSKB == 4096);
        assert(process->threads == 4);
    }

    {
        const auto root = std::filesystem::path("tests/fixtures/proc");
        assert(procmon::readMemoryInfo(root).totalKB == 8000000);
        assert(closeEnough(procmon::readLoadAverage(root).oneMinute, 0.42));
        assert(closeEnough(procmon::readUptimeSeconds(root), 12345.67));
        assert(procmon::readNetworkTotals(root).rxBytes == 3072);
        assert(procmon::readDiskTotals(root).readSectors == 7000);
        assert(procmon::readProcesses(root).size() == 2);
    }

    return 0;
}
