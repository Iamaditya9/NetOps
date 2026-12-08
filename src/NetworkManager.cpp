#include "NetworkManager.h"
#include "DeviceFactory.h"
#include "Exceptions.h"
#include "FileStore.h"
#include "Logger.h"
#include <algorithm>
#include <cctype>

namespace netops {

NetworkManager::NetworkManager() {
    engine_.addObserver(this);
    alerts_.reserve(64);
    incidents_.reserve(64);
}

void NetworkManager::addDevice(std::unique_ptr<Device> device) {
    if (!device) throw InvalidInputException("Cannot add null device.");

    const std::string& id = device->getId();
    const std::string& ip = device->getIpAddress();

    if (devices_.find(id) != devices_.end()) {
        throw DuplicateDeviceException(id);
    }
    if (registeredIps_.find(ip) != registeredIps_.end()) {
        throw DuplicateDeviceException(ip);
    }

    registeredIps_.insert(ip);
    Logger::getInstance().log("INFO", "Added " + device->getType() + " " + id + " (" + ip + ")");
    devices_.emplace(id, std::move(device));
}

void NetworkManager::removeDevice(const std::string& id) {
    auto it = devices_.find(id);
    if (it == devices_.end()) {
        throw DeviceNotFoundException(id);
    }
    registeredIps_.erase(it->second->getIpAddress());
    Logger::getInstance().log("INFO", "Removed device " + id);
    devices_.erase(it);
}

void NetworkManager::updateDeviceMetrics(const std::string& id, double latencyMs,
                                         double cpuUsage, double extraMetric) {
    auto it = devices_.find(id);
    if (it == devices_.end()) {
        throw DeviceNotFoundException(id);
    }
    it->second->updateMetrics(latencyMs, cpuUsage);
    it->second->setExtraMetricValue(extraMetric);
    Logger::getInstance().log("INFO", "Updated metrics for " + id);
}

void NetworkManager::setDeviceStatus(const std::string& id, DeviceStatus status) {
    auto it = devices_.find(id);
    if (it == devices_.end()) {
        throw DeviceNotFoundException(id);
    }
    it->second->setStatus(status);
    Logger::getInstance().log("INFO", "Set status of " + id + " to " + statusToString(status));
}

const Device& NetworkManager::getDevice(const std::string& id) const {
    auto it = devices_.find(id);
    if (it == devices_.end()) {
        throw DeviceNotFoundException(id);
    }
    return *(it->second);
}

std::vector<const Device*> NetworkManager::listDevicesSortedById() const {
    std::vector<const Device*> list;
    list.reserve(devices_.size());
    for (const auto& [id, ptr] : devices_) {
        list.push_back(ptr.get());
    }
    std::sort(list.begin(), list.end(),
        [](const Device* a, const Device* b) { return a->getId() < b->getId(); });
    return list;
}

std::vector<const Device*> NetworkManager::searchDevices(const std::string& query) const {
    auto toLower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    };
    std::string q = toLower(query);

    std::vector<const Device*> matches;
    for (const auto& [id, ptr] : devices_) {
        if (toLower(ptr->getId()).find(q) != std::string::npos ||
            toLower(ptr->getHostname()).find(q) != std::string::npos ||
            toLower(ptr->getIpAddress()).find(q) != std::string::npos ||
            toLower(ptr->getType()).find(q) != std::string::npos) {
            matches.push_back(ptr.get());
        }
    }
    return matches;
}

std::vector<const Device*> NetworkManager::filterDevicesByStatus(DeviceStatus status) const {
    std::vector<const Device*> matches;
    for (const auto& [id, ptr] : devices_) {
        if (ptr->getStatus() == status) {
            matches.push_back(ptr.get());
        }
    }
    return matches;
}

std::string NetworkManager::getDiagnostics(const std::string& id) const {
    return getDevice(id).runDiagnostics();
}

int NetworkManager::runHealthScan() {
    int alertCount = 0;
    for (auto& [id, ptr] : devices_) {
        auto triggered = engine_.evaluateDevice(*ptr);
        alertCount += static_cast<int>(triggered.size());
    }
    Logger::getInstance().log("INFO", "Health scan completed. Alerts triggered: " + std::to_string(alertCount));
    return alertCount;
}

void NetworkManager::onAlertTriggered(const Alert& alert) {
    alerts_.add(alert);
    Logger::getInstance().log(severityToString(alert.getSeverity()), alert.toString());

    // Automatically open an Incident for Critical alerts
    if (alert.getSeverity() == Severity::Critical) {
        std::string incId = "INC-" + std::to_string(incidentCounter_++);
        incidents_.add(Incident(incId, alert.getId(), alert.getDeviceId(), alert.getMessage()));
        Logger::getInstance().log("INCIDENT", "Opened " + incId + " for device " + alert.getDeviceId());
    }
}

void NetworkManager::resolveIncident(const std::string& incidentId) {
    Incident* inc = incidents_.findById(incidentId);
    if (!inc) {
        throw InvalidInputException("Incident not found: " + incidentId);
    }
    inc->setStatus(IncidentStatus::Resolved);
    Logger::getInstance().log("INCIDENT", "Resolved " + incidentId);
}

void NetworkManager::saveToFile(const std::string& filepath) const {
    FileStore::saveDevices(filepath, listDevicesSortedById());
    Logger::getInstance().log("INFO", "Saved inventory to " + filepath);
}

void NetworkManager::loadFromFile(const std::string& filepath) {
    auto loaded = FileStore::loadDevices(filepath);
    devices_.clear();
    registeredIps_.clear();
    for (auto& dev : loaded) {
        addDevice(std::move(dev));
    }
    Logger::getInstance().log("INFO", "Loaded inventory from " + filepath);
}

void NetworkManager::seedDemoNetwork() {
    devices_.clear();
    registeredIps_.clear();
    alerts_.clear();
    incidents_.clear();

    addDevice(DeviceFactory::create("Router", "RTR-01", "core-gw-01", "10.0.0.1",
                                    DeviceStatus::Online, 12.5, 32.0, 0.3));
    addDevice(DeviceFactory::create("Server", "SRV-01", "db-primary", "10.0.1.10",
                                    DeviceStatus::Online, 22.0, 48.0, 62.0));
    addDevice(DeviceFactory::create("Server", "SRV-02", "api-gateway", "10.0.1.11",
                                    DeviceStatus::Online, 18.0, 40.0, 55.0));
    addDevice(DeviceFactory::create("Workstation", "WKS-01", "noc-console", "10.0.2.50",
                                    DeviceStatus::Online, 15.0, 20.0, 44.0));
}

} // namespace netops
