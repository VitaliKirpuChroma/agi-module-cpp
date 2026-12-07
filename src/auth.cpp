// Compares the key in constant time: it looks at every byte.
#include "agimodule/auth.hpp"

#include <utility>

namespace agimodule {

KeyAuth::KeyAuth(std::string key) : key_(std::move(key)) {}

bool KeyAuth::allows(const std::string& got) const {
  const std::string want = "Bearer " + key_;
  if (key_.empty() || got.size() != want.size()) return false;
  unsigned char diff = 0;
  for (size_t i = 0; i < want.size(); i++)
    diff |= static_cast<unsigned char>(got[i] ^ want[i]);
  return diff == 0;
}

}
