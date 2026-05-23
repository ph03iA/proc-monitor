#include "procmon/process.hpp"

#include "procmon/format.hpp"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace procmon {

namespace {

bool isNumericDirectoryName(const std::string& value) {
    if (value.empty()) {
        return false;
    }
    for (unsigned char ch : value) {
        if (!std::isdigit(ch)) {
            return false;
        }
    }
    return true;
}

std::string readWholeFile(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("could not read " + path.string());
    }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

std::uint64_t parseKBValue(const std::string& value) {
    std::istringstream stream(value);
    std::uint64_t number = 0;
    stream >> number;
    return number;
}

} // namespace

std::optional<ProcessInfo> parseProcessStatus(int pid, const std::string& content) {
    ProcessInfo process;
    process.pid = pid;

    std::istringstream input(content);
    std::string line;
    while (std::getline(input, line)) {
        const auto colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }

        const auto key = line.substr(0, colon);
        const auto value = trim(line.substr(colon + 1));

        if (key == "Name") {
            process.name = value;
        } else if (key == "State") {
            process.state = value;
        } else if (key == "VmRSS") {
            process.vmRSSKB = parseKBValue(value);
        } else if (key == "VmSize") {
            process.vmSizeKB = parseKBValue(value);
        } else if (key == "Threads") {
            process.threads = static_cast<int>(parseKBValue(value));
        }
    }

    if (process.name.empty()) {
        return std::nullopt;
    }
    return process;
}

std::vector<ProcessInfo> readProcesses(const std::filesystem::path& procRoot) {
    std::vector<ProcessInfo> processes;

    for (const auto& entry : std::filesystem::directory_iterator(procRoot)) {
        if (!entry.is_directory()) {
            continue;
        }

        const auto dirname = entry.path().filename().string();
        if (!isNumericDirectoryName(dirname)) {
            continue;
        }

        try {
            const auto pid = std::stoi(dirname);
            const auto content = readWholeFile(entry.path() / "status");
            auto process = parseProcessStatus(pid, content);
            if (process) {
                processes.push_back(*process);
            }
        } catch (const std::exception&) {
            // Processes can exit between directory scanning and file reads.
            continue;
        }
    }

    return processes;
}

} // namespace procmon
