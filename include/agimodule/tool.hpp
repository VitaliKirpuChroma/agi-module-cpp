// Tool: one thing the agent can do. Every tool implements this, and the MCP
// server treats them all alike. readOnly, destructive and failures (throw
// std::runtime_error) are explained in README.md, under "Add a tool".
#pragma once

#include <nlohmann/json.hpp>

#include <string>

namespace agimodule {

using json = nlohmann::json;

class Tool {
 public:
  virtual ~Tool() = default;

  virtual std::string name() const = 0;
  virtual std::string description() const = 0;
  virtual json inputSchema() const = 0;

  virtual bool readOnly() const = 0;
  virtual bool destructive() const { return false; }

  virtual std::string call(const json& args) const = 0;
};

inline json noArguments() {
  return {{"type", "object"}, {"properties", json::object()}};
}

}
