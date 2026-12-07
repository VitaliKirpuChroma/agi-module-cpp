// get_time: the date and time on this PC.
#pragma once

#include "agimodule/clock.hpp"
#include "agimodule/tool.hpp"

namespace agimodule {

class GetTime : public Tool {
 public:
  explicit GetTime(const Clock& clock) : clock_(clock) {}

  std::string name() const override { return "get_time"; }
  std::string description() const override {
    return "The date and time on this PC, and the time zone.";
  }
  json inputSchema() const override { return noArguments(); }
  bool readOnly() const override { return true; }

  std::string call(const json&) const override {
    return formatTime(clock_.now(), "%A %d %B %Y, %H:%M (%Z)");
  }

 private:
  const Clock& clock_;
};

}
