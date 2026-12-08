#pragma once
#include <string>

namespace netops {

enum class IncidentStatus { Open, Investigating, Resolved };

std::string incidentStatusToString(IncidentStatus s);

class Incident {
public:
    Incident(std::string id, std::string alertId, std::string deviceId, std::string summary);

    const std::string& getId() const noexcept { return id_; }
    const std::string& getAlertId() const noexcept { return alertId_; }
    const std::string& getDeviceId() const noexcept { return deviceId_; }
    const std::string& getSummary() const noexcept { return summary_; }
    IncidentStatus getStatus() const noexcept { return status_; }

    void setStatus(IncidentStatus s) noexcept { status_ = s; }
    std::string toString() const;

private:
    std::string id_;
    std::string alertId_;
    std::string deviceId_;
    std::string summary_;
    IncidentStatus status_;
};

} // namespace netops
