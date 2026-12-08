#pragma once
#include "Device.h"

namespace netops {

class Router final : public Device {
public:
    Router(std::string id, std::string hostname, std::string ip,
           DeviceStatus status = DeviceStatus::Online,
           double latencyMs = 8.0, double cpuUsage = 20.0,
           double packetLossPct = 0.2);

    std::string getType() const override { return "Router"; }
    double getLatencyThreshold() const noexcept override { return 50.0; }
    double getCpuThreshold() const noexcept override { return 80.0; }
    std::string runDiagnostics() const override;
    std::string getExtraMetricLabel() const override { return "PacketLoss(%)"; }
    double getExtraMetricValue() const noexcept override { return packetLossPct_; }
    void setExtraMetricValue(double val) override;

private:
    double packetLossPct_;
};

} // namespace netops
