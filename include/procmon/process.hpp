#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace procmon {

struct ProcessInfo {
    int pid = 0;
    std::string name;
    std::string state;
    std::uint64_t vmRSSKB = 0;
    std::uint64_t vmSizeKB = 0;
    int threads = 0;
};

std::optional<ProcessInfo> parseProcessStatus(int pid, const std::string& content);
std::vector<ProcessInfo> readProcesses(const std::filesystem::path& procRoot);

} // namespace procmon
