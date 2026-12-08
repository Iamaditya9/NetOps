#include "Incident.h"
#include <sstream>
#include <utility>

namespace netops {

std::string incidentStatusToString(IncidentStatus s) {
    switch (s) {
        case IncidentStatus::Open:          return "OPEN";
        case IncidentStatus::Investigating: return "INVESTIGATING";
        case IncidentStatus::Resolved:      return "RESOLVED";
    }
    return "UNKNOWN";
}

Incident::Incident(std::string id, std::string alertId, std::string deviceId, std::string summary)
    : id_(std::move(id)), alertId_(std::move(alertId)), deviceId_(std::move(deviceId)),
      summary_(std::move(summary)), status_(IncidentStatus::Open) {}

std::string Incident::toString() const {
    std::ostringstream oss;
    oss << id_ << " [" << incidentStatusToString(status_) << "] "
        << "Device: " << deviceId_ << " (Ref: " << alertId_ << ") - " << summary_;
    return oss.str();
}

} // namespace netops
