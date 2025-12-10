#ifndef UTILS_LOGGER_HPP
#define UTILS_LOGGER_HPP

#include <cstdint>

namespace utils {

/**
 * @enum LogLevel
 * @brief Severity levels for logging.
 *
 * - WARN: Non-critical issues (e.g., missing optional assets)
 * - ERROR: Critical failures (e.g., missing required files)
 * - DEBUG: Verbose diagnostic information
 */
enum class LogLevel : std::uint8_t { WARN, ERROR, DEBUG };

/**
 * @brief Logs a message to stderr with severity prefix.
 * @param level Severity level (WARN/ERROR/DEBUG).
 * @param message C-string message (nullable - prints "(null)" if null).
 *
 * Output format: "[LEVEL] message\n"
 * Example: "[ERROR] Failed to load texture: baba.png"
 *
 * @note Thread-safe (uses std::cerr which is synchronized).
 * @note Always prints to stderr regardless of level.
 */
void log(LogLevel level, const char *message);

} // namespace utils

#endif // UTILS_LOGGER_HPP
