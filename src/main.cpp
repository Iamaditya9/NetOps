#include "DeviceFactory.h"
#include "Exceptions.h"
#include "NetworkManager.h"
#include <iostream>
#include <limits>
#include <string>

using namespace netops;

namespace {

void printDivider() {
    std::cout << "--------------------------------------------------------------------------------\n";
}

void printDevices(const std::vector<const Device*>& devices) {
    if (devices.empty()) {
        std::cout << "  (No devices found)\n";
        return;
    }
    printDivider();
    for (const auto* d : devices) {
        std::cout << "  " << d->summaryLine() << "\n";
    }
    printDivider();
}

void runGuidedDemo(NetworkManager& nm) {
    std::cout << "\n================ NETOPS 2-MINUTE LIVE DEMO ================\n";

    std::cout << "\n[1] Seeding simulated enterprise network via DeviceFactory...\n";
    nm.seedDemoNetwork();
    printDevices(nm.listDevicesSortedById());

    std::cout << "\n[2] Simulating network faults (Router latency spike + DB Server CPU overload)...\n";
    nm.updateDeviceMetrics("RTR-01", 88.5, 45.0, 4.2);   // Exceeds Router 50ms latency threshold
    nm.updateDeviceMetrics("SRV-01", 35.0, 94.0, 91.0);  // Exceeds Server 85% CPU threshold
    nm.setDeviceStatus("WKS-01", DeviceStatus::Offline); // Endpoint goes offline

    std::cout << "\n[3] Running MonitoringEngine Health Scan (Observer Pattern)...\n";
    int alerts = nm.runHealthScan();
    std::cout << "  Alerts generated: " << alerts << "\n";

    std::cout << "\n[4] Filtering CRITICAL Alerts via Generic Repository<Alert>::filter()...\n";
    auto criticals = nm.getAlerts().filter(
        [](const Alert& a) { return a.getSeverity() == Severity::Critical; });
    for (const auto& a : criticals) {
        std::cout << "  " << a.toString() << "\n";
    }

    std::cout << "\n[5] Auto-Opened Incidents:\n";
    for (const auto& inc : nm.getIncidents().getAll()) {
        std::cout << "  " << inc.toString() << "\n";
    }

    std::cout << "\n[6] Polymorphic Diagnostics (Device::runDiagnostics()):\n";
    std::cout << nm.getDiagnostics("RTR-01") << "\n\n";
    std::cout << nm.getDiagnostics("SRV-01") << "\n";

    std::cout << "\n[7] Saving & Reloading Network State (RAII FileStore)...\n";
    nm.saveToFile("data/demo_inventory.db");
    nm.loadFromFile("data/demo_inventory.db");
    std::cout << "  Reloaded " << nm.deviceCount() << " devices cleanly from disk.\n";

    std::cout << "\n[8] Exception Handling Demo (Duplicate IP protection):\n";
    try {
        nm.addDevice(DeviceFactory::create("Router", "RTR-99", "rogue-gw", "10.0.0.1"));
    } catch (const NetOpsException& ex) {
        std::cout << "  Caught safely -> " << ex.what() << "\n";
    }

    std::cout << "\n================ DEMO COMPLETE ================\n";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

} // namespace

int main(int argc, char* argv[]) {
    NetworkManager nm;

    if (argc > 1 && std::string(argv[1]) == "--demo") {
        runGuidedDemo(nm);
        return 0;
    }

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== NetOps: Network Operations & System Diagnostics ===\n"
                  << "1. Seed Demo Network\n"
                  << "2. List All Devices\n"
                  << "3. Add Device\n"
                  << "4. Update Device Metrics\n"
                  << "5. Run Health Scan (Trigger Alerts & Incidents)\n"
                  << "6. View Device Diagnostics\n"
                  << "7. Search Devices / Filter Alerts & Incidents\n"
                  << "8. Save / Load Inventory\n"
                  << "9. Run Automated 2-Minute Demo Showcase\n"
                  << "0. Exit\n"
                  << "Select option: ";

        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        try {
            if (choice == 1) {
                nm.seedDemoNetwork();
                std::cout << "Demo network seeded (" << nm.deviceCount() << " devices).\n";
            } else if (choice == 2) {
                printDevices(nm.listDevicesSortedById());
            } else if (choice == 3) {
                std::string type, id, host, ip;
                std::cout << "Type (Router/Server/Workstation): "; std::cin >> type;
                std::cout << "ID (e.g. RTR-02): "; std::cin >> id;
                std::cout << "Hostname: "; std::cin >> host;
                std::cout << "IPv4 Address: "; std::cin >> ip;
                nm.addDevice(DeviceFactory::create(type, id, host, ip));
                std::cout << "Device added successfully.\n";
            } else if (choice == 4) {
                std::string id;
                double lat, cpu, extra;
                std::cout << "Device ID: "; std::cin >> id;
                std::cout << "Latency (ms): "; std::cin >> lat;
                std::cout << "CPU Usage (%): "; std::cin >> cpu;
                std::cout << "Extra Metric (PacketLoss/Memory/Disk %): "; std::cin >> extra;
                nm.updateDeviceMetrics(id, lat, cpu, extra);
                std::cout << "Metrics updated.\n";
            } else if (choice == 5) {
                int count = nm.runHealthScan();
                std::cout << "Health scan complete. Alerts generated: " << count << "\n";
                for (const auto& a : nm.getAlerts().getAll()) {
                    std::cout << "  " << a.toString() << "\n";
                }
            } else if (choice == 6) {
                std::string id;
                std::cout << "Device ID: "; std::cin >> id;
                std::cout << "\n" << nm.getDiagnostics(id) << "\n";
            } else if (choice == 7) {
                std::string q;
                std::cout << "Search query (ID/Hostname/IP/Type): "; std::cin >> q;
                printDevices(nm.searchDevices(q));
                std::cout << "Open Incidents ("
                          << nm.getIncidents().countWhere([](const Incident& i) {
                                 return i.getStatus() == IncidentStatus::Open;
                             })
                          << "):\n";
                for (const auto& inc : nm.getIncidents().getAll()) {
                    std::cout << "  " << inc.toString() << "\n";
                }
            } else if (choice == 8) {
                int sub = 0;
                std::cout << "1. Save to data/inventory.db   2. Load from data/inventory.db: ";
                std::cin >> sub;
                if (sub == 1) {
                    nm.saveToFile("data/inventory.db");
                    std::cout << "Inventory saved.\n";
                } else if (sub == 2) {
                    nm.loadFromFile("data/inventory.db");
                    std::cout << "Inventory loaded (" << nm.deviceCount() << " devices).\n";
                }
            } else if (choice == 9) {
                runGuidedDemo(nm);
            }
        } catch (const NetOpsException& ex) {
            std::cout << "[ERROR] " << ex.what() << "\n";
        }
    }
    return 0;
}
