#pragma once
#include "Alert.h"
#include "Device.h"
#include <vector>

namespace netops {

// Observer Interface
class IMonitorObserver {
public:
    virtual ~IMonitorObserver() = default;
    virtual void onAlertTriggered(const Alert& alert) = 0;
};

// Subject that inspects polymorphic Device objects and notifies observers
class MonitoringEngine {
public:
    void addObserver(IMonitorObserver* observer);
    std::vector<Alert> evaluateDevice(Device& device);

private:
    void notifyObservers(const Alert& alert);
    std::vector<IMonitorObserver*> observers_;
    int alertCounter_ = 1;
};

} // namespace netops
