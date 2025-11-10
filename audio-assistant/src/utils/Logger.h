#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <mutex>

namespace utils {

/**
 * Simple thread-safe logger utility for the audio assistant application.
 *
 * Usage:
 *   Logger::info("Connection established");
 *   Logger::error("Failed to connect: " + errorMsg);
 *   Logger::debug("Audio chunk received: " + std::to_string(size) + " bytes");
 */
class Logger {
public:
    enum class Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };

    // Log methods
    static void debug(const std::string& message) {
        log(Level::DEBUG, message);
    }

    static void info(const std::string& message) {
        log(Level::INFO, message);
    }

    static void warning(const std::string& message) {
        log(Level::WARNING, message);
    }

    static void error(const std::string& message) {
        log(Level::ERROR, message);
    }

    // Set minimum log level (messages below this level won't be logged)
    static void setLevel(Level level) {
        minLevel_ = level;
    }

private:
    static void log(Level level, const std::string& message) {
        if (level < minLevel_) {
            return;
        }

        std::lock_guard<std::mutex> lock(mutex_);

        // Get current timestamp
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ) % 1000;

        std::stringstream ss;
        ss << "[" << std::put_time(std::localtime(&time_t), "%H:%M:%S")
           << "." << std::setfill('0') << std::setw(3) << ms.count()
           << "] [" << levelToString(level) << "] " << message;

        // Output to stderr for errors, stdout for everything else
        if (level == Level::ERROR) {
            std::cerr << ss.str() << std::endl;
        } else {
            std::cout << ss.str() << std::endl;
        }
    }

    static const char* levelToString(Level level) {
        switch (level) {
            case Level::DEBUG:   return "DEBUG";
            case Level::INFO:    return "INFO ";
            case Level::WARNING: return "WARN ";
            case Level::ERROR:   return "ERROR";
            default:             return "UNKN ";
        }
    }

    static Level minLevel_;
    static std::mutex mutex_;
};

// Static member initialization
inline Logger::Level Logger::minLevel_ = Logger::Level::INFO;
inline std::mutex Logger::mutex_;

} // namespace utils
