#include "agimodule/config.hpp"

#include <cstdlib>

namespace agimodule {

Config fromEnvironment(const EnvLookup& lookup) {
  auto get = [&](const char* name, const char* fallback) -> std::string {
    const char* v = lookup(name);
    return (v && *v) ? v : fallback;
  };
  Config c;
  c.moduleId = get("AGI_MODULE_ID", "module");
  try {
    c.port = std::stoi(get("AGI_MODULE_PORT", "47400"));
  } catch (const std::exception&) {
    c.port = 47400;
  }
  c.key = get("AGI_MODULE_KEY", "");
  c.dataDir = get("AGI_MODULE_DATA", "data");
  c.moduleDir = get("AGI_MODULE_DIR", ".");
  c.agiUrl = get("AGI_URL", "");
  return c;
}

Config fromEnvironment() {
  return fromEnvironment([](const char* name) { return std::getenv(name); });
}

}
