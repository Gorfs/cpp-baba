#include "Utils/Logger.hpp"
#include <iostream>

namespace utils {

void log(LogLevel level, const char *message) {
  const char *prefix = "";
  switch (level) {
  case LogLevel::WARN:
    prefix = "[WARN] ";
    break;
  case LogLevel::ERROR:
    prefix = "[ERROR] ";
    break;
  case LogLevel::DEBUG:
    prefix = "[DEBUG] ";
    break;
  }
  if (message == 0) {
    std::cerr << prefix << "(null)" << '\n';
  } else {
    std::cerr << prefix << message << '\n';
  }
}

} // namespace utils
