#include "Router.h"
#include "Exceptions.h"
#include <sstream>
#include <utility>

namespace netops {

Router::Router(std::string id, std::string hostname, std::string ip,
               DeviceStatus status, double latencyMs, double cpuUsage, double packetLossPct)
    : Device(std::move(id), std::move(hostname), std::move(ip), status, latencyMs, cpuUsage),
      packetLossPct_(packetLossPct) {
    setExtraMetricValue(packetLossPct);
}

void Router::setExtraMetricValue(double val) {
    if (val < 0.0 || val > 100.0) {
        throw InvalidInputException("Packet loss must be between 0% and 100%.");
    }
    packetLossPct_ = val;
}

std::string Router::runDiagnostics() const {
    std::ostringstream oss;
    oss << "[Router Diagnostics] " << hostname_ << " (" << ip_ << ")\n"
        << "  Status: " << statusToString(status_) << "\n"
        << "  Latency: " << latencyMs_ << " ms (Threshold: " << getLatencyThreshold() << " ms)\n"
        << "  CPU Load: " << cpuUsage_ << "% (Threshold: " << getCpuThreshold() << "%)\n"
        << "  Packet Loss: " << packetLossPct_ << "% -> "
        << (packetLossPct_ > 2.0 ? "HIGH LOSS: Inspect BGP/uplink interfaces." : "Routing plane healthy.");
    return oss.str();
}

} // namespace netops
