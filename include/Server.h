#pragma once
#include "Device.h"

namespace netops {

class Server final : public Device {
public:
    Server(std::string id, std::string hostname, std::string ip,
           DeviceStatus status = DeviceStatus::Online,
           double latencyMs = 12.0, double cpuUsage = 35.0,
           double memoryUsagePct = 45.0);

    std::string getType() const override { return "Server"; }
    double getLatencyThreshold() const noexcept override { return 100.0; }
    double getCpuThreshold() const noexcept override { return 85.0; }
    std::string runDiagnostics() const override;
    std::string getExtraMetricLabel() const override { return "Memory(%)"; }
    double getExtraMetricValue() const noexcept override { return memoryUsagePct_; }
    void setExtraMetricValue(double val) override;

private:
    double memoryUsagePct_;
};

} // namespace netops
