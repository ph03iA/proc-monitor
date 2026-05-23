#pragma once

#include <cstdint>
#include <filesystem>
#include <istream>

namespace procmon {

struct DiskTotals {
    std::uint64_t readSectors = 0;
    std::uint64_t writtenSectors = 0;
    int devices = 0;
};

DiskTotals parseDiskstats(std::istream& input);
DiskTotals readDiskTotals(const std::filesystem::path& procRoot);

} // namespace procmon
