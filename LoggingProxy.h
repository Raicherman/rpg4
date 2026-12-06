#pragma once
#include "ILogger.h"
#include "Formatters.h"
#include <memory>
#include <iostream>
#include <fstream>
#include <stdexcept>

class ConsoleLogger : public ILogger {
    std::shared_ptr<ILogFormatter> formatter_;
public:
    ConsoleLogger(std::shared_ptr<ILogFormatter> fmt) : formatter_(fmt) {}
    void log(const LogEvent& event) override {
        if (formatter_) std::cout << formatter_->format(event) << "\n";
    }
    void setFormatter(std::shared_ptr<ILogFormatter> f) override { formatter_ = f; }
};

class FileLogger : public ILogger {
    std::ofstream file_;
    std::shared_ptr<ILogFormatter> formatter_;
public:
    FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> fmt)
        : formatter_(fmt) {
        file_.open(filename, std::ios::app);
        if (!file_.is_open()) throw std::runtime_error("Не удалось открыть файл: " + filename);
    }
    void log(const LogEvent& event) override {
        if (file_.is_open() && formatter_) file_ << formatter_->format(event) << "\n";
    }
    void setFormatter(std::shared_ptr<ILogFormatter> f) override { formatter_ = f; }
};

class NullLogger : public ILogger {
public:
    NullLogger(std::shared_ptr<ILogFormatter> fmt = nullptr) {}
    void log(const LogEvent& event) override {}
    void setFormatter(std::shared_ptr<ILogFormatter> f) override {}
};

class LoggingProxy : public ILogger {
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;
public:
    LoggingProxy() {
        formatter_ = std::make_shared<TextFormatter>();
        currentLogger_ = std::make_unique<ConsoleLogger>(formatter_);
    }
    void log(const LogEvent& event) override {
        if (currentLogger_) currentLogger_->log(event);
    }
    void setFormatter(std::shared_ptr<ILogFormatter> f) override {
        formatter_ = f;
        if (currentLogger_) currentLogger_->setFormatter(formatter_);
    }
    void setLogger(std::unique_ptr<ILogger> logger) {
        currentLogger_ = std::move(logger);
        if (currentLogger_) currentLogger_->setFormatter(formatter_);
    }
    void setLoggerFromString(const std::string& type, const std::string& filename = "") {
        if (type == "console") setLogger(std::make_unique<ConsoleLogger>(formatter_));
        else if (type == "file") setLogger(std::make_unique<FileLogger>(filename, formatter_));
        else if (type == "null") setLogger(std::make_unique<NullLogger>(formatter_));
    }
    void setFormatterFromString(const std::string& type) {
        if (type == "text") setFormatter(std::make_shared<TextFormatter>());
        else if (type == "json") setFormatter(std::make_shared<JsonFormatter>());
        else if (type == "csv") setFormatter(std::make_shared<CsvFormatter>());
    }
};