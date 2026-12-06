#define _CRT_SECURE_NO_WARNINGS
#include "LogEvent.h"
#include <chrono>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(LogLevel l, const std::string& src, const std::string& msg)
    : timestamp(getCurrentTimestamp()), level(l), source(src), message(msg) {
}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string LogEvent::levelToString(LogLevel l) {
    switch (l) {
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR: return "ERROR";
    case LogLevel::ALERT: return "ALERT";
    }
    return "UNKNOWN";
}