#pragma once

#include <cstdint>
#include <string>

namespace procmon {

std::string formatBytesFromKB(std::uint64_t kb);
std::string formatBytes(std::uint64_t bytes);
std::string formatDuration(double seconds);
std::string percentBar(double percent, int width);
std::string toLower(std::string value);
std::string trim(std::string value);

} // namespace procmon
