#include "agimodule/clock.hpp"

namespace agimodule {

std::tm SystemClock::now() const {
  std::time_t t = std::time(nullptr);
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
  return tm;
}

std::string formatTime(const std::tm& t, const char* format) {
  char buf[128];
  size_t n = std::strftime(buf, sizeof buf, format, &t);
  return std::string(buf, n);
}

}
