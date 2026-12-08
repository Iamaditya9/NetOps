#include "Device.h"
#include "Exceptions.h"
#include <iomanip>
#include <sstream>
#include <utility>

namespace netops {

std::string statusToString(DeviceStatus status) {
    switch (status) {
        case DeviceStatus::Online:   return "Online";
        case DeviceStatus::Degraded: return "Degraded";
        case DeviceStatus::Offline:  return "Offline";
    }
    return "Unknown";
}

DeviceStatus stringToStatus(const std::string& s) {
    if (s == "Online")   return DeviceStatus::Online;
    if (s == "Degraded") return DeviceStatus::Degraded;
    if (s == "Offline")  return DeviceStatus::Offline;
    throw InvalidInputException("Unknown status: " + s);
}

bool Device::isValidIp(const std::string& ip) {
    std::istringstream iss(ip);
    std::string segment;
    int count = 0;
    while (std::getline(iss, segment, '.')) {
        if (segment.empty() || segment.size() > 3) return false;
        for (char c : segment) {
            if (c < '0' || c > '9') return false;
        }
        int val = std::stoi(segment);
        if (val < 0 || val > 255) return false;
        ++count;
    }
    return count == 4 && !ip.empty() && ip.back() != '.';
}

Device::Device(std::string id, std::string hostname, std::string ip,
               DeviceStatus status, double latencyMs, double cpuUsage)
    : id_(std::move(id)), hostname_(std::move(hostname)), ip_(std::move(ip)),
      status_(status), latencyMs_(latencyMs), cpuUsage_(cpuUsage) {
    if (id_.empty() || hostname_.empty()) {
        throw InvalidInputException("Device ID and hostname cannot be empty.");
    }
    if (!isValidIp(ip_)) {
        throw InvalidInputException("Invalid IPv4 address: " + ip_);
    }
    if (latencyMs_ < 0.0 || cpuUsage_ < 0.0 || cpuUsage_ > 100.0) {
        throw InvalidInputException("Latency must be >= 0 and CPU usage must be 0-100%.");
    }
}

void Device::setHostname(const std::string& hostname) {
    if (hostname.empty()) throw InvalidInputException("Hostname cannot be empty.");
    hostname_ = hostname;
}

void Device::setIpAddress(const std::string& ip) {
    if (!isValidIp(ip)) throw InvalidInputException("Invalid IPv4 address: " + ip);
    ip_ = ip;
}

void Device::updateMetrics(double latencyMs, double cpuUsage) {
    if (latencyMs < 0.0 || cpuUsage < 0.0 || cpuUsage > 100.0) {
        throw InvalidInputException("Latency must be >= 0 and CPU usage must be 0-100%.");
    }
    latencyMs_ = latencyMs;
    cpuUsage_ = cpuUsage;
}

std::string Device::summaryLine() const {
    std::ostringstream oss;
    oss << std::left
        << std::setw(8)  << id_
        << std::setw(13) << getType()
        << std::setw(18) << hostname_
        << std::setw(16) << ip_
        << std::setw(10) << statusToString(status_)
        << "Lat:" << std::fixed << std::setprecision(1) << std::setw(6) << latencyMs_ << "ms  "
        << "CPU:" << std::setw(5) << cpuUsage_ << "%  "
        << getExtraMetricLabel() << ":" << getExtraMetricValue();
    return oss.str();
}

std::string Device::serialize() const {
    std::ostringstream oss;
    oss << id_ << "|" << getType() << "|" << hostname_ << "|" << ip_ << "|"
        << statusToString(status_) << "|" << latencyMs_ << "|" << cpuUsage_
        << "|" << getExtraMetricValue();
    return oss.str();
}

} // namespace netops
