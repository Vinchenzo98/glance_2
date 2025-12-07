#include "Logger.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <vector>

namespace glance {

bool Logger::initialized_ = false;

void Logger::initialize() {
    if (initialized_) {
        return;
    }

    try {
        // Create console sink
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        console_sink->set_level(spdlog::level::debug);

        // Create rotating file sink (5MB max size, 3 rotated files)
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            "logs/glance.log", 1024 * 1024 * 5, 3);
        file_sink->set_level(spdlog::level::trace);

        // Create logger with both sinks
        std::vector<spdlog::sink_ptr> sinks{console_sink, file_sink};
        auto logger = std::make_shared<spdlog::logger>("glance", sinks.begin(), sinks.end());
        logger->set_level(spdlog::level::trace);
        logger->flush_on(spdlog::level::error);

        // Set as default logger
        spdlog::set_default_logger(logger);
        spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [%t] %v");

        initialized_ = true;
        spdlog::info("Logger initialized successfully");
    } catch (const std::exception& e) {
        // If file logging fails, fall back to console only
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        auto logger = std::make_shared<spdlog::logger>("glance", console_sink);
        spdlog::set_default_logger(logger);
        spdlog::warn("Failed to initialize file logging: {}. Using console only.", e.what());
        initialized_ = true;
    }
}

void Logger::shutdown() {
    if (initialized_) {
        spdlog::info("Shutting down logger");
        spdlog::shutdown();
        initialized_ = false;
    }
}

} // namespace glance
