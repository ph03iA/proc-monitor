#include "procmon/cpu.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace procmon {

std::uint64_t CpuSnapshot::idleTicks() const {
    return idle + iowait;
}

std::uint64_t CpuSnapshot::totalTicks() const {
    return user + nice + system + idle + iowait + irq + softirq + steal + guest + guestNice;
}

std::optional<CpuSnapshot> parseCpuSnapshotLine(const std::string& line) {
    std::istringstream stream(line);
    std::string label;
    CpuSnapshot snapshot;

    stream >> label;
    if (label != "cpu") {
        return std::nullopt;
    }

    stream >> snapshot.user >> snapshot.nice >> snapshot.system >> snapshot.idle >> snapshot.iowait >>
        snapshot.irq >> snapshot.softirq >> snapshot.steal >> snapshot.guest >> snapshot.guestNice;

    if (snapshot.totalTicks() == 0) {
        return std::nullopt;
    }
    return snapshot;
}

CpuSnapshot readCpuSnapshot(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "stat");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "stat").string());
    }

    std::string line;
    std::getline(input, line);
    auto snapshot = parseCpuSnapshotLine(line);
    if (!snapshot) {
        throw std::runtime_error("could not parse cpu line from /proc/stat");
    }
    return *snapshot;
}

double cpuUsagePercent(const CpuSnapshot& previous, const CpuSnapshot& current) {
    const auto previousTotal = previous.totalTicks();
    const auto currentTotal = current.totalTicks();
    if (currentTotal <= previousTotal) {
        return 0.0;
    }

    const auto totalDelta = currentTotal - previousTotal;
    const auto idleDelta = current.idleTicks() > previous.idleTicks() ? current.idleTicks() - previous.idleTicks() : 0;
    const auto workDelta = totalDelta > idleDelta ? totalDelta - idleDelta : 0;

    return static_cast<double>(workDelta) / static_cast<double>(totalDelta) * 100.0;
}

} // namespace procmon
