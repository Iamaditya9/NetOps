#pragma once
#include <stdexcept>
#include <string>

namespace netops {

class NetOpsException : public std::runtime_error {
public:
    explicit NetOpsException(const std::string& msg) : std::runtime_error(msg) {}
};

class DeviceNotFoundException : public NetOpsException {
public:
    explicit DeviceNotFoundException(const std::string& id)
        : NetOpsException("Device not found: " + id) {}
};

class DuplicateDeviceException : public NetOpsException {
public:
    explicit DuplicateDeviceException(const std::string& key)
        : NetOpsException("Duplicate device ID or IP address: " + key) {}
};

class InvalidInputException : public NetOpsException {
public:
    explicit InvalidInputException(const std::string& msg)
        : NetOpsException("Invalid input: " + msg) {}
};

class StorageException : public NetOpsException {
public:
    explicit StorageException(const std::string& msg)
        : NetOpsException("Storage error: " + msg) {}
};

} // namespace netops
