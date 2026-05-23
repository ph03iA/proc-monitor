#pragma once

#include <cstdint>
#include <filesystem>
#include <istream>
#include <string>
#include <vector>

namespace procmon {

struct NetworkInterface {
    std::string name;
    std::uint64_t rxBytes = 0;
    std::uint64_t txBytes = 0;
};

struct NetworkTotals {
    std::uint64_t rxBytes = 0;
    std::uint64_t txBytes = 0;
    std::vector<NetworkInterface> interfaces;
};

NetworkTotals parseNetDev(std::istream& input);
NetworkTotals readNetworkTotals(const std::filesystem::path& procRoot);

} // namespace procmon
