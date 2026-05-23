#pragma once

#include <cstdint>
#include <filesystem>
#include <istream>

namespace procmon {

struct MemoryInfo {
    std::uint64_t totalKB = 0;
    std::uint64_t freeKB = 0;
    std::uint64_t availableKB = 0;
    std::uint64_t buffersKB = 0;
    std::uint64_t cachedKB = 0;

    [[nodiscard]] std::uint64_t usedKB() const;
    [[nodiscard]] double usedPercent() const;
};

MemoryInfo parseMeminfo(std::istream& input);
MemoryInfo readMemoryInfo(const std::filesystem::path& procRoot);

} // namespace procmon
