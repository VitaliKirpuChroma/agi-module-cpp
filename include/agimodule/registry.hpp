// Registry: the module's tools in the order added, found by name. The MCP
// server only sees the ToolCatalog interface.
#pragma once

#include "agimodule/tool.hpp"

#include <memory>
#include <string>
#include <vector>

namespace agimodule {

class ToolCatalog {
 public:
  virtual ~ToolCatalog() = default;
  virtual std::vector<const Tool*> all() const = 0;
  virtual const Tool* find(const std::string& name) const = 0;
};

class ToolRegistry : public ToolCatalog {
 public:
  void add(std::unique_ptr<Tool> tool);
  std::vector<const Tool*> all() const override;
  const Tool* find(const std::string& name) const override;

 private:
  std::vector<std::unique_ptr<Tool>> tools_;
};

}
