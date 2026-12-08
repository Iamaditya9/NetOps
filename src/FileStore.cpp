#include "FileStore.h"
#include "DeviceFactory.h"
#include "Exceptions.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace netops {

void FileStore::saveDevices(const std::string& filepath,
                            const std::vector<const Device*>& devices) {
    std::filesystem::path p(filepath);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }

    std::ofstream out(filepath);
    if (!out.is_open()) {
        throw StorageException("Unable to open file for writing: " + filepath);
    }

    for (const auto* dev : devices) {
        out << dev->serialize() << "\n";
    }
}

std::vector<std::unique_ptr<Device>> FileStore::loadDevices(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        throw StorageException("Unable to open file for reading: " + filepath);
    }

    std::vector<std::unique_ptr<Device>> result;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::vector<std::string> fields;
        std::string token;
        while (std::getline(iss, token, '|')) {
            fields.push_back(token);
        }
        if (fields.size() != 8) {
            throw StorageException("Corrupted record in file: " + line);
        }

        auto dev = DeviceFactory::create(
            fields[1],                       // type
            fields[0],                       // id
            fields[2],                       // hostname
            fields[3],                       // ip
            stringToStatus(fields[4]),       // status
            std::stod(fields[5]),            // latency
            std::stod(fields[6]),            // cpu
            std::stod(fields[7])             // extra metric
        );
        result.emplace_back(std::move(dev));
    }
    return result;
}

} // namespace netops
