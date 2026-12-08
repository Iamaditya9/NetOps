#include "DeviceFactory.h"
#include "Exceptions.h"
#include "NetworkManager.h"
#include <cassert>
#include <iostream>

using namespace netops;

int main() {
    NetworkManager nm;

    // 1. Factory + Polymorphism + STL
    nm.seedDemoNetwork();
    assert(nm.deviceCount() == 4);
    assert(nm.getDevice("RTR-01").getType() == "Router");
    assert(nm.getDevice("SRV-01").getType() == "Server");
    assert(nm.getDiagnostics("RTR-01").find("Packet Loss") != std::string::npos);
    assert(nm.getDiagnostics("SRV-01").find("Memory Usage") != std::string::npos);

    // 2. Observer Pattern + Thresholds + Template Repository filtering
    nm.updateDeviceMetrics("SRV-01", 25.0, 95.0, 88.0);
    int alerts = nm.runHealthScan();
    assert(alerts >= 1);
    assert(nm.getDevice("SRV-01").getStatus() == DeviceStatus::Degraded);

    auto criticals = nm.getAlerts().filter(
        [](const Alert& a) { return a.getSeverity() == Severity::Critical; });
    assert(!criticals.empty());
    assert(nm.getIncidents().size() >= 1);

    // 3. Incident Resolution
    nm.resolveIncident("INC-1");
    assert(nm.getIncidents().countWhere([](const Incident& i) {
        return i.getStatus() == IncidentStatus::Resolved;
    }) == 1);

    // 4. Persistence Round-Trip
    nm.saveToFile("data/test_inventory.db");
    NetworkManager nm2;
    nm2.loadFromFile("data/test_inventory.db");
    assert(nm2.deviceCount() == 4);
    assert(nm2.getDevice("SRV-01").getCpuUsage() == 95.0);

    // 5. Custom Exception Handling
    bool caughtDuplicate = false;
    try {
        nm.addDevice(DeviceFactory::create("Router", "RTR-99", "dup-ip", "10.0.0.1"));
    } catch (const DuplicateDeviceException&) {
        caughtDuplicate = true;
    }
    assert(caughtDuplicate);

    bool caughtInvalidIp = false;
    try {
        nm.addDevice(DeviceFactory::create("Server", "SRV-99", "bad-ip", "999.1.1.1"));
    } catch (const InvalidInputException&) {
        caughtInvalidIp = true;
    }
    assert(caughtInvalidIp);

    std::cout << "All NetOps unit tests PASSED!\n";
    return 0;
}
