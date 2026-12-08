<div align="center">

# NetOps: Network Operations & System Diagnostics

**Modern C++17 Simulation for Network Telemetry, Fault Detection, Polymorphic Diagnostics & Incident Management**

[![Standard](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/17)
[![Build](https://img.shields.io/badge/CMake%20%7C%20Ninja-Ready-4EAA25?style=for-the-badge&logo=cmake&logoColor=white)](https://cmake.org/)
[![Tests](https://img.shields.io/badge/CTest-100%25%20Passing-2EA44F?style=for-the-badge)](#testing--verification)
[![Course](https://img.shields.io/badge/COMP%203773-Acadia%20University-7B2CBF?style=for-the-badge)](#comp-3773-course-syllabus-alignment)

**Course:** COMP 3773 FA01 — Advanced Object-Oriented Application Development with C++  
**Instructor:** Prof. Sazia Mahfuz  
**Team:** *Dynamic Duo* — **Aditya Yadav** & **Nipun Wadyalkar**

[Quick Start](#quick-start) • [Interactive Walkthrough](#interactive-cli--demo-guide) • [Architecture](#system-architecture) • [COMP 3773 Syllabus](#comp-3773-course-syllabus-alignment) • [Testing](#testing--verification)

</div>

---

## Overview

**NetOps** is a modular **C++17** network operations center (NOC) simulation built for **COMP 3773**. It models heterogeneous network devices (`Router`, `Server`, `Workstation`), evaluates operational metrics against subclass-specific thresholds, triggers alerts and incidents automatically via the **Observer** pattern, runs polymorphic diagnostics, logs system activity through a **Singleton** logger, and persists device inventory safely using **RAII** file streams.

> **Simulation Scope:** Device telemetry, fault conditions, and network health states are simulated in C++ for deterministic testing, diagnostics, and live demonstration without requiring live network probes.

<details>
<summary><strong>Explore Implemented Functionalities (Click to Expand)</strong></summary>

* **Device Inventory Management:** Add, list, search, and remove `Router`, `Server`, and `Workstation` devices with strict ID uniqueness and IPv4 validation.
* **Threshold & Status Monitoring:** Evaluate latency, CPU utilization, and device-specific metrics (`PacketLoss(%)`, `Memory(%)`, `Disk(%)`), transitioning device status across `Online`, `Degraded`, and `Offline`.
* **Automated Alerting & Incident Tracking:** Generate `INFO`, `WARNING`, and `CRITICAL` alerts and automatically open `Incident` records when critical faults occur.
* **Polymorphic Diagnostics:** Invoke `Device::runDiagnostics()` across heterogeneous `std::unique_ptr<Device>` instances to produce tailored diagnostic reports and remediation advice.
* **Generic Filtering & File Persistence:** Filter alerts and count incidents with templated predicates (`Repository<T>`), save/load inventory state to disk, and record timestamped logs.

</details>

---

## Quick Start

### 1. Build & Run Unit Tests
```bash
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

### 2. Run the Automated 2-Minute Demo Showcase
```bash
./build/netops.exe --demo
```

### 3. Launch the Interactive CLI
```bash
./build/netops.exe
```

---

## Interactive CLI & Demo Guide

Use the table below when navigating the interactive menu (`./build/netops.exe`) or walking through the live demo:

| Option | Command / Action | Core C++ Mechanism Exercised |
| :--- | :--- | :--- |
| **`1`** | **Seed Demo Network** | `DeviceFactory::create()` instantiating `Router`, `Server`, and `Workstation` smart pointers |
| **`2`** | **List All Devices** | `std::unordered_map` traversal + `std::sort` with a custom lambda comparator |
| **`3`** | **Add Device** | `Device::isValidIp()`, `std::set` IP tracking, and `DuplicateDeviceException` / `InvalidInputException` |
| **`4`** | **Update Device Metrics** | Encapsulated metric validation + virtual `setExtraMetricValue()` |
| **`5`** | **Run Health Scan** | `MonitoringEngine::evaluateDevice()` + `IMonitorObserver` callback in `NetworkManager` |
| **`6`** | **View Device Diagnostics** | Runtime dynamic dispatch via pure virtual `Device::runDiagnostics()` |
| **`7`** | **Search & Filter** | Case-insensitive STL search + templated `Repository<T>::countWhere()` predicate |
| **`8`** | **Save / Load Inventory** | RAII `FileStore::saveDevices()` / `loadDevices()` + `StorageException` handling |
| **`9`** | **2-Minute Guided Demo** | End-to-end 8-step showcase (`--demo` flag also runs this directly) |
| **`0`** | **Exit** | Deterministic stack unwinding, smart-pointer cleanup, and `Logger` RAII shutdown |

<details>
<summary><strong>Preview Sample Output from <code>./build/netops.exe --demo</code> (Click to Expand)</strong></summary>

```text
================ NETOPS 2-MINUTE LIVE DEMO ================

[1] Seeding simulated enterprise network via DeviceFactory...
--------------------------------------------------------------------------------
  RTR-01  Router       core-gw-01        10.0.0.1        Online    Lat:12.5  ms  CPU:32.0 %  PacketLoss(%):0.3
  SRV-01  Server       db-primary        10.0.1.10       Online    Lat:22.0  ms  CPU:48.0 %  Memory(%):62.0
  SRV-02  Server       api-gateway       10.0.1.11       Online    Lat:18.0  ms  CPU:40.0 %  Memory(%):55.0
  WKS-01  Workstation  noc-console       10.0.2.50       Online    Lat:15.0  ms  CPU:20.0 %  Disk(%):44.0
--------------------------------------------------------------------------------

[3] Running MonitoringEngine Health Scan (Observer Pattern)...
  Alerts generated: 3

[4] Filtering CRITICAL Alerts via Generic Repository<Alert>::filter()...
  ALT-1 | CRITICAL | Device WKS-01 | noc-console is OFFLINE and unreachable.
  ALT-2 | CRITICAL | Device SRV-01 | Critical CPU utilization (94% > 85% threshold).

[5] Auto-Opened Incidents:
  INC-1 [OPEN] Device: WKS-01 (Ref: ALT-1) - noc-console is OFFLINE and unreachable.
  INC-2 [OPEN] Device: SRV-01 (Ref: ALT-2) - Critical CPU utilization (94% > 85% threshold).

[7] Saving & Reloading Network State (RAII FileStore)...
  Reloaded 4 devices cleanly from disk.

[8] Exception Handling Demo (Duplicate IP protection):
  Caught safely -> Duplicate device ID or IP address: 10.0.0.1

================ DEMO COMPLETE ================
```

</details>

---

## System Architecture

```text
+-----------------------------------+
|      main.cpp (CLI & --demo)      |
+-----------------+-----------------+
                  |
                  v
+---------------+   creates    +------------------+-----------------------------------+
| DeviceFactory +------------->|                  NetworkManager                   |
+---------------+  unique_ptr  |  - devices_: std::unordered_map<string, unique_ptr<Device>>
                               |  - registeredIps_: std::set<string>               |
                               |  - alerts_: Repository<Alert>                     |
                               |  - incidents_: Repository<Incident>               |
                               +------------------+-------------------+--------------+
                                                  | notifies            | persists / logs
                                                  v                   v
+-------------------------------------------------+---+   +-----------+-----------+
|               MonitoringEngine (Subject)            |   | FileStore | Logger    |
|  - evaluates polymorphic Device*                    |   | (RAII I/O)| (Singleton)|
|  - notifies IMonitorObserver on threshold breach    |   +-----------------------+
+-------------------------+---------------------------+
                          |
          +---------------+---------------+
          |               |               |
          v               v               v
     +---------+     +---------+     +-------------+
     | Router  |     | Server  |     | Workstation |
     +---------+     +---------+     +-------------+
          \               |               /
           +--------------+--------------+
                          | inherits
                          v
                 +-----------------+
                 | Device (Base)   |
                 +-----------------+
```

<details>
<summary><strong>Repository Layout & Module Responsibilities (Click to Expand)</strong></summary>

```text
netops/
├── CMakeLists.txt           # C++17 library, CLI executable, and CTest target
├── README.md                # Interactive project overview & syllabus mapping
├── docs/
│   └── architecture.md      # Architectural notes
├── include/
│   ├── Device.h             # Abstract base class, status enum & IPv4 validation
│   ├── Router.h             # Router subclass (50ms latency, 80% CPU, packet loss %)
│   ├── Server.h             # Server subclass (100ms latency, 85% CPU, memory %)
│   ├── Workstation.h        # Workstation subclass (150ms latency, 90% CPU, disk %)
│   ├── DeviceFactory.h      # Factory method returning std::unique_ptr<Device>
│   ├── Alert.h              # Alert record & severity levels
│   ├── Incident.h           # Incident record & status lifecycle
│   ├── Repository.h         # Generic template store with filter() & countWhere()
│   ├── MonitoringEngine.h   # Metric evaluator & IMonitorObserver subject
│   ├── NetworkManager.h     # Central coordinator, observer & STL query API
│   ├── FileStore.h          # Serialization and deserialization routines
│   ├── Logger.h             # Meyer's Singleton RAII logger
│   └── Exceptions.h         # Custom exception hierarchy rooted at NetOpsException
├── src/                     # Implementation files (.cpp) + main.cpp
├── tests/
│   └── test_netops.cpp      # Automated unit test suite
└── data/                    # Generated logs and saved inventory snapshots
```

</details>

---

## COMP 3773 Course Syllabus Alignment

| COMP 3773 Syllabus Topic | NetOps Implementation | Key Files |
| :--- | :--- | :--- |
| **Advanced OOP & Polymorphism** | Abstract `Device` base class with virtual destructor and pure virtual `runDiagnostics()`, `getLatencyThreshold()`, and `getCpuThreshold()` overridden in `Router`, `Server`, and `Workstation`. | `include/Device.h`, `src/Router.cpp`, `src/Server.cpp`, `src/Workstation.cpp` |
| **Generic Programming (Templates)** | Generic `Repository<T>` template container with templated `filter(Predicate)` and `countWhere(Predicate)` methods used for `Alert` and `Incident` collections. | `include/Repository.h`, `src/NetworkManager.cpp` |
| **STL Containers, Algorithms & Iterators** | Combines `std::unordered_map` (O(1) lookup), `std::set` (unique IPs), and `std::vector` with `<algorithm>` (`std::sort`, `std::find_if`, `std::copy_if`, `std::count_if`) and lambda predicates. | `include/NetworkManager.h`, `src/NetworkManager.cpp` |
| **Memory Management** | Uses `std::unique_ptr<Device>`, `std::move`, and RAII file handles (`std::ifstream` / `std::ofstream`) with zero raw `new` or `delete`. | `src/NetworkManager.cpp`, `src/FileStore.cpp`, `src/Logger.cpp` |
| **Exception Handling** | Custom exception hierarchy (`NetOpsException` -> `DeviceNotFoundException`, `DuplicateDeviceException`, `InvalidInputException`, `StorageException`). | `include/Exceptions.h`, `src/Device.cpp`, `src/FileStore.cpp` |
| **Design Patterns** | Implements **Factory Method** (`DeviceFactory`), **Observer** (`IMonitorObserver` + `MonitoringEngine` -> `NetworkManager`), and **Singleton** (`Logger`). | `include/DeviceFactory.h`, `include/MonitoringEngine.h`, `include/Logger.h` |
| **Performance Optimization** | Uses O(1) hash lookups, `std::vector::reserve()`, `emplace_back()`, and pass-by-`const&` to minimize allocations and copies. | `include/Repository.h`, `src/NetworkManager.cpp` |

---

## Testing & Verification

Run the automated test suite with CTest:

```bash
ctest --test-dir build --output-on-failure
```

<details>
<summary><strong>What <code>tests/test_netops.cpp</code> Verifies (Click to Expand)</strong></summary>

1. **Factory & Polymorphism:** Seeds `Router`, `Server`, and `Workstation` devices and confirms specialized diagnostic output (`Packet Loss` vs. `Memory Usage`).
2. **Observer Pattern & Generic Filtering:** Simulates a threshold breach, runs `runHealthScan()`, verifies `Degraded` status and incident creation, and filters alerts with `Repository<Alert>::filter()`.
3. **Incident Lifecycle:** Resolves an incident (`INC-1`) and verifies the count of `Resolved` incidents via `countWhere()`.
4. **Persistence Round-Trip:** Saves device inventory to disk and reloads it into a fresh `NetworkManager` instance.
5. **Exception Safety:** Confirms `DuplicateDeviceException` on duplicate IPs and `InvalidInputException` on invalid IPv4 addresses.

</details>