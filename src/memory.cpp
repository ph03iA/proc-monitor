#include "procmon/memory.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace procmon {

std::uint64_t MemoryInfo::usedKB() const {
    if (totalKB <= availableKB) {
        return 0;
    }
    return totalKB - availableKB;
}

double MemoryInfo::usedPercent() const {
    if (totalKB == 0) {
        return 0.0;
    }
    return static_cast<double>(usedKB()) / static_cast<double>(totalKB) * 100.0;
}

MemoryInfo parseMeminfo(std::istream& input) {
    MemoryInfo memory;
    bool hasAvailable = false;
    std::string key;
    std::uint64_t value = 0;
    std::string unit;

    while (input >> key >> value >> unit) {
        if (!key.empty() && key.back() == ':') {
            key.pop_back();
        }

        if (key == "MemTotal") {
            memory.totalKB = value;
        } else if (key == "MemFree") {
            memory.freeKB = value;
        } else if (key == "MemAvailable") {
            memory.availableKB = value;
            hasAvailable = true;
        } else if (key == "Buffers") {
            memory.buffersKB = value;
        } else if (key == "Cached") {
            memory.cachedKB = value;
        }
    }

    if (!hasAvailable) {
        memory.availableKB = memory.freeKB + memory.buffersKB + memory.cachedKB;
    }
    return memory;
}

MemoryInfo readMemoryInfo(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "meminfo");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "meminfo").string());
    }
    return parseMeminfo(input);
}

} // namespace procmon
