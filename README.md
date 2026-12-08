# NetOps: Network Operations & System Diagnostics
**Course:** COMP 3773 — Advanced Object-Oriented Application Development with C++  
**Team:** Dynamic Duo — Aditya Yadav & Nipun Wadyalkar

## Overview
NetOps is a modular C++17 application simulating an enterprise network operations center (NOC). It manages heterogeneous network devices (`Router`, `Server`, `Workstation`), monitors operational metrics against device-specific thresholds, triggers real-time alerts and incidents, runs polymorphic diagnostics, and persists inventory state to disk.

## COMP 3773 Syllabus Mapping
| Syllabus Topic | Implementation in NetOps |
| :--- | :--- |
| **Advanced OOP & Polymorphism** | Abstract `Device` base class (`include/Device.h`) with pure virtual `runDiagnostics()`, `getLatencyThreshold()`, and `getCpuThreshold()` overridden in `Router`, `Server`, and `Workstation`. |
| **Generic Programming (Templates)** | `Repository<T>` (`include/Repository.h`) with templated `filter(Predicate)` and `countWhere(Predicate)` methods used for both `Alert` and `Incident` stores. |
| **STL Containers, Algorithms & Iterators** | `std::unordered_map` (O(1) device lookup), `std::set` (unique IP enforcement), `std::vector`, plus `std::sort`, `std::find_if`, `std::copy_if`, `std::count_if` with lambdas. |
| **Memory Management** | Smart pointers (`std::unique_ptr<Device>`), move semantics (`std::move`), and RAII file management in `Logger` and `FileStore` (zero raw `new`/`delete`). |
| **Exception Handling** | Custom hierarchy in `include/Exceptions.h` (`NetOpsException` -> `DeviceNotFoundException`, `DuplicateDeviceException`, `InvalidInputException`, `StorageException`). |
| **Design Patterns** | **Factory** (`DeviceFactory`), **Observer** (`IMonitorObserver` + `MonitoringEngine` -> `NetworkManager`), and **Singleton** (`Logger`). |
| **Performance Optimization** | O(1) hash-map lookups, `std::vector::reserve()`, `emplace_back()`, and `const&` parameters. |

## Build & Run
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

### Run Interactive CLI
```bash
./build/netops
```

### Run Automated 2-Minute Demo Mode
```bash
./build/netops --demo
```
