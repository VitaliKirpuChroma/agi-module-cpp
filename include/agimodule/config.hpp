// Config: what the AGI tells the module through its environment (AGI_MODULE_*,
// AGI_URL, AGI_SETTING_<KEY>). Read once in main; everything else gets plain
// values from here. Tests pass their own lookup instead of std::getenv.
#pragma once

#include <filesystem>
#include <functional>
#include <string>

namespace agimodule {

struct Config {
  std::string moduleId;
  int port = 47400;
  std::string key;
  std::filesystem::path dataDir;
  std::filesystem::path moduleDir;
  std::string agiUrl;
};

using EnvLookup = std::function<const char*(const char* name)>;

Config fromEnvironment(const EnvLookup& lookup);
Config fromEnvironment();

}
