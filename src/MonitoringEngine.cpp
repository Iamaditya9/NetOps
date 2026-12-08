#include "MonitoringEngine.h"
#include <sstream>

namespace netops {

void MonitoringEngine::addObserver(IMonitorObserver* observer) {
    if (observer) {
        observers_.push_back(observer);
    }
}

void MonitoringEngine::notifyObservers(const Alert& alert) {
    for (auto* obs : observers_) {
        obs->onAlertTriggered(alert);
    }
}

std::vector<Alert> MonitoringEngine::evaluateDevice(Device& device) {
    std::vector<Alert> triggered;

    auto emit = [&](Severity sev, const std::string& msg) {
        std::string alertId = "ALT-" + std::to_string(alertCounter_++);
        Alert alert(alertId, device.getId(), sev, msg);
        triggered.push_back(alert);
        notifyObservers(alert);
    };

    if (device.getStatus() == DeviceStatus::Offline) {
        emit(Severity::Critical, device.getHostname() + " is OFFLINE and unreachable.");
        return triggered;
    }

    bool degraded = false;
    if (device.getLatencyMs() > device.getLatencyThreshold()) {
        std::ostringstream oss;
        oss << "High latency (" << device.getLatencyMs()
            << " ms > " << device.getLatencyThreshold() << " ms threshold).";
        emit(Severity::Warning, oss.str());
        degraded = true;
    }

    if (device.getCpuUsage() > device.getCpuThreshold()) {
        std::ostringstream oss;
        oss << "Critical CPU utilization (" << device.getCpuUsage()
            << "% > " << device.getCpuThreshold() << "% threshold).";
        emit(Severity::Critical, oss.str());
        degraded = true;
    }

    if (degraded) {
        device.setStatus(DeviceStatus::Degraded);
    } else if (device.getStatus() == DeviceStatus::Degraded) {
        device.setStatus(DeviceStatus::Online);
    }

    return triggered;
}

} // namespace netops
