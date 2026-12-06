#pragma once
#include <string>

enum class LogLevel { INFO, WARNING, ERROR, ALERT };

struct LogEvent {
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel l, const std::string& src, const std::string& msg);
    static std::string getCurrentTimestamp();
    static std::string levelToString(LogLevel l);
};