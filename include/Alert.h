#pragma once
#include <string>

namespace netops {

enum class Severity { Info, Warning, Critical };

std::string severityToString(Severity s);

class Alert {
public:
    Alert(std::string id, std::string deviceId, Severity severity, std::string message);

    const std::string& getId() const noexcept { return id_; }
    const std::string& getDeviceId() const noexcept { return deviceId_; }
    Severity getSeverity() const noexcept { return severity_; }
    const std::string& getMessage() const noexcept { return message_; }
    const std::string& getTimestamp() const noexcept { return timestamp_; }

    std::string toString() const;

private:
    std::string id_;
    std::string deviceId_;
    Severity severity_;
    std::string message_;
    std::string timestamp_;
};

} // namespace netops
