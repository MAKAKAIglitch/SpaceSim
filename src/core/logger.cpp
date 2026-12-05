#include "spacesim/core/logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>

namespace spacesim::core {
namespace {

std::mutex g_log_mutex;

const char* level_name(const LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Info:
        return "INFO";
    case LogLevel::Warning:
        return "WARN";
    case LogLevel::Error:
        return "ERROR";
    }
    return "UNKNOWN";
}

} // namespace

void Logger::write(const LogLevel level, const std::string_view message) {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time{};

#if defined(_WIN32)
    localtime_s(&local_time, &time);
#else
    localtime_r(&time, &local_time);
#endif

    const auto milliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

    const std::lock_guard<std::mutex> lock(g_log_mutex);
    auto& output = level == LogLevel::Error ? std::cerr : std::cout;
    output << '[' << std::put_time(&local_time, "%H:%M:%S") << '.'
           << std::setfill('0') << std::setw(3) << milliseconds.count()
           << "] [" << level_name(level) << "] " << message << '\n';
}

void Logger::info(const std::string_view message) {
    write(LogLevel::Info, message);
}

void Logger::warning(const std::string_view message) {
    write(LogLevel::Warning, message);
}

void Logger::error(const std::string_view message) {
    write(LogLevel::Error, message);
}

} // namespace spacesim::core
