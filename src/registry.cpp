#include "agimodule/registry.hpp"

#include <stdexcept>
#include <utility>

namespace agimodule {

void ToolRegistry::add(std::unique_ptr<Tool> tool) {
  if (find(tool->name())) throw std::logic_error("two tools named " + tool->name());
  tools_.push_back(std::move(tool));
}

std::vector<const Tool*> ToolRegistry::all() const {
  std::vector<const Tool*> list;
  for (const auto& t : tools_) list.push_back(t.get());
  return list;
}

const Tool* ToolRegistry::find(const std::string& name) const {
  for (const auto& t : tools_)
    if (t->name() == name) return t.get();
  return nullptr;
}

}
