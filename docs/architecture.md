# NetOps Architecture Overview

## Layered Modular Design
1. **Domain Model (`Device`, `Router`, `Server`, `Workstation`, `Alert`, `Incident`)**:
   - `Device` is an abstract base class defining pure virtual diagnostic and threshold contracts.
   - Derived classes (`Router`, `Server`, `Workstation`) override `runDiagnostics()`, thresholds, and specialized metrics (Packet Loss, Memory, Disk).
2. **Creation & Generic Data Layer (`DeviceFactory`, `Repository<T>`)**:
   - `DeviceFactory` centralizes polymorphic object instantiation returning `std::unique_ptr<Device>`.
   - `Repository<T>` provides reusable STL-powered storage, `filter(Predicate)`, and `countWhere(Predicate)`.
3. **Monitoring & Orchestration (`MonitoringEngine`, `IMonitorObserver`, `NetworkManager`)**:
   - `MonitoringEngine` evaluates devices polymorphically and notifies registered `IMonitorObserver` subscribers.
   - `NetworkManager` manages `std::unordered_map<std::string, std::unique_ptr<Device>>` for O(1) lookup and `std::set<std::string>` for unique IP enforcement.
4. **Infrastructure (`FileStore`, `Logger`, `Exceptions`)**:
   - `Logger` implements a thread-safe Meyer's Singleton with RAII file handling.
   - `FileStore` handles serialization/deserialization with `StorageException` safety.
