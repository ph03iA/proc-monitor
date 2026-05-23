#include "procmon/disk.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace procmon {

namespace {

bool shouldSkipDevice(const std::string& name) {
    return name.rfind("loop", 0) == 0 || name.rfind("ram", 0) == 0;
}

} // namespace

DiskTotals parseDiskstats(std::istream& input) {
    DiskTotals totals;
    std::string line;

    while (std::getline(input, line)) {
        std::istringstream stream(line);
        std::vector<std::string> fields;
        std::string field;
        while (stream >> field) {
            fields.push_back(field);
        }

        if (fields.size() < 10 || shouldSkipDevice(fields[2])) {
            continue;
        }

        totals.readSectors += std::stoull(fields[5]);
        totals.writtenSectors += std::stoull(fields[9]);
        ++totals.devices;
    }

    return totals;
}

DiskTotals readDiskTotals(const std::filesystem::path& procRoot) {
    std::ifstream input(procRoot / "diskstats");
    if (!input) {
        throw std::runtime_error("could not read " + (procRoot / "diskstats").string());
    }
    return parseDiskstats(input);
}

} // namespace procmon
