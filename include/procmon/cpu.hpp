#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

namespace procmon {

struct CpuSnapshot {
    std::uint64_t user = 0;
    std::uint64_t nice = 0;
    std::uint64_t system = 0;
    std::uint64_t idle = 0;
    std::uint64_t iowait = 0;
    std::uint64_t irq = 0;
    std::uint64_t softirq = 0;
    std::uint64_t steal = 0;
    std::uint64_t guest = 0;
    std::uint64_t guestNice = 0;

    [[nodiscard]] std::uint64_t idleTicks() const;
    [[nodiscard]] std::uint64_t totalTicks() const;
};

std::optional<CpuSnapshot> parseCpuSnapshotLine(const std::string& line);
CpuSnapshot readCpuSnapshot(const std::filesystem::path& procRoot);
double cpuUsagePercent(const CpuSnapshot& previous, const CpuSnapshot& current);

} // namespace procmon
