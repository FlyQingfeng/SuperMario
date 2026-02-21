//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_LOGGER_H
#define SUPERMARIOPROJECT_LOGGER_H

#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <mutex>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <queue>
#include <condition_variable>
#include <atomic>
#include <memory>

namespace Engine {

// 日志级别
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARN = 2,
    ERROR = 3,
    FATAL = 4
};

// 颜色代码
enum class LogColor {
    LOG_COLOR_RESET = 0,
    LOG_COLOR_BLACK = 30,
    LOG_COLOR_RED = 31,
    LOG_COLOR_GREEN = 32,
    LOG_COLOR_YELLOW = 33,
    LOG_COLOR_BLUE = 34,
    LOG_COLOR_MAGENTA = 35,
    LOG_COLOR_CYAN = 36,
    LOG_COLOR_WHITE = 37
};

// 日志格式化器
class LogFormatter {
public:
    static std::string formatTime() {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);

        std::stringstream ss;
        ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");

        // 添加毫秒
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;
        ss << "." << std::setfill('0') << std::setw(3) << ms.count();

        return ss.str();
    }

    static std::string formatThreadID() {
        std::stringstream ss;
        ss << std::hex << std::this_thread::get_id();
        return ss.str();
    }

    static std::string formatLevel(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO:  return "INFO ";
            case LogLevel::WARN:  return "WARN ";
            case LogLevel::ERROR: return "ERROR";
            case LogLevel::FATAL: return "FATAL";
            default:              return "UNKNOWN";
        }
    }

    static std::string getColorCode(LogColor color) {
        if (color == LogColor::LOG_COLOR_RESET) {
            return "\033[0m";
        }
        return "\033[" + std::to_string(static_cast<int>(color)) + "m";
    }

    static LogColor getLevelColor(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return LogColor::LOG_COLOR_CYAN;
            case LogLevel::INFO:  return LogColor::LOG_COLOR_GREEN;
            case LogLevel::WARN:  return LogColor::LOG_COLOR_YELLOW;
            case LogLevel::ERROR: return LogColor::LOG_COLOR_RED;
            case LogLevel::FATAL: return LogColor::LOG_COLOR_MAGENTA;
            default:              return LogColor::LOG_COLOR_WHITE;
        }
    }
};

// 日志消息结构
struct LogMessage {
    LogLevel level;
    std::string message;
    std::string file;
    int line;
    std::string function;
    std::string timestamp;
    std::string threadId;

    LogMessage(LogLevel lvl, const std::string& msg,
               const std::string& f, int l, const std::string& func)
        : level(lvl), message(msg), file(f), line(l), function(func),
          timestamp(LogFormatter::formatTime()),
          threadId(LogFormatter::formatThreadID()) {}
};

// 日志记录器类
class Logger {
public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void initialize(const std::string& logFile = "", LogLevel minLevel = LogLevel::DEBUG) {
        std::lock_guard<std::mutex> lock(mutex_);

        minLogLevel_ = minLevel;
        logToFile_ = !logFile.empty();

        if (logToFile_) {
            logFile_ = logFile;
            logStream_.open(logFile_, std::ios::app | std::ios::out);
            if (!logStream_.is_open()) {
                std::cerr << "Warning: Cannot open log file: " << logFile_ << std::endl;
                logToFile_ = false;
            }
        }

        // 启动异步写入线程
        running_ = true;
        asyncThread_ = std::thread(&Logger::asyncWriteLoop, this);
    }

    void shutdown() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            running_ = false;
        }
        condition_.notify_all();

        if (asyncThread_.joinable()) {
            asyncThread_.join();
        }

        if (logStream_.is_open()) {
            logStream_.close();
        }
    }

    void log(LogLevel level, const std::string& message,
             const std::string& file = "", int line = 0,
             const std::string& function = "") {
        if (level < minLogLevel_) {
            return;
        }

        auto logMsg = std::make_shared<LogMessage>(level, message, file, line, function);

        {
            std::lock_guard<std::mutex> lock(queueMutex_);
            messageQueue_.push(logMsg);
        }

        condition_.notify_one();
    }

    void setLogLevel(LogLevel level) {
        std::lock_guard<std::mutex> lock(mutex_);
        minLogLevel_ = level;
    }

    void setConsoleOutput(bool enabled) {
        std::lock_guard<std::mutex> lock(mutex_);
        consoleOutput_ = enabled;
    }

    void setFileOutput(bool enabled) {
        std::lock_guard<std::mutex> lock(mutex_);
        logToFile_ = enabled;
    }

private:
    Logger() : minLogLevel_(LogLevel::DEBUG), consoleOutput_(true),
               logToFile_(false), running_(false) {}

    ~Logger() {
        shutdown();
    }

    void asyncWriteLoop() {
        while (running_) {
            std::shared_ptr<LogMessage> logMsg;

            {
                std::unique_lock<std::mutex> lock(queueMutex_);
                condition_.wait(lock, [this] { return !messageQueue_.empty() || !running_; });

                if (!running_ && messageQueue_.empty()) {
                    break;
                }

                if (!messageQueue_.empty()) {
                    logMsg = messageQueue_.front();
                    messageQueue_.pop();
                }
            }

            if (logMsg) {
                writeLog(*logMsg);
            }
        }

        // 处理剩余的消息
        std::unique_lock<std::mutex> lock(queueMutex_);
        while (!messageQueue_.empty()) {
            auto remainingMsg = messageQueue_.front();
            messageQueue_.pop();
            writeLog(*remainingMsg);
        }
    }

    void writeLog(const LogMessage& msg) {
        std::string formatted = formatMessage(msg);

        if (consoleOutput_) {
            std::cout << formatted << std::flush;
        }

        if (logToFile_ && logStream_.is_open()) {
            logStream_ << formatted;
            logStream_.flush();
        }
    }

    std::string formatMessage(const LogMessage& msg) {
        std::stringstream ss;

        // 构建日志消息
        ss << "[" << msg.timestamp << "] "
           << "[" << LogFormatter::formatLevel(msg.level) << "] "
           << "[" << msg.threadId << "] ";

        if (!msg.file.empty()) {
            ss << "[" << msg.file << ":" << msg.line << "] ";
        }

        if (!msg.function.empty()) {
            ss << "[" << msg.function << "] ";
        }

        ss << msg.message << std::endl;

        return ss.str();
    }

    LogLevel minLogLevel_;
    bool consoleOutput_;
    bool logToFile_;
    std::string logFile_;
    std::ofstream logStream_;

    std::atomic<bool> running_;
    std::thread asyncThread_;
    std::queue<std::shared_ptr<LogMessage>> messageQueue_;
    std::mutex queueMutex_;
    std::condition_variable condition_;

    std::mutex mutex_;
};

} // namespace Engine

// 便捷宏定义
#define ENGINE_LOG_DEBUG(fmt, ...) \
Engine::Logger::getInstance().log(Engine::LogLevel::DEBUG, \
std::format(fmt, ##__VA_ARGS__), __FILE__, __LINE__, __FUNCTION__);

#define ENGINE_LOG_INFO(fmt, ...) \
Engine::Logger::getInstance().log(Engine::LogLevel::INFO, \
std::format(fmt, ##__VA_ARGS__), __FILE__, __LINE__, __FUNCTION__);

#define ENGINE_LOG_WARN(fmt, ...) \
Engine::Logger::getInstance().log(Engine::LogLevel::WARN, \
std::format(fmt, ##__VA_ARGS__), __FILE__, __LINE__, __FUNCTION__);

#define ENGINE_LOG_ERROR(fmt, ...) \
Engine::Logger::getInstance().log(Engine::LogLevel::ERROR, \
std::format(fmt, ##__VA_ARGS__), __FILE__, __LINE__, __FUNCTION__);

#define ENGINE_LOG_FATAL(fmt, ...) \
Engine::Logger::getInstance().log(Engine::LogLevel::FATAL, \
std::format(fmt, ##__VA_ARGS__), __FILE__, __LINE__, __FUNCTION__);

#endif //SUPERMARIOPROJECT_LOGGER_H