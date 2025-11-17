#ifndef UTILS_LOGGER_HPP
#define UTILS_LOGGER_HPP

#include <cstdint>

namespace utils {

// Basic log severity levels
enum class LogLevel : std::uint8_t { WARN, ERROR, DEBUG };

// Log a message with a severity level.
void log(LogLevel level, const char *message);

} // namespace utils

#endif // UTILS_LOGGER_HPP
