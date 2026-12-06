#pragma once
#include "ILogFormatter.h"

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};