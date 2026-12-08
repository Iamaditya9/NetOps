#pragma once
#include "Device.h"
#include <memory>
#include <string>
#include <vector>

namespace netops {

class FileStore {
public:
    static void saveDevices(const std::string& filepath,
                            const std::vector<const Device*>& devices);
    static std::vector<std::unique_ptr<Device>> loadDevices(const std::string& filepath);
};

} // namespace netops
