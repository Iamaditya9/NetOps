#pragma once
#include "Device.h"

namespace netops {

class Workstation final : public Device {
public:
    Workstation(std::string id, std::string hostname, std::string ip,
                DeviceStatus status = DeviceStatus::Online,
                double latencyMs = 18.0, double cpuUsage = 25.0,
                double diskUsagePct = 50.0);

    std::string getType() const override { return "Workstation"; }
    double getLatencyThreshold() const noexcept override { return 150.0; }
    double getCpuThreshold() const noexcept override { return 90.0; }
    std::string runDiagnostics() const override;
    std::string getExtraMetricLabel() const override { return "Disk(%)"; }
    double getExtraMetricValue() const noexcept override { return diskUsagePct_; }
    void setExtraMetricValue(double val) override;

private:
    double diskUsagePct_;
};

} // namespace netops
