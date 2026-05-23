#include "procmon/format.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace procmon {

std::string formatBytesFromKB(std::uint64_t kb) {
    return formatBytes(kb * 1024);
}

std::string formatBytes(std::uint64_t bytes) {
    static constexpr const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    double value = static_cast<double>(bytes);
    int unit = 0;
    while (value >= 1024.0 && unit < 4) {
        value /= 1024.0;
        ++unit;
    }

    std::ostringstream out;
    out << std::fixed << std::setprecision(unit == 0 ? 0 : 1) << value << ' ' << units[unit];
    return out.str();
}

std::string formatDuration(double seconds) {
    auto total = static_cast<std::uint64_t>(seconds);
    const auto days = total / 86400;
    total %= 86400;
    const auto hours = total / 3600;
    total %= 3600;
    const auto minutes = total / 60;

    std::ostringstream out;
    if (days > 0) {
        out << days << "d ";
    }
    out << hours << "h " << minutes << "m";
    return out.str();
}

std::string percentBar(double percent, int width) {
    const int filled = std::clamp(static_cast<int>((percent / 100.0) * width), 0, width);
    std::string bar;
    bar.reserve(static_cast<std::size_t>(width));
    for (int i = 0; i < width; ++i) {
        bar.push_back(i < filled ? '#' : '-');
    }
    return bar;
}

std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

std::string trim(std::string value) {
    auto notSpace = [](unsigned char ch) { return !std::isspace(ch); };
    value.erase(value.begin(), std::find_if(value.begin(), value.end(), notSpace));
    value.erase(std::find_if(value.rbegin(), value.rend(), notSpace).base(), value.end());
    return value;
}

} // namespace procmon
