#include "Logger.h"
#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <sstream>

namespace netops {

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() : logPath_("data/netops.log") {
    setLogFile(logPath_);
}

Logger::~Logger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void Logger::setLogFile(const std::string& path) {
    if (file_.is_open()) {
        file_.close();
    }
    logPath_ = path;
    std::filesystem::path p(logPath_);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }
    file_.open(logPath_, std::ios::app);
}

void Logger::log(const std::string& level, const std::string& message) {
    if (!file_.is_open()) return;

    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    localtime_r(&t, &tmBuf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S")
        << " [" << level << "] " << message << "\n";
    file_ << oss.str();
    file_.flush();
}

} // namespace netops
