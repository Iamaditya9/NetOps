#pragma once
#include <string>

namespace netops {

enum class DeviceStatus { Online, Degraded, Offline };

std::string statusToString(DeviceStatus status);
DeviceStatus stringToStatus(const std::string& s);

class Device {
public:
    Device(std::string id, std::string hostname, std::string ip,
           DeviceStatus status = DeviceStatus::Online,
           double latencyMs = 10.0, double cpuUsage = 15.0);

    virtual ~Device() = default;

    // Pure virtual methods — enforced runtime polymorphism
    virtual std::string getType() const = 0;
    virtual double getLatencyThreshold() const noexcept = 0;
    virtual double getCpuThreshold() const noexcept = 0;
    virtual std::string runDiagnostics() const = 0;
    virtual std::string getExtraMetricLabel() const = 0;
    virtual double getExtraMetricValue() const noexcept = 0;
    virtual void setExtraMetricValue(double val) = 0;

    // Common accessors
    const std::string& getId() const noexcept { return id_; }
    const std::string& getHostname() const noexcept { return hostname_; }
    const std::string& getIpAddress() const noexcept { return ip_; }
    DeviceStatus getStatus() const noexcept { return status_; }
    double getLatencyMs() const noexcept { return latencyMs_; }
    double getCpuUsage() const noexcept { return cpuUsage_; }

    // Mutators with validation
    void setHostname(const std::string& hostname);
    void setIpAddress(const std::string& ip);
    void setStatus(DeviceStatus status) noexcept { status_ = status; }
    void updateMetrics(double latencyMs, double cpuUsage);

    std::string summaryLine() const;
    std::string serialize() const;

    static bool isValidIp(const std::string& ip);

protected:
    std::string id_;
    std::string hostname_;
    std::string ip_;
    DeviceStatus status_;
    double latencyMs_;
    double cpuUsage_;
};

} // namespace netops
