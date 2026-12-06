#include "Formatters.h"
#include <sstream>

static std::string escapeJson(const std::string& s) {
    std::ostringstream oss;
    for (char c : s) {
        if (c == '"') oss << "\\\"";
        else if (c == '\\') oss << "\\\\";
        else if (c == '\n') oss << "\\n";
        else if (c == '\r') oss << "\\r";
        else if (c == '\t') oss << "\\t";
        else oss << c;
    }
    return oss.str();
}

static std::string escapeCsv(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        if (c == ';' || c == '\n' || c == '\r') c = ' ';
    }
    return res;
}

std::string TextFormatter::format(const LogEvent& event) const {
    return "[" + event.timestamp + "] [" + LogEvent::levelToString(event.level) +
        "] [" + event.source + "] " + event.message;
}

std::string JsonFormatter::format(const LogEvent& event) const {
    return "{\"timestamp\":\"" + event.timestamp +
        "\",\"level\":\"" + LogEvent::levelToString(event.level) +
        "\",\"source\":\"" + escapeJson(event.source) +
        "\",\"message\":\"" + escapeJson(event.message) + "\"}";
}

std::string CsvFormatter::format(const LogEvent& event) const {
    return event.timestamp + ";" + LogEvent::levelToString(event.level) +
        ";" + escapeCsv(event.source) + ";" + escapeCsv(event.message);
}