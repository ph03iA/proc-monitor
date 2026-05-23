#include "procmon/network.hpp"

#include "procmon/format.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace procmon {

NetworkTotals parseNetDev(std::istream& input) {
    NetworkTotals totals;
    std::string line;

    std::getline(input, line);
    std::getline(input, line);

    while (std::getline(input, line)) {
        const auto colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }

        NetworkInterface iface;
        iface.name = trim(line.substr(0, colon));

        std::istringstream values(line.substr(colon + 1));
        std::uint64_t ignored = 0;
        values >> iface.rxBytes;
        for (int i = 0; i < 7; ++i) {
            values >> ignored;
        }
        values >> iface.txBytes;

        if (!values) {
            continue;
        }

        totals.rxBytes += iface.rxBytes;
        totals.txBytes += iface.txBytes;
        totals.interfaces.push_back(iface);
    }

    return totals;
}

NetworkTotals readNetworkTotals(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "net" / "dev");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "net" / "dev").string());
    }
    return parseNetDev(input);
}

} // namespace procmon
