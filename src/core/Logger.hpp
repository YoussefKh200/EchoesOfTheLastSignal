#pragma once

#include <string>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace echo {

enum class LogLevel { Debug, Info, Warning, Error };

class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void setLevel(LogLevel lvl) { minLevel = lvl; }

    void log(LogLevel lvl, const std::string& msg) {
        if (lvl < minLevel) return;
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%H:%M:%S");

        const char* prefix = lvl == LogLevel::Debug ? "DEBUG" :
                             lvl == LogLevel::Info ? "INFO" :
                             lvl == LogLevel::Warning ? "WARN" : "ERROR";

        std::cerr << "[" << ss.str() << "] [" << prefix << "] " << msg << std::endl;
    }

    void debug(const std::string& m) { log(LogLevel::Debug, m); }
    void info(const std::string& m) { log(LogLevel::Info, m); }
    void warn(const std::string& m) { log(LogLevel::Warning, m); }
    void error(const std::string& m) { log(LogLevel::Error, m); }

private:
    Logger() = default;
    LogLevel minLevel = LogLevel::Debug;
};

#define LOG_DEBUG(msg) echo::Logger::instance().debug(msg)
#define LOG_INFO(msg) echo::Logger::instance().info(msg)
#define LOG_WARN(msg) echo::Logger::instance().warn(msg)
#define LOG_ERROR(msg) echo::Logger::instance().error(msg)

} // namespace echo
