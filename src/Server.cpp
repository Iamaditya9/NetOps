#include "Server.h"
#include "Exceptions.h"
#include <sstream>
#include <utility>

namespace netops {

Server::Server(std::string id, std::string hostname, std::string ip,
               DeviceStatus status, double latencyMs, double cpuUsage, double memoryUsagePct)
    : Device(std::move(id), std::move(hostname), std::move(ip), status, latencyMs, cpuUsage),
      memoryUsagePct_(memoryUsagePct) {
    setExtraMetricValue(memoryUsagePct);
}

void Server::setExtraMetricValue(double val) {
    if (val < 0.0 || val > 100.0) {
        throw InvalidInputException("Memory usage must be between 0% and 100%.");
    }
    memoryUsagePct_ = val;
}

std::string Server::runDiagnostics() const {
    std::ostringstream oss;
    oss << "[Server Diagnostics] " << hostname_ << " (" << ip_ << ")\n"
        << "  Status: " << statusToString(status_) << "\n"
        << "  Latency: " << latencyMs_ << " ms (Threshold: " << getLatencyThreshold() << " ms)\n"
        << "  CPU Load: " << cpuUsage_ << "% (Threshold: " << getCpuThreshold() << "%)\n"
        << "  Memory Usage: " << memoryUsagePct_ << "% -> "
        << (memoryUsagePct_ > 85.0 ? "CRITICAL RAM: Check service memory leaks." : "Compute services nominal.");
    return oss.str();
}

} // namespace netops
