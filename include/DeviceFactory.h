#pragma once
#include "Device.h"
#include "Exceptions.h"
#include "Router.h"
#include "Server.h"
#include "Workstation.h"
#include <algorithm>
#include <cctype>
#include <memory>
#include <string>

namespace netops {

class DeviceFactory {
public:
    static std::unique_ptr<Device> create(const std::string& type,
                                          const std::string& id,
                                          const std::string& hostname,
                                          const std::string& ip,
                                          DeviceStatus status = DeviceStatus::Online,
                                          double latencyMs = 10.0,
                                          double cpuUsage = 20.0,
                                          double extraMetric = 0.0) {
        std::string lower = type;
        std::transform(lower.begin(), lower.end(), lower.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        if (lower == "router") {
            return std::make_unique<Router>(id, hostname, ip, status, latencyMs, cpuUsage, extraMetric);
        }
        if (lower == "server") {
            return std::make_unique<Server>(id, hostname, ip, status, latencyMs, cpuUsage, extraMetric);
        }
        if (lower == "workstation") {
            return std::make_unique<Workstation>(id, hostname, ip, status, latencyMs, cpuUsage, extraMetric);
        }
        throw InvalidInputException("Unknown device type '" + type + "'. Use Router, Server, or Workstation.");
    }
};

} // namespace netops
