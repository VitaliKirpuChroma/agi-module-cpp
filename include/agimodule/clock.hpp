// Clock: what time it is, in local time. Tools ask a Clock, so tests can fix
// the time; SystemClock is the PC's own clock.
#pragma once

#include <ctime>
#include <string>

namespace agimodule {

class Clock {
 public:
  virtual ~Clock() = default;
  virtual std::tm now() const = 0;
};

class SystemClock : public Clock {
 public:
  std::tm now() const override;
};

std::string formatTime(const std::tm& t, const char* format);

}
