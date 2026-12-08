#pragma once
#include "Alert.h"
#include "Device.h"
#include "Incident.h"
#include "MonitoringEngine.h"
#include "Repository.h"
#include <cstddef>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace netops {

class NetworkManager : public IMonitorObserver {
public:
    NetworkManager();
    ~NetworkManager() override = default;

    // Non-copyable because MonitoringEngine holds an observer pointer to `this`
    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;

    // CRUD Operations
    void addDevice(std::unique_ptr<Device> device);
    void removeDevice(const std::string& id);
    void updateDeviceMetrics(const std::string& id, double latencyMs, double cpuUsage, double extraMetric);
    void setDeviceStatus(const std::string& id, DeviceStatus status);
    const Device& getDevice(const std::string& id) const;

    // Queries & STL Algorithms
    std::vector<const Device*> listDevicesSortedById() const;
    std::vector<const Device*> searchDevices(const std::string& query) const;
    std::vector<const Device*> filterDevicesByStatus(DeviceStatus status) const;
    std::string getDiagnostics(const std::string& id) const;

    // Monitoring & Incident Management
    int runHealthScan();
    void onAlertTriggered(const Alert& alert) override;
    void resolveIncident(const std::string& incidentId);

    const Repository<Alert>& getAlerts() const noexcept { return alerts_; }
    const Repository<Incident>& getIncidents() const noexcept { return incidents_; }
    std::size_t deviceCount() const noexcept { return devices_.size(); }

    // Persistence & Demo Seeding
    void saveToFile(const std::string& filepath) const;
    void loadFromFile(const std::string& filepath);
    void seedDemoNetwork();

private:
    std::unordered_map<std::string, std::unique_ptr<Device>> devices_;
    std::set<std::string> registeredIps_;
    Repository<Alert> alerts_;
    Repository<Incident> incidents_;
    MonitoringEngine engine_;
    int incidentCounter_ = 1;
};

} // namespace netops
