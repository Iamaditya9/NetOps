#include "Alert.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

namespace netops {

std::string severityToString(Severity s) {
    switch (s) {
        case Severity::Info:     return "INFO";
        case Severity::Warning:  return "WARNING";
        case Severity::Critical: return "CRITICAL";
    }
    return "UNKNOWN";
}

Alert::Alert(std::string id, std::string deviceId, Severity severity, std::string message)
    : id_(std::move(id)), deviceId_(std::move(deviceId)),
      severity_(severity), message_(std::move(message)) {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    localtime_r(&t, &tmBuf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%H:%M:%S");
    timestamp_ = oss.str();
}

std::string Alert::toString() const {
    std::ostringstream oss;
    oss << "[" << timestamp_ << "] " << id_ << " | "
        << severityToString(severity_) << " | Device " << deviceId_
        << " | " << message_;
    return oss.str();
}

} // namespace netops
