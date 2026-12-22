//
//  Logging.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <stdexcept>
#include <vector>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(std::string lvl, std::string src, std::string msg)
        : timestamp(getCurrentTimestamp()),
          level(std::move(lvl)),
          source(std::move(src)),
          message(std::move(msg)) {}

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tmBuf{};
#if defined(_WIN32)
        localtime_s(&tmBuf, &t);
#else
        localtime_r(&t, &tmBuf);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
};

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
    virtual std::string getName() const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& e) const override {
        std::ostringstream oss;
        oss << "[" << e.timestamp << "] [" << e.level << "] [" << e.source << "] " << e.message;
        return oss.str();
    }
    std::string getName() const override { return "text"; }
};

class JsonFormatter : public ILogFormatter {
    static std::string escape(const std::string& s) {
        std::ostringstream oss;
        for (unsigned char c : s) {
            switch (c) {
                case '"':  oss << "\\\""; break;
                case '\\': oss << "\\\\"; break;
                case '\b': oss << "\\b"; break;
                case '\f': oss << "\\f"; break;
                case '\n': oss << "\\n"; break;
                case '\r': oss << "\\r"; break;
                case '\t': oss << "\\t"; break;
                default:
                    if (c < 0x20) {
                        oss << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                            << static_cast<int>(c) << std::dec;
                    } else {
                        oss << static_cast<char>(c);
                    }
            }
        }
        return oss.str();
    }
    static std::string iso(const std::string& ts) {
        std::string out = ts;
        size_t pos = out.find(' ');
        if (pos != std::string::npos) out[pos] = 'T';
        return out;
    }
public:
    std::string format(const LogEvent& e) const override {
        std::ostringstream oss;
        oss << "{\"timestamp\":\"" << escape(iso(e.timestamp))
            << "\",\"level\":\"" << escape(e.level)
            << "\",\"source\":\"" << escape(e.source)
            << "\",\"message\":\"" << escape(e.message) << "\"}";
        return oss.str();
    }
    std::string getName() const override { return "json"; }
};

class CsvFormatter : public ILogFormatter {
    static std::string clean(const std::string& s) {
        std::string out = s;
        for (char& c : out) {
            if (c == ';' || c == '\n' || c == '\r') c = ' ';
        }
        return out;
    }
public:
    std::string format(const LogEvent& e) const override {
        std::ostringstream oss;
        oss << clean(e.timestamp) << ";"
            << clean(e.level) << ";"
            << clean(e.source) << ";"
            << clean(e.message);
        return oss.str();
    }
    std::string getName() const override { return "csv"; }
};

inline std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_unique<TextFormatter>();
    if (type == "json") return std::make_unique<JsonFormatter>();
    if (type == "csv")  return std::make_unique<CsvFormatter>();
    throw std::invalid_argument("Неизвестный формат логов: '" + type + "' (доступны: text, json, csv)");
}

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void writeLine(const std::string& formattedLine) = 0;
    virtual void setFormatter(std::unique_ptr<ILogFormatter> formatter) = 0;
    virtual std::string getName() const = 0;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void writeLine(const std::string&) override {}
    void setFormatter(std::unique_ptr<ILogFormatter>) override {}
    std::string getName() const override { return "null"; }
};

class ConsoleLogger : public ILogger {
    std::unique_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::unique_ptr<ILogFormatter> f = std::make_unique<TextFormatter>())
        : formatter_(std::move(f)) {}
    void log(const LogEvent& event) override {
        if (formatter_) writeLine(formatter_->format(event));
    }
    void writeLine(const std::string& line) override {
        std::cout << line << std::endl;
    }
    void setFormatter(std::unique_ptr<ILogFormatter> f) override {
        formatter_ = std::move(f);
    }
    std::string getName() const override { return "console"; }
};

class FileLogger : public ILogger {
    std::string filename_;
    std::ofstream file_;
    std::unique_ptr<ILogFormatter> formatter_;
public:
    explicit FileLogger(const std::string& filename,
                        std::unique_ptr<ILogFormatter> f = std::make_unique<TextFormatter>())
        : filename_(filename), formatter_(std::move(f)) {
        if (filename_.empty()) throw std::invalid_argument("Имя файла лога не может быть пустым");
        file_.open(filename_, std::ios::out | std::ios::app);
        if (!file_.is_open()) {
            throw std::runtime_error("Не удалось открыть файл лога: " + filename_);
        }
    }
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    ~FileLogger() override {
        if (file_.is_open()) file_.close();
    }

    void log(const LogEvent& event) override {
        if (formatter_) writeLine(formatter_->format(event));
    }
    void writeLine(const std::string& line) override {
        if (!file_.is_open()) throw std::runtime_error("Файл лога не открыт: " + filename_);
        file_ << line << '\n';
        file_.flush();
        if (!file_) throw std::runtime_error("Ошибка записи в файл лога: " + filename_);
    }
    void setFormatter(std::unique_ptr<ILogFormatter> f) override {
        formatter_ = std::move(f);
    }
    std::string getName() const override { return "file(" + filename_ + ")"; }
};

class LoggingProxy : public ILogger {
    std::unique_ptr<ILogger> currentLogger_;
    std::unique_ptr<ILogFormatter> formatter_;
public:
    LoggingProxy()
        : currentLogger_(std::make_unique<ConsoleLogger>()),
          formatter_(std::make_unique<TextFormatter>()) {}

    void log(const LogEvent& event) override {
        if (!currentLogger_ || !formatter_) return;
        currentLogger_->writeLine(formatter_->format(event));
    }

    void writeLine(const std::string& line) override {
        if (currentLogger_) currentLogger_->writeLine(line);
    }

    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override {
        formatter_ = std::move(formatter);
    }

    void setLogger(std::unique_ptr<ILogger> logger) {
        currentLogger_ = std::move(logger);
    }

    void setLoggerFromString(const std::string& type, const std::string& filename = "") {
        if (type == "console") {
            setLogger(std::make_unique<ConsoleLogger>());
        } else if (type == "file") {
            std::string fn = filename.empty() ? "app.log" : filename;
            setLogger(std::make_unique<FileLogger>(fn));
        } else if (type == "null") {
            setLogger(std::make_unique<NullLogger>());
        } else {
            throw std::invalid_argument("Неизвестный логгер: '" + type + "' (доступны: console, file, null)");
        }
    }

    void setFormatterFromString(const std::string& type) {
        setFormatter(createFormatter(type));
    }

    std::string getName() const override {
        return "LoggingProxy[" + (currentLogger_ ? currentLogger_->getName() : "none")
               + "," + (formatter_ ? formatter_->getName() : "none") + "]";
    }

    std::string getCurrentLoggerName() const {
        return currentLogger_ ? currentLogger_->getName() : "none";
    }

    std::string getCurrentFormatterName() const {
        return formatter_ ? formatter_->getName() : "none";
    }
};

class ErrorHandler {
public:
    static void reportError(ILogger& logger, const std::string& message) {
        logger.log(LogEvent("ERROR", "ERROR", message));
    }
};
