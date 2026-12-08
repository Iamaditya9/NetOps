#pragma once
#include <fstream>
#include <string>

namespace netops {

class Logger {
public:
    static Logger& getInstance();

    void log(const std::string& level, const std::string& message);
    void setLogFile(const std::string& path);

    // Non-copyable, non-movable Singleton
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

private:
    Logger();
    ~Logger();

    std::string logPath_;
    std::ofstream file_;
};

} // namespace netops
