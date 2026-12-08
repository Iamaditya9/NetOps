#include "Workstation.h"
#include "Exceptions.h"
#include <sstream>
#include <utility>

namespace netops {

Workstation::Workstation(std::string id, std::string hostname, std::string ip,
                         DeviceStatus status, double latencyMs, double cpuUsage, double diskUsagePct)
    : Device(std::move(id), std::move(hostname), std::move(ip), status, latencyMs, cpuUsage),
      diskUsagePct_(diskUsagePct) {
    setExtraMetricValue(diskUsagePct);
}

void Workstation::setExtraMetricValue(double val) {
    if (val < 0.0 || val > 100.0) {
        throw InvalidInputException("Disk usage must be between 0% and 100%.");
    }
    diskUsagePct_ = val;
}

std::string Workstation::runDiagnostics() const {
    std::ostringstream oss;
    oss << "[Workstation Diagnostics] " << hostname_ << " (" << ip_ << ")\n"
        << "  Status: " << statusToString(status_) << "\n"
        << "  Latency: " << latencyMs_ << " ms (Threshold: " << getLatencyThreshold() << " ms)\n"
        << "  CPU Load: " << cpuUsage_ << "% (Threshold: " << getCpuThreshold() << "%)\n"
        << "  Disk Usage: " << diskUsagePct_ << "% -> "
        << (diskUsagePct_ > 90.0 ? "LOW DISK SPACE: Cleanup required." : "Endpoint storage healthy.");
    return oss.str();
}

} // namespace netops
